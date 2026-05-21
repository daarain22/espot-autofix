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
# $Domain____:$
# $Namespace_:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
#**********************************************************************************************************************
#</BASDKey>

package rba_EepAdaptDGS_SupplyMem_EcucProc;
use strict;
use Data::Dumper;
use conf_process;


# ################################# #
my $eepSupplyMemTestMode = 'FALSE'; #							# Activate/Deactivate test mode
# ################################# #

my $numSupplyMemSize	= 13;

#----------------------------------------------------------------------------------------------------------------------
# Register: Only dummy function to recognize EEP module for BCT
#
# Parameters: none
#----------------------------------------------------------------------------------------------------------------------
sub Register
{
}

#----------------------------------------------------------------------------------------------------------------------
# Forward: Function pushs information about eeprom blocks to Fee.
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Prepare
{
	my $isSupplyMemNotActiv_s = CheckSupplyMem();

    # if supply memory not available, the data should be stored in Flash
    # push this block to EEP Adapter
	if($isSupplyMemNotActiv_s eq "TRUE"){
		conf_process::Push(
            "rba_EepAdaptDGS",
            ["EEP"],
           	{
           		EEP_BLOCK_PROPERTIES =>
	 	        {
	 	        	EEP_BLOCK_DESC        => {content => "Do not Change! For Bosch internal use only!"},
		            EEP_BLOCK_NAME        => {content => "SupplyMem"},
		            EEP_ERROR_HEALING     => {content => "NO"},
		            EEP_INITS             =>
		            {
		                EEP_CALLBACK_FUNC    => {content => ''},
		                EEP_FIRSTINIT_VALUES => {content => 'DEFAULTVALUES'},
		                EEP_HISTORY          => {content => 'YES'},
		                EEP_MIGRATION        => {content => 'NO'},
		                EEP_MIGRATION_VALUES => {content => 'DEFAULTVALUES'}
		            },
		            EEP_MEM_NAME          => {content => 'Emulation'},
		            EEP_RAM               =>
		            {
		                EEP_BLOCK_IN_RAM     => {content => 'NO'}
		            },
		            EEP_READ_PERMISSION   => {content => 'YES'},
		            EEP_WRITE_PERMISSION  => {content => 'YES'},
		            EEP_SECURITY_LEVEL    => {content => '1'},
		        }
           	}
		);

		conf_process::Push(
            "rba_EepAdaptDGS",
            ["EEP"],
           	{
		        EEP_BLOCK_CONTENTS =>
		        {
		        	EEP_BLOCK_NAME    => {content => "SupplyMem"},
		        	EEP_BLOCK_ELEMENT =>
		        	[
			        	{
			        	    EEP_ELEMENT_NAME   => {content => 'SupplyRam'},
			        	    EEP_ELEMENT_DESC   => {content => 'Array content of power supply internal RAM'},
			        	    EEP_DATA_TYPE      => {content => 'UINT8'},
			        	    EEP_ARRAY_ROW      => {content => '1'},
			        	    EEP_ARRAY_COLUMN   => {content => $numSupplyMemSize},
			        	    EEP_FIRSTINIT_LIST => {content => '0,'},
			        	    EEP_REPLACE_LIST   => {content => '0,'},
			        	}
		        	]
		        }
           	}
		);
	}
}

#----------------------------------------------------------------------------------------------------------------------
# Generate: Generates all output files of this module and pushs information about eeprom blocks to Fee.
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
	my $nameGenFile_s;
	my $layoutHash;

	require $dirScripts_s . "rba_EepAdaptDGS_TransTemplate.pm";
	require $dirScripts_s . "rba_EepAdaptDGS_Check.pm";

	# Create initial log entry
	my $nameAction_s = 'rba_EepAdaptDGS_SupplyMem_Generate';
	my $name_H_TemplateFile_s 	= 'rba_EepAdaptDGS_SupplyMem_Cfg.ht';		# name of template file

    conf_process::Log("Starting action \"$nameAction_s\".");

	# read power supply module name from pushed information
	my $ecuc_supplymem_ph = conf_process::Pop('rba_EepAdaptDGS');
	if($eepSupplyMemTestMode eq 'TRUE')
	{
		my $dumper = Data::Dumper->new([$ecuc_supplymem_ph], ['*CONFHash']);
        $dumper->Sortkeys(1);
        $dumper->Indent(3);
        my $dump = $dumper->Dump;
		my $dumpFile_s = $dirReport_s."Dumper_rba_EepAdaptDGS_SupplyMem.txt";
		open (CONFIG,">$dumpFile_s");
        print CONFIG $dump;
		close (CONFIG);
	}

	GenerateSupplyMemCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, $dirReport_s, $name_H_TemplateFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) FeeBlockDescriptor information [IN]
# $_[4]: Name of template file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateSupplyMemCfgH
{
	# Store supplied information
	my $nameAction_s         = $_[0];
	my $dirSource_s          = $_[1];
	my $dirDestination_s     = $_[2];
	my $dirReport_s          = $_[3];
	my $nameTemplateFile_s 	 = $_[4];

	my $nameGenFile_s 	   = 'rba_EepAdaptDGS_SupplyMem_Cfg.h';	# name of required, generated AUTOSAR configuration file

	# Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
	my $contentsGenFile_s = '';
	open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
	{
		local $/;
		$contentsGenFile_s = <TEMPLATE>;
	}
	close(TEMPLATE);

   	# read power supply module name from pushed information

	my $supplyDevice_s;
	my $ecuc_supplymem_ph = conf_process::Pop('rba_EepAdaptDGS');

	if($eepSupplyMemTestMode eq 'TRUE')
	{
		my $dumper = Data::Dumper->new([$ecuc_supplymem_ph], ['*CONFHash']);
        $dumper->Sortkeys(1);
        $dumper->Indent(3);
        my $dump = $dumper->Dump;
		my $dumpFile_s = $dirReport_s."Dumper_rba_EepAdaptDGS_Config_1.txt";
		open (CONFIG,">$dumpFile_s");
        print CONFIG $dump;
		close (CONFIG);
	}

	if(exists($ecuc_supplymem_ph->{'rba_EepAdaptDGS_Device'}))
	{
 		my $stabiDevice_ph = $ecuc_supplymem_ph->{'rba_EepAdaptDGS_Device'};
        my $stabiKeyItem_ph = $stabiDevice_ph->{rba_EepAdaptDGS_DeviceCompName};
        my $stabiKey_s = $stabiKeyItem_ph->{'content'};
        my $stabiHeaderItem_ph = $stabiDevice_ph->{rba_EepAdaptDGS_DeviceHeader};
        my $stabiHeader_s = $stabiHeaderItem_ph->{'content'};

        if(($stabiKey_s eq "rba_IoExtCj721") || ($stabiKey_s eq "rba_IoExtCy327"))
        {
        	# Memory in power supply available, read and write possible.
        	# Generate the corresponding header file name to be included.
        	$supplyDevice_s .= "#define RBA_EEPADAPTDGS_SUPPLYMEM_AVAILABLE    TRUE\n";
            $supplyDevice_s .= "#define RBA_EEPADAPTDGS_SUPPLYMEM_INCLUDE      \"$stabiHeader_s\"\n";
			$supplyDevice_s .= "#define RBA_EEPADAPTDGS_SUPPLYMEM_WR		   $stabiKey_s\_MemWr\n";
			$supplyDevice_s .= "#define RBA_EEPADAPTDGS_SUPPLYMEM_RD		   $stabiKey_s\_MemRd\n";
        }
        else
        {
        	# Memory in power supply not available, read and write in flash (Fee).
        	# push the information to EEP
        	$supplyDevice_s = "#define RBA_EEPADAPTDGS_SUPPLYMEM_AVAILABLE   FALSE\n";
        }
	}
	else
	{
		# No available memory in supply device, read and write in flash (Fee).
		# push the information to EEP
		$supplyDevice_s = "#define RBA_EEPADAPTDGS_SUPPLYMEM_AVAILABLE  FALSE\n";
	}

	$supplyDevice_s .= "\n"
					."#define RBA_EEPADAPTDGS_START_SEC_CODE\n"
				    ."#include \"rba_EepAdaptDGS_MemMap.h\" \n"
					."	extern Std_ReturnType rba_EepAdaptDGS_ReadSupplyMem(void);\n"
					."	extern Std_ReturnType rba_EepAdaptDGS_WriteSupplyMem(void);\n"
					."	extern void rba_EepAdaptDGS_SupplyMem_Init(void);\n"
					."	extern void rba_EepAdaptDGS_SupplyMem_Proc(void);\n"
					."#define RBA_EEPADAPTDGS_STOP_SEC_CODE\n"
				    ."#include \"rba_EepAdaptDGS_MemMap.h\" \n\n"
					."#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_8\n"
				    ."#include \"rba_EepAdaptDGS_MemMap.h\" \n"
					."	extern uint8 rba_EepAdaptDGS_SupplyMemInVld_u8;\n"
					."	extern uint8 rba_EepAdaptDGS_SupplyMemFin_u8;\n"
					."#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_8\n"
				    ."#include \"rba_EepAdaptDGS_MemMap.h\" \n";

	$contentsGenFile_s =~ s/<\/RBA_EEPADAPTDGS_SUPPLYMEM_SIZE\/>/$numSupplyMemSize/i;

	my $numSupplyMemSize_withCRC = $numSupplyMemSize + 2;
	$contentsGenFile_s =~ s/<\/RBA_EEPADAPTDGS_SUPPLYMEM_SIZE_WITH_CRC\/>/$numSupplyMemSize_withCRC/i;

	$contentsGenFile_s =~ s/<\/SUPPLY_MEM_REPLACEMENT\/>/$supplyDevice_s/i;

	# Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);

}

#---------------------------------------------------------------------------------------------------
# CheckSupplyMem: Check power supply memory settings
#---------------------------------------------------------------------------------------------------
sub CheckSupplyMem{
	my $memNotactiv = "TRUE";
	my $nameAction_s = 'rba_EepAdaptDGS_Prepare';

	# read power supply module name from pushed information
	my $ecuc_supplymem1_ph = conf_process::Pop('rba_EepAdaptDGS');

	if(exists($ecuc_supplymem1_ph->{'rba_EepAdaptDGS_Device'}))
	{
 		my $stabiDevice1_ph = $ecuc_supplymem1_ph->{'rba_EepAdaptDGS_Device'};

    	if (!exists($stabiDevice1_ph->{rba_EepAdaptDGS_DeviceCompName}))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "Key item \"rba_EepAdaptDGS_DeviceCompName\" does not exist!");
        }

        my $stabiKeyItem1_ph = $stabiDevice1_ph->{rba_EepAdaptDGS_DeviceCompName};

        if (!exists($stabiKeyItem1_ph->{'content'}))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "Key item inside \"rba_EepAdaptDGS_DeviceCompName\" does not have content data!");
        }

        my $stabiKey1_s = $stabiKeyItem1_ph->{'content'};

    	if (!exists($stabiDevice1_ph->{rba_EepAdaptDGS_DeviceHeader}))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "Key item \"rba_EepAdaptDGS_DeviceHeader\" does not exist!");
        }
        my $stabiHeaderItem1_ph = $stabiDevice1_ph->{rba_EepAdaptDGS_DeviceHeader};

        if (!exists($stabiHeaderItem1_ph->{'content'}))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "Key item inside \"rba_EepAdaptDGS_DeviceHeader\" does not have content data!");
        }

        my $stabiMemSize_ph = $stabiDevice1_ph->{rba_EepAdaptDGS_DeviceMemSize};

        if (!exists($stabiMemSize_ph->{'content'}))
        {
        	# Internal RAM size from power supply device, default: 15 bytes - 2 bytes (CRC16) = 13 bytes
			$numSupplyMemSize = 13;
        }
        else
        {
        	# Load configured internal RAM size
        	$numSupplyMemSize = $stabiMemSize_ph->{'content'};
        	# Reduce with CRC16 2 bytes
        	$numSupplyMemSize = $numSupplyMemSize-2;
        }

        if(($stabiKey1_s eq "rba_IoExtCj721") || ($stabiKey1_s eq "rba_IoExtCy327"))
        {
        	# Memory in power supply available, read and write possible.
			$memNotactiv = "FALSE";
        }
	}

	return $memNotactiv;
}

####################################################################################################
# END OF FILE ######################################################################################
####################################################################################################


