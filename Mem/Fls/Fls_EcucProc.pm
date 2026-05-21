#!/tools/perl/5004/bin/perl -w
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

####################################################################################################
# Script used to generate the necessary configuration and report files for the MemStack component FLS:
# - Fls_Cfg.c
# - Fls_Cfg.h
# - Fls_Report.txt
# - Fls_Export.xml
#
# Author: CDG-SMT/ESA1-Leipold
####################################################################################################

package Fls_EcucProc;
@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);
use warnings;
use conf_process;
use Data::Dumper;
use Getopt::Long;
use strict;

####################################################################################################
# Global variables
####################################################################################################
my $Fls_AR_Release_Major_Version = 4;                   # AR major version
my $Fls_AR_Release_Minor_Version = 0;                   # AR minor version
my $Fls_AR_Release_Patch_Version = 2;                   # AR patch version

my $Fls_SW_Major_Version = 6;                           # SW major version
my $Fls_SW_Minor_Version = 0;                           # SW minor version
my $Fls_SW_Patch_Version = 0;                           # SW patch version

my $Fls_Vendor_ID = 0x0006;                             # Vendor ID BOSCH
my $Fls_Module_ID = 92;                                 # Module ID FLS
my $Fls_Instance_ID = 0x00;                             # Instance ID FLS

my $FlsParsedData_pa = ();                              # Array containing the complete parsing data

my $cpu_type;
my $cpu_type_configured;
my $flsTestMode = 'FALSE';



####################################################################################################
# Generate: Called by the configuration framework to allow the generation of output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
####################################################################################################
sub Generate
{
	my $path_csources_s = $_[1][0];
    my $path_headers_s  = $_[1][1];
    my $path_report_s   = $_[1][1];
    my $path_scripts_s  = $_[2];

    require $path_scripts_s . "Fls_transtemplate.pm";
    require $path_scripts_s . "Fls_check.pm";

    my %Fls_DevTableProc_h = Fls_Transtemplate::GetDevTable();

    # Get current function name
    my $nameAction_s = (caller(0))[3];

    # Log the beginning of the script
    conf_process::Log("Start " . Fls_Check::WhoAmI() . " script");

    # Get the FLS values for this module
    $FlsParsedData_pa = conf_process::Pop("Fls");

    # Sort the FLS vales by key
    my @sorted = sort { $a->{'Fls__KEY'}->{'content'} cmp $b->{'Fls__KEY'}->{'content'} } @{$FlsParsedData_pa};

    # Write the sorted FLS values back
    $FlsParsedData_pa = \@sorted;

    if($flsTestMode eq 'TRUE')
    {
        my $dumper = Data::Dumper->new([$FlsParsedData_pa], ['*CONFHash']);
        $dumper->Sortkeys(1);
        $dumper->Indent(3);
        my $dump = $dumper->Dump;
        open (CONFIG,">Dumper_Fls_neu.txt");
        print CONFIG $dump;
        close (CONFIG);
    }

    # Check if there is a Fls configuration available
    if(defined($FlsParsedData_pa))
    {

        # Get and check the consistency of the GENERAL (controller unspecific) configuration parameters
        my %flsGeneral_h = Fls_Check::GetGeneral($FlsParsedData_pa,\%Fls_DevTableProc_h);

        $cpu_type = $flsGeneral_h{'cpu_type'};
        $cpu_type_configured = $flsGeneral_h{'cpu_type_configured'};

		# Check for the support of the currently active  machine type
        # Check the existance of the currently configured controller
        Fls_Check::CheckMachineTypeSupport(\%Fls_DevTableProc_h);

        # Check the validity and consistency of the uC SPECIFIC configuration parameters
        my %Fls_UcSpecific = Fls_Check::CheckControllerSpecifics($FlsParsedData_pa, \%flsGeneral_h,\%Fls_DevTableProc_h);

        # Generate Fls_Report.txt
        GenerateReport($path_scripts_s, $path_headers_s, \%flsGeneral_h, \%Fls_UcSpecific);

    	# Generate Fls_Export.xml
        GenerateExportXML($path_headers_s,\%Fls_DevTableProc_h);

        # Generate Fls_Cfg.h
        GenerateCfgH($path_scripts_s, $path_headers_s, \%flsGeneral_h, \%Fls_UcSpecific,\%Fls_DevTableProc_h);

        # Generate Fls_Cfg.c
        GenerateCfgC($path_scripts_s, $path_headers_s, \%flsGeneral_h, \%Fls_UcSpecific);

        conf_process::Log("File generation finished.");
    }
    else
    {
        conf_process::Log("No Fls configuration existant.\n" .
                          "Auto generated files Fls_Cfg.h and Fls_Cfg.c have to be generated manually\n" .
                          "due to compiler run!\n");
    }

    conf_process::Log(Fls_Check::WhoAmI() . " script finished.\n");
    conf_process::Log("\n");
}




####################################################################################################
# Generate Fls_Report.txt
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
####################################################################################################
sub GenerateReport
{
    my $dirSource_s          = $_[0];                           # Source directory of the template file for this generator [IN]
    my $dirDestination_s     = $_[1];                           # Destination directory for the generated file [IN]
    my $flsGeneralChecked_ph = $_[2];                           # Reference to (already prepared) general configuration [IN]
    my $flsucspecific_ph     = $_[3];

    my $contentsGenFile_s    = '';
    my $nameTemplateFile_s   = 'Fls_Report.rt';
    my $nameGenFile_s        = 'Fls_Report.txt';
    my $nameAction_s         = (caller(1))[3] . "->" . (caller(0))[3];

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Insert AUTOSAR information into the template
    $contentsGenFile_s =~ s/<\/FLS_AR_RELEASE_MAJOR_VERSION\/>/$Fls_AR_Release_Major_Version/;
    $contentsGenFile_s =~ s/<\/FLS_AR_RELEASE_MINOR_VERSION\/>/$Fls_AR_Release_Minor_Version/;
    $contentsGenFile_s =~ s/<\/FLS_AR_RELEASE_PATCH_VERSION\/>/$Fls_AR_Release_Patch_Version/;
    $contentsGenFile_s =~ s/<\/FLS_SW_MAJOR_VERSION\/>/$Fls_SW_Major_Version/;
    $contentsGenFile_s =~ s/<\/FLS_SW_MINOR_VERSION\/>/$Fls_SW_Minor_Version/;
    $contentsGenFile_s =~ s/<\/FLS_SW_PATCH_VERSION\/>/$Fls_SW_Patch_Version/;
    $contentsGenFile_s =~ s/<\/FLS_VENDOR_ID\/>/$Fls_Vendor_ID/;
    $contentsGenFile_s =~ s/<\/FLS_MODULE_ID\/>/$Fls_Module_ID/;
    $contentsGenFile_s =~ s/<\/FLS_INSTANCE_ID\/>/$Fls_Instance_ID/;
    $contentsGenFile_s =~ s/<\/MCU_MACHINE_TYPE\/>/$cpu_type_configured/;

    # Insert General Fls configuration information(independent from configured devices)
    $contentsGenFile_s =~ s/<\/FLS_DEFAULT_MODE\/>/$flsGeneralChecked_ph->{'FlsDefaultMode'}/;
    $contentsGenFile_s =~ s/<\/FLS_CANCEL_API\/>/$flsGeneralChecked_ph->{'FlsCancelApi'}/;
    $contentsGenFile_s =~ s/<\/FLS_COMPARE_API\/>/$flsGeneralChecked_ph->{'FlsCompareApi'}/;
    $contentsGenFile_s =~ s/<\/FLS_DEV_ERROR_DETECT\/>/$flsGeneralChecked_ph->{'FlsDevErrorDetect'}/;
    $contentsGenFile_s =~ s/<\/FLS_GET_JOB_RESULT_API\/>/$flsGeneralChecked_ph->{'FlsGetJobResultApi'}/;
    $contentsGenFile_s =~ s/<\/FLS_GET_STATUS_API\/>/$flsGeneralChecked_ph->{'FlsGetStatusApi'}/;
    $contentsGenFile_s =~ s/<\/FLS_SET_MODE_API\/>/$flsGeneralChecked_ph->{'FlsSetModeApi'}/;
    $contentsGenFile_s =~ s/<\/FLS_VERSION_INFO_API\/>/$flsGeneralChecked_ph->{'FlsVersionInfoApi'}/;
    $contentsGenFile_s =~ s/<\/FLS_RB_BLANK_CHECK_API\/>/$flsGeneralChecked_ph->{'FlsRbBlankCheckApi'}/;
    $contentsGenFile_s =~ s/<\/FLS_RB_SUSPEND_API\/>/$flsGeneralChecked_ph->{'FlsRbSuspendApi'}/;

    if(($cpu_type eq 'MCU_RB_IFX_UC1_DEV2') || ($cpu_type eq 'MCU_RB_IFX_UC1_DEV3') ||
       ($cpu_type eq 'MCU_RB_IFX_UC1_DEV4'))
    {
        $contentsGenFile_s =~ s/<\/FLS_RB_ROBUST_PROG_STATUS_API\/>/TRUE/;
    }
    else
    {
        $contentsGenFile_s =~ s/<\/FLS_RB_ROBUST_PROG_STATUS_API\/>/FALSE/;
    }

    # Insert Device specific configuration parameters
    $contentsGenFile_s =~ s/<\/FLS_DEVICE_TYPES\/>/$flsucspecific_ph->{'FlsDeviceTypes_k'}/;

    # Insert amount of generated warnings
    $contentsGenFile_s =~ s/<\/FLS_NUMBER_OF_WARNINGS\/>/$flsucspecific_ph->{'FlsNumWarnings_k'}/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

####################################################################################################
# Generate Fls_Export.xml
#
# Parameters:
# $_[0]: Destination directory for the generated file [IN]
####################################################################################################
sub GenerateExportXML
{
    my $dirDestination_s	= $_[0];						# Destination directory for the generated file [IN]
    my $Fls_DevTableProc_h  = $_[1];

    my $FlsConfExpFile_s	= "";							# Contains the complete export file content
    my $FlsExportTypes_s	= "";							# Contains the export data, based on the available DeviceTypes
    my $nameGenFile_s		= 'Fls_Export.xml';

    my $FlsExportPFlash0_NameTemp_s = "";
	my $FlsExportPFlash1_NameTemp_s = "";
	my $FlsExportPFlashHSM_NameTemp_s = "";

    my $FlsExportPFlashStartAddressTemp_s = 0;
    my $FlsExportPFlashSizeTemp_s = 0;


	# The export is done for the remapped device.
	if(($cpu_type eq 'MCU_RB_IFX_UC1_DEV2') || ($cpu_type eq 'MCU_RB_IFX_UC1_DEV3') ||
       ($cpu_type eq 'MCU_RB_IFX_UC1_DEV4'))
	{
  		$FlsExportPFlash0_NameTemp_s = "RBA_FLSIFX_PFLASH0";
		$FlsExportPFlash1_NameTemp_s = "RBA_FLSIFX_PFLASH1";
  	}
  	elsif($cpu_type eq 'MCU_RB_JDP_UC1_DEV1')
  	{
  		$FlsExportPFlash1_NameTemp_s = "RBA_FLSJDP_PFLASH1";
	}
  	elsif($cpu_type eq 'MCU_RB_JDP_UC1_DEV2')
  	{
  		$FlsExportPFlash0_NameTemp_s = "RBA_FLSJDP_PFLASH0";
		$FlsExportPFlash1_NameTemp_s = "RBA_FLSJDP_PFLASH1";
	}
	elsif(($cpu_type eq 'MCU_RB_JDP_UC1_DEV3') || ($cpu_type eq 'MCU_RB_ST_UC1_DEV3PLUS_C1') ||
	       ($cpu_type eq 'MCU_RB_JDP_UC1_DEV4'))
	{
  		$FlsExportPFlash0_NameTemp_s = "RBA_FLSJDP_PFLASH0";
		$FlsExportPFlash1_NameTemp_s = "RBA_FLSJDP_PFLASH1";
		$FlsExportPFlashHSM_NameTemp_s = "RBA_FLSJDP_PFLASH0_HSM";
	}


	# The export file will be filled with the complete PFlash information only for DGS controller
	# It must be generated since a proper file generation is checked from BCT

	# add the export data for PFlash0 if available
	if($FlsExportPFlash0_NameTemp_s ne "")
	{
		$FlsExportPFlashStartAddressTemp_s = Fls_Check::Fls_Dez2Hex($Fls_DevTableProc_h->{$cpu_type}{$FlsExportPFlash0_NameTemp_s}{FlsBaseAddress});
    	$FlsExportPFlashSizeTemp_s = Fls_Check::Fls_Dez2Hex($Fls_DevTableProc_h->{$cpu_type}{$FlsExportPFlash0_NameTemp_s}{FlsTotalSize});

		$FlsExportTypes_s .= "\n" . '    <PFLASH_AVAILABLE>';
    	$FlsExportTypes_s .= "\n" . "      <DEVICETYPE>" . "$FlsExportPFlash0_NameTemp_s" . "</DEVICETYPE>";
    	$FlsExportTypes_s .= "\n" . "      <START>" . "$FlsExportPFlashStartAddressTemp_s" . "</START>";
    	$FlsExportTypes_s .= "\n" . "      <SIZE>" . "$FlsExportPFlashSizeTemp_s" . "</SIZE>";
    	$FlsExportTypes_s .= "\n" . '    </PFLASH_AVAILABLE>';
	}

	# add the export data for PFlash1 if available
	if($FlsExportPFlash1_NameTemp_s ne "")
	{
		$FlsExportPFlashStartAddressTemp_s = Fls_Check::Fls_Dez2Hex($Fls_DevTableProc_h->{$cpu_type}{$FlsExportPFlash1_NameTemp_s}{FlsBaseAddress});
    	$FlsExportPFlashSizeTemp_s = Fls_Check::Fls_Dez2Hex($Fls_DevTableProc_h->{$cpu_type}{$FlsExportPFlash1_NameTemp_s}{FlsTotalSize});

    	$FlsExportTypes_s .= "\n" . '    <PFLASH_AVAILABLE>';
    	$FlsExportTypes_s .= "\n" . "      <DEVICETYPE>" . "$FlsExportPFlash1_NameTemp_s" . "</DEVICETYPE>";
    	$FlsExportTypes_s .= "\n" . "      <START>" . "$FlsExportPFlashStartAddressTemp_s" . "</START>";
    	$FlsExportTypes_s .= "\n" . "      <SIZE>" . "$FlsExportPFlashSizeTemp_s" . "</SIZE>";
    	$FlsExportTypes_s .= "\n" . '    </PFLASH_AVAILABLE>';
	}

	# add the export data for PFlashHSM if available
	if($FlsExportPFlashHSM_NameTemp_s ne "")
	{
		$FlsExportPFlashStartAddressTemp_s = Fls_Check::Fls_Dez2Hex($Fls_DevTableProc_h->{$cpu_type}{$FlsExportPFlashHSM_NameTemp_s}{FlsBaseAddress});
    	$FlsExportPFlashSizeTemp_s = Fls_Check::Fls_Dez2Hex($Fls_DevTableProc_h->{$cpu_type}{$FlsExportPFlashHSM_NameTemp_s}{FlsTotalSize});

    	$FlsExportTypes_s .= "\n" . '    <PFLASH_AVAILABLE>';
    	$FlsExportTypes_s .= "\n" . "      <DEVICETYPE>" . "$FlsExportPFlashHSM_NameTemp_s" . "</DEVICETYPE>";
    	$FlsExportTypes_s .= "\n" . "      <START>" . "$FlsExportPFlashStartAddressTemp_s" . "</START>";
    	$FlsExportTypes_s .= "\n" . "      <SIZE>" . "$FlsExportPFlashSizeTemp_s" . "</SIZE>";
    	$FlsExportTypes_s .= "\n" . '    </PFLASH_AVAILABLE>';
	}


	# Merge the export data with the relevant export file header
	$FlsConfExpFile_s .= 		 '<?xml version="1.0" encoding="UTF-8" standalone="no"?>';
	$FlsConfExpFile_s .= "\n" . '<!DOCTYPE CONF PUBLIC "-//Robert Bosch GmbH//DTD CONF V 1.0//EN" "medc17_auto_export.dtd">';
	$FlsConfExpFile_s .= "\n" . '<CONF>';
	$FlsConfExpFile_s .= "\n" . '  <CFGEXP>';
	$FlsConfExpFile_s .= $FlsExportTypes_s;
	$FlsConfExpFile_s .= "\n" . '  </CFGEXP>';
	$FlsConfExpFile_s .= "\n" . '</CONF>' . "\n";


    # Write the export file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $FlsConfExpFile_s);
}

####################################################################################################
# Generate Fls_Cfg.h
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
####################################################################################################
sub GenerateCfgH
{
    my $dirSource_s          = $_[0];                           # Source directory of the template file for this generator [IN]
    my $dirDestination_s     = $_[1];                           # Destination directory for the generated file [IN]
    my $flsGeneralChecked_ph = $_[2];                           # Reference to (already prepared) general configuration [IN]
    my $flsucspecific_ph     = $_[3];
    my $Fls_DevTableProc_h   = $_[4];

    my $contentsGenFile_s    = '';
    my $nameTemplateFile_s   = 'Fls_Cfg.ht';
    my $nameGenFile_s        = 'Fls_Cfg.h';
    my $nameAction_s         = (caller(1))[3] . "->" . (caller(0))[3];
    my $paramTemp_s          = '';

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Generate the inclusion of reg header in Fls_Cfg.h (only for IFX and JDP devices)
    if((($Fls_DevTableProc_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSIFX_FLASH') ||
        ($Fls_DevTableProc_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSJDP_FLASH')) &&
        ($flsucspecific_ph->{'Mcu_HsmActive_k'} eq "TRUE"))
    {
        # Formatting and update of configuration items
        $contentsGenFile_s =~ s/<\/FLS_LLD_INCLUDES\/>/$flsucspecific_ph->{'Fls_LLD_HsmIncludes_k'}/;
    }
    elsif($Fls_DevTableProc_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSSTV0991_FLASH')
    {
    	# Formatting and update of configuration items
        $contentsGenFile_s =~ s/<\/FLS_LLD_INCLUDES\/>/$flsucspecific_ph->{'Fls_LLD_HsmIncludes_k'}/;
    }
    else
    {
        # Formatting and update of configuration items
        $contentsGenFile_s =~ s/<\/FLS_LLD_INCLUDES\/>//;
    }

    # Update type definition and enums
    # -------------------------------------------
    # Formatting and update of configuration items
    $paramTemp_s = sprintf "%-15s  %-10s", $flsGeneralChecked_ph->{'FlsDefaultMode'}, '/* Default FLS device mode after initialization */';
    $contentsGenFile_s =~ s/<\/FLS_DEFAULT_MODE\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsGeneralChecked_ph->{'FlsCancelApi'}, '/* Availability of the fls_cancel functionality */';
    $contentsGenFile_s =~ s/<\/FLS_CANCEL_API\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsGeneralChecked_ph->{'FlsCompareApi'}, '/* Availability of the fls_compare functionality */';
    $contentsGenFile_s =~ s/<\/FLS_COMPARE_API\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsGeneralChecked_ph->{'FlsDevErrorDetect'}, '/* Pre-processor switch for act./deact. of the DET */';
    $contentsGenFile_s =~ s/<\/FLS_DEV_ERROR_DETECT\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsGeneralChecked_ph->{'FlsGetJobResultApi'}, '/* Availability of the fls get job result functionality */';
    $contentsGenFile_s =~ s/<\/FLS_GET_JOB_RESULT_API\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsGeneralChecked_ph->{'FlsGetStatusApi'}, '/* Availability of the fls_getstatus functionality */';
    $contentsGenFile_s =~ s/<\/FLS_GET_STATUS_API\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsGeneralChecked_ph->{'FlsSetModeApi'}, '/* Availability of the fls_setmode functionality */';
    $contentsGenFile_s =~ s/<\/FLS_SET_MODE_API\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsGeneralChecked_ph->{'FlsVersionInfoApi'}, '/* Availability of the fls get version info functionality */';
    $contentsGenFile_s =~ s/<\/FLS_VERSION_INFO_API\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsGeneralChecked_ph->{'FlsRbBlankCheckApi'}, '/* Activation of blank check functionality */';
    $contentsGenFile_s =~ s/<\/FLS_RB_BLANK_CHECK_API\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsGeneralChecked_ph->{'FlsRbSuspendApi'}, '/* Activation of the suspend/resume functionality */';
    $contentsGenFile_s =~ s/<\/FLS_RB_SUSPEND_API\/>/$paramTemp_s/;

    if(($cpu_type eq 'MCU_RB_IFX_UC1_DEV2') || ($cpu_type eq 'MCU_RB_IFX_UC1_DEV3') ||
       ($cpu_type eq 'MCU_RB_IFX_UC1_DEV4'))
    {
        $paramTemp_s = sprintf "%-15s  %-10s", "TRUE", '/* Activation of the robust prog functionality */';
    }
    else
    {
        $paramTemp_s = sprintf "%-15s  %-10s", "FALSE", '/* Activation of the robust prog functionality */';
    }
    $contentsGenFile_s =~ s/<\/FLS_RB_ROBUST_PROG_STATUS_API\/>/$paramTemp_s/;


    # Update Address and length type
    # ----------------------------------------
    # Formatting and update of configuration items
    $paramTemp_s = sprintf "%-15s  %-10s", $Fls_DevTableProc_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{Fls_AddressType}, '/* Address type of target device */';
    $contentsGenFile_s =~ s/<\/FLS_ADDRESS_TYPE\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $Fls_DevTableProc_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{Fls_LengthType}, '/* Length type of target device */';
    $contentsGenFile_s =~ s/<\/FLS_LENGTH_TYPE\/>/$paramTemp_s/;


    # AUTOSAR version and SW information
    # ---------------------------------------------------
    # Formatting and update of configuration items
    $paramTemp_s = sprintf "%-15s  %-10s", $Fls_AR_Release_Major_Version, '/* AR release major version */';
    $contentsGenFile_s =~ s/<\/FLS_AR_RELEASE_MAJOR_VERSION\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $Fls_AR_Release_Minor_Version, '/* AR release minor version */';
    $contentsGenFile_s =~ s/<\/FLS_AR_RELEASE_MINOR_VERSION\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $Fls_AR_Release_Patch_Version, '/* AR patch version */';
    $contentsGenFile_s =~ s/<\/FLS_AR_RELEASE_PATCH_VERSION\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $Fls_SW_Major_Version, '/* SW major version */';
    $contentsGenFile_s =~ s/<\/FLS_SW_MAJOR_VERSION\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $Fls_SW_Minor_Version, '/* SW minor version */';
    $contentsGenFile_s =~ s/<\/FLS_SW_MINOR_VERSION\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $Fls_SW_Patch_Version, '/* SW patch version */';
    $contentsGenFile_s =~ s/<\/FLS_SW_PATCH_VERSION\/>/$paramTemp_s/;


    # Additional defines
    # ------------------------
    # Formatting and update of configuration items
    $paramTemp_s = sprintf "%-15s  %-10s", Fls_Check::Fls_Dez2Hex($Fls_Vendor_ID), '/* Vendor ID BOSCH */';
    $contentsGenFile_s =~ s/<\/FLS_VENDOR_ID\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $Fls_Module_ID, '/* Module ID FLS */';
    $contentsGenFile_s =~ s/<\/FLS_MODULE_ID\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", Fls_Check::Fls_Dez2Hex($Fls_Instance_ID), '/* Instance ID FLS */';
    $contentsGenFile_s =~ s/<\/FLS_INSTANCE_ID\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsucspecific_ph->{'Fls_NumDevices_k'}, '/* Number of configured FLS devices (banks) */';
    $contentsGenFile_s =~ s/<\/FLS_RB_NUM_DEVICES\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsucspecific_ph->{'Fls_QueueSize_k'}, '/* Queue size */';
    $contentsGenFile_s =~ s/<\/FLS_RB_QUEUE_SIZE\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsucspecific_ph->{'Fls_Cancel_k'}, '/* Queue index for Cancel order (only used in case the Cancel API is active) */';
    $contentsGenFile_s =~ s/<\/FLS_RB_CANCEL_IDX\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsucspecific_ph->{'Fls_Suspend_k'}, '/* Queue index for Suspend order (only used in case the Suspend API is active) */';
    $contentsGenFile_s =~ s/<\/FLS_RB_SUSPEND_IDX\/>/$paramTemp_s/;

    $paramTemp_s = sprintf "%-15s  %-10s", $flsucspecific_ph->{'Fls_Rb_PageSizeMax_k'}, '/* Maximum number of bytes for one single page */';
    $contentsGenFile_s =~ s/<\/FLS_RB_PAGE_SIZE_MAX\/>/$paramTemp_s/;


    # Types and Defines for configured LLDs
    # ---------------------------------------------------
    # Formatting and update of configuration items
    $contentsGenFile_s =~ s/<\/FLS_LLD_DEFINES\/>/$flsucspecific_ph->{'Fls_LLD_Defines_k'}/;

    # Update externals
    # ----------------------
    $contentsGenFile_s =~ s/<\/FLS_EXTERNALS\/>/$flsucspecific_ph->{'Fls_Externals_k'}/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}


####################################################################################################
# Generate Fls_Cfg.c
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
####################################################################################################
sub GenerateCfgC
{
    my $dirSource_s          = $_[0];                           # Source directory of the template file for this generator [IN]
    my $dirDestination_s     = $_[1];                           # Destination directory for the generated file [IN]
    my $flsGeneralChecked_ph = $_[2];                           # Reference to (already prepared) general configuration [IN]
    my $flsucspecific_ph     = $_[3];

    my $contentsGenFile_s    = '';
    my $nameTemplateFile_s   = 'Fls_Cfg.ct';
    my $nameGenFile_s        = 'Fls_Cfg.c';
    my $nameAction_s         = (caller(1))[3] . "->" . (caller(0))[3];
    my $paramTemp_s          = '';

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Update Includes
    # -------------------------------------------
    # Formatting and update of configuration items
    $contentsGenFile_s =~ s/<\/FLS_LLD_INCLUDES\/>/$flsucspecific_ph->{'Fls_LLD_Includes_k'}/;

    # Update Sector desciptors
    # ----------------------------------------
    # Formatting and update of configuration items
    $contentsGenFile_s =~ s/<\/FLS_SECTOR_DESCRIPTORS\/>/$flsucspecific_ph->{'Fls_SectorDescriptors_k'}/;

    # Update Program desciptors
    # ----------------------------------------
    # Formatting and update of configuration items
    $contentsGenFile_s =~ s/<\/FLS_PROGRAM_DESCRIPTORS\/>/$flsucspecific_ph->{'Fls_ProgDescriptors_k'}/;

    # Update Config desciptors
    # ----------------------------------------
    # Formatting and update of configuration items
    $contentsGenFile_s =~ s/<\/FLS_CONF_DESCRIPTORS\/>/$flsucspecific_ph->{'Fls_ConfDescriptors_k'}/;

    # Update Config Types desciptors
    # ----------------------------------------
    # Formatting and update of configuration items
    $contentsGenFile_s =~ s/<\/FLS_CONFIG_TYPES_DESCRIPTOR\/>/$flsucspecific_ph->{'Fls_ConfigTypesDescriptors_k'}/;

    # Update Functions
    # ----------------------------------------
    # Formatting and update of configuration items
    $contentsGenFile_s =~ s/<\/FLS_LLD_INIT_FUNCS\/>/$flsucspecific_ph->{'Fls_LLD_Init_Functions_k'}/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

####################################################################################################
# Anonymous function required at the end of any Perl module
####################################################################################################
{
    1;
}
