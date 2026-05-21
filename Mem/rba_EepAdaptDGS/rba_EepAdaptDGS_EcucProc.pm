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

package rba_EepAdaptDGS_EcucProc;
use strict;
use Data::Dumper;
use conf_process;


# ############################# #
my $eepAdaptTestMode = 'FALSE'; #							# Activate/Deactivate test mode
# ############################# #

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
	my $ecuc_ph = conf_process::Pop('EEP');
	my $firstIniNvM = '';
    if (defined($ecuc_ph->{EEP_NVM_FIRSTINIT}->{content}) &&
       ((uc $ecuc_ph->{EEP_NVM_FIRSTINIT}->{content}) eq 'YES')) {
       	$firstIniNvM = 'rba_NvmAdpr_FirstInitAll ';
        }
	if (defined $ecuc_ph){
		conf_process::Push(
	            "rba_EepAdaptDGS",
	            ["EEP"],
	           	{
		 	        EEP_BLOCK_PROPERTIES =>
		 	        {
		 	        	EEP_BLOCK_DESC        => {content => "Do not Change! For Bosch internal use only!"},
			            EEP_BLOCK_NAME        => {content => "FactoryData"},
			            EEP_ERROR_HEALING     => {content => "NO"},
			            EEP_INITS             =>
			            {
			                EEP_CALLBACK_FUNC    => {content => $firstIniNvM},
			                EEP_FIRSTINIT_VALUES => {content => 'NONE'},
			                EEP_HISTORY          => {content => 'YES'},
			                EEP_MIGRATION        => {content => 'NO'},
			                EEP_MIGRATION_VALUES => {content => 'NONE'}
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
			        	EEP_BLOCK_NAME    => {content => "FactoryData"},
			        	EEP_BLOCK_ELEMENT =>
			        	[
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'Reserve1'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '5'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'Reserve2'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '2'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'Fertigungsdatum1'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '8'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'Versionierung'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '1'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'SicherungBlock'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '2'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'Fertigungsdatum2'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '8'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'Seriennummer'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '12'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'FSWContainer1'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '10'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'HW'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '1'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'LP'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '1'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'D0D0'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '2'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'TSWContainer'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '10'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'DMC'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '32'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'Aenderungsschein'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '10'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'FSWContainer2'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '10'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'HSMContainer'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '10'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME => {content => 'Reserve3'},
				        	    EEP_DATA_TYPE    => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW    => {content => '1'},
				        	    EEP_ARRAY_COLUMN => {content => '4'}
				        	}
			        	]
			        }
	           	}
	          );

		conf_process::Push(
	            "rba_EepAdaptDGS",
	            ["EEP"],
	           	{
		 	        EEP_BLOCK_PROPERTIES =>
		 	        {
		 	        	EEP_BLOCK_DESC        => {content => "Because of ressources, Cubas Fee needs different ENVRAM handling"},
			            EEP_BLOCK_NAME        => {content => "EnvramState"},
			            EEP_ERROR_HEALING     => {content => "NO"},
			            EEP_INITS             =>
			            {
			                EEP_CALLBACK_FUNC    => {content => ''},
			                EEP_FIRSTINIT_VALUES => {content => 'DEFAULTVALUES'},
			                EEP_HISTORY          => {content => 'YES'},
			                EEP_MIGRATION        => {content => 'YES'},
			                EEP_MIGRATION_VALUES => {content => 'FIRSTINITVALUES'}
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
			        	EEP_BLOCK_NAME    => {content => "EnvramState"},
			        	EEP_BLOCK_ELEMENT =>
			        	[
				        	{
				        	    EEP_ELEMENT_NAME   => {content => 'EnvRamInfo'},
				        	    EEP_ELEMENT_DESC   => {content => 'Replacement of Eep_EnvRamInfo_u32'},
				        	    EEP_DATA_TYPE      => {content => 'UINT64'},
				        	    EEP_ARRAY_ROW      => {content => '1'},
				        	    EEP_ARRAY_COLUMN   => {content => '1'},
				        	    EEP_FIRSTINIT_LIST => {content => '0'},
				        	    EEP_REPLACE_LIST   => {content => '0'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME   => {content => 'GlobLayoutHash'},
				        	    EEP_ELEMENT_DESC   => {content => 'Hash over complete layout'},
				        	    EEP_DATA_TYPE      => {content => 'UINT32'},
				        	    EEP_ARRAY_ROW      => {content => '1'},
				        	    EEP_ARRAY_COLUMN   => {content => '1'},
				        	    EEP_FIRSTINIT_LIST => {content => '0'},
				        	    EEP_REPLACE_LIST   => {content => '0'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME   => {content => 'ctAbortedShutDown'},
				        	    EEP_ELEMENT_DESC   => {content => 'Counter of aborted afterruns'},
				        	    EEP_DATA_TYPE      => {content => 'UINT16'},
				        	    EEP_ARRAY_ROW      => {content => '1'},
				        	    EEP_ARRAY_COLUMN   => {content => '1'},
				        	    EEP_FIRSTINIT_LIST => {content => '0'},
				        	    EEP_REPLACE_LIST   => {content => '0'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME   => {content => 'EnvRamHistMrk'},
				        	    EEP_ELEMENT_DESC   => {content => 'Replacement of Eep_EnvRamHistMrk_u32'},
				        	    EEP_DATA_TYPE      => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW      => {content => '1'},
				        	    EEP_ARRAY_COLUMN   => {content => '1'},
				        	    EEP_FIRSTINIT_LIST => {content => '0'},
				        	    EEP_REPLACE_LIST   => {content => '0'}
				        	},
				        	{
				        	    EEP_ELEMENT_NAME   => {content => 'WriteBlock'},
				        	    EEP_ELEMENT_DESC   => {content => 'Trigger for writing ENVRAM state'},
				        	    EEP_DATA_TYPE      => {content => 'UINT8'},
				        	    EEP_ARRAY_ROW      => {content => '1'},
				        	    EEP_ARRAY_COLUMN   => {content => '1'},
				        	    EEP_FIRSTINIT_LIST => {content => '0'},
				        	    EEP_REPLACE_LIST   => {content => '0'}
				        	},
			        	]
			        }
	           	}
	          );
	}
}

#----------------------------------------------------------------------------------------------------------------------
# Forward: Function pushs information about eeprom blocks to Fee.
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
	my $dirReport_s  = $_[1][6];
	my $dirScripts_s = $_[2];

	require $dirScripts_s . "rba_EepAdaptDGS_TransTemplate.pm";
	require $dirScripts_s . "rba_EepAdaptDGS_Check.pm";

	# Create initial log entry
	my $nameAction_s = 'rba_EepAdaptDGS_Forward';

    conf_process::Log("Starting action \"$nameAction_s\".");
	# Get the ECUC values for this module
	my $ecuc_ph = conf_process::Pop('EEP');
	if($eepAdaptTestMode eq 'TRUE')
	{
		my $dumper = Data::Dumper->new([$ecuc_ph], ['*CONFHash']);
        $dumper->Sortkeys(1);
        $dumper->Indent(3);
        my $dump = $dumper->Dump;
		my $dumpFile_s = $dirReport_s."Dumper_rba_EepAdaptDGS_Ecuc.txt";
		open (CONFIG,">$dumpFile_s");
        print CONFIG $dump;
		close (CONFIG);
	}

	my %msrEepBlockConfig_h;
	if (defined $ecuc_ph){
		# Check configuration and generate a hash, which contains only valid data and add also Envram to blocklist
		%msrEepBlockConfig_h = GetBlockProperties($nameAction_s, $ecuc_ph);
		GetBlockContent($nameAction_s, $ecuc_ph, \%msrEepBlockConfig_h);
		rba_EepAdaptDGS_Check_Proc->CheckBlkConfig($nameAction_s, \%msrEepBlockConfig_h);
		PushToFee($nameAction_s, \%msrEepBlockConfig_h);

        # Push Envram-Size to Memlay
        my $envram_size = $ecuc_ph->{EEP_ENVRAM}->{EEP_ENVRAM_MAXSIZE}->{content};
		conf_process::Push(
	            "Eep",
	            ["rba_MemLay"],
	           	{
		       		rba_MemLay__KEY  => {content => "rba_MemLay"},
		 	        rba_MemLayConfig =>
		 	        {
			            rba_MemLayConfig__KEY     => {content => "rba_MemLayConfig"},
		                rba_MemLay_EnvRam_Conf_Size  => {content => "$envram_size"},
			        },
		        },
	            '/RB/RBA/rba_MemLay/EcucModuleDefs'
	          );
        # Push Reset-ID to Resetmodule
        conf_process::Push(
                "Eep",
                ["rba_Reset"],
                    {
                        rba_Reset__KEY   => {content => "rba_Reset"},
                        rba_Reset_Config =>
                        {
                            rba_Reset_Config__KEY => {content => "rba_Reset_Config"},
                            rba_Reset_ConfData    =>
                                                    [(
                                                        {
                                                            rba_Reset_ConfData__KEY => {content => "RBA_RESET_SWRST_EEPACTFIRSTINIT_E"                    },
                                                            rba_Reset_DemVis        => {content => "RBA_RESET_DEM_2"                        },
                                                            rba_Reset_Desc          => {content => "restart after firstinitialization via Label"},
                                                            rba_Reset_GrpId         => {content => "RBA_RESET_EEP_FIRSTINIT_GRP_E"      },
                                                            rba_Reset_HistBufVis    => {content => "true"                                   },
                                                            rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"             },
                                                        },
                                                        {
                                                            rba_Reset_ConfData__KEY => {content => "RBA_RESET_SWRST_EEPDELENVRAM_E"                    },
                                                            rba_Reset_DemVis        => {content => "RBA_RESET_DEM_2"                        },
                                                            rba_Reset_Desc          => {content => "restart after deleting envram"          },
                                                            rba_Reset_GrpId         => {content => "RBA_RESET_EEP_ENVRAM_GRP_E"         },
                                                            rba_Reset_HistBufVis    => {content => "true"                                   },
                                                            rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"             },
                                                        }
                                                   )]
                        },
                   },
                   "/RB/RBA/rba_Reset/EcucModuleDefs"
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
	my $dirReport_s  = $_[1][6];
	my $dirScripts_s = $_[2];
	my $nameGenFile_s;
    my $nameGenEepFile_s;
	my $layoutHash;

	require $dirScripts_s . "rba_EepAdaptDGS_TransTemplate.pm";
	require $dirScripts_s . "rba_EepAdaptDGS_Check.pm";

	# Create initial log entry
	my $nameAction_s = 'rba_EepAdaptDGS_Generate';
	my $name_H_TemplateFile_s 	= 'rba_EepAdaptDGS_Cfg.ht';		# name of template file
	my $name_C_TemplateFile_s 	= 'rba_EepAdaptDGS_Cfg.ct';		# name of template file
	my $name_EEP_H_TemplateFile_S = 'rba_EepAdaptDGS_Eep.ht';   # Name of template file for Eep.h
	my $name_Report_Template_s = 'rba_EepAdaptDGS_Report.rt';
	my $name_Pavast_TemplateFile_s = 'rba_EepAdaptDGS_Cfg_pavast.xt';	# Name of template file

    conf_process::Log("Starting action \"$nameAction_s\".");

	# Get the ECUC values for this module
	my $ecuc_ph = conf_process::Pop('EEP');
	if($eepAdaptTestMode eq 'TRUE')
	{
		my $dumper = Data::Dumper->new([$ecuc_ph], ['*CONFHash']);
        $dumper->Sortkeys(1);
        $dumper->Indent(3);
        my $dump = $dumper->Dump;
		my $dumpFile_s = $dirReport_s."Dumper_rba_EepAdaptDGS_Config.txt";
		open (CONFIG,">$dumpFile_s");
        print CONFIG $dump;
		close (CONFIG);
	}

	my %msrEepBlockConfig_h;
	if (defined $ecuc_ph){
		# Check configuration and generate a hash, which contains only valid data
		%msrEepBlockConfig_h = GetBlockProperties($nameAction_s, $ecuc_ph);
		GetBlockContent($nameAction_s, $ecuc_ph, \%msrEepBlockConfig_h);
		rba_EepAdaptDGS_Check_Proc->CheckBlkConfig(\%msrEepBlockConfig_h);

        # Interface header is now always rba_EepAdaptDGS.h
        $nameGenFile_s = 'rba_EepAdaptDGS.h';   # Name of adapter file for DGS, previous Eep.h

		# If the AR Eep module does not exists, then old interface header eep.h is generated.
		# This eep.h only includes the header rba_eepadaptdgs.h
        if (!(conf_process::IsModuleExistent('Eep'))) {
            $nameGenEepFile_s = 'Eep.h';
            conf_process::RegisterDynamicArtifact($nameGenEepFile_s);
            GenerateEmptyEepH($nameAction_s, $dirScripts_s, $dirHeaders_s, \%msrEepBlockConfig_h, $name_EEP_H_TemplateFile_S, $nameGenEepFile_s);
		}

		conf_process::RegisterDynamicArtifact($nameGenFile_s);
		conf_process::RegisterDynamicArtifact("rba_EepAdaptDGS_Cfg.h");

		# Global configuration elements
		my %glbCfg = GetGlobalConfig($nameAction_s, $ecuc_ph);


		GenerateCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, \%msrEepBlockConfig_h, $name_H_TemplateFile_s, \%glbCfg);

		GenerateEepH($nameAction_s, $dirScripts_s, $dirHeaders_s, \%msrEepBlockConfig_h, $name_EEP_H_TemplateFile_S, $nameGenFile_s);

		GenerateCfgC($nameAction_s, $dirScripts_s, $dirSources_s, \%msrEepBlockConfig_h, $name_C_TemplateFile_s, \$layoutHash, \%glbCfg);

		GenerateReport($nameAction_s, $dirScripts_s, $dirReport_s, \%msrEepBlockConfig_h, $name_Report_Template_s, $layoutHash);

		GenerateCfgPavast($nameAction_s, $dirScripts_s, $dirSources_s, \%msrEepBlockConfig_h, $name_Pavast_TemplateFile_s, \%glbCfg);
	}
	else{
		$name_H_TemplateFile_s = 'rba_EepAdaptDGS_Cfg_NoConfig.ht';
		GenerateCfgH($nameAction_s,  $dirScripts_s, $dirHeaders_s, \%msrEepBlockConfig_h, $name_H_TemplateFile_s);
	}
}
#----------------------------------------------------------------------------------------------------------------------
# PushToFee: Pushes configuration data to the Fee module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub PushToFee
{
	my $nameAction_s = $_[0];
 	my $msrEepBlockDescriptor_ph = $_[1];
    my $FeeCallBackEnd	 = "EepAdapt_JobFinished";
    my $FeeCallBackError = "EepAdapt_JobError";

	# Check if configuration is available
	if(defined $msrEepBlockDescriptor_ph){
		foreach my $block (sort numerisch keys %{$msrEepBlockDescriptor_ph}){
            # Generate Fee configuration, based on NvM config
			my $blockname		 = $msrEepBlockDescriptor_ph->{$block}{'EEP_BLOCK_NAME'};
			my $seclevel 		 = $msrEepBlockDescriptor_ph->{$block}{'EEP_SECURITY_LEVEL'};

			# limitation of security level in supported range of Fee
			if ($seclevel > 2){
				$seclevel = 2;
			}
			my $FeeNumberOfWriteCycles = 0;
			if ( ($msrEepBlockDescriptor_ph->{$block}{'EEP_WRITEBACK_MOMENT'} eq "BEGPD") ||
				 ($msrEepBlockDescriptor_ph->{$block}{'EEP_WRITEBACK_MOMENT'} eq "ENDPD") )
			{
				$FeeNumberOfWriteCycles++;
			}
			if ($msrEepBlockDescriptor_ph->{$block}{'EEP_WRITEBACK_MOMENT'} eq "BEGENDPD"){
				$FeeNumberOfWriteCycles += 2;
			}
			if ($msrEepBlockDescriptor_ph->{$block}{'EEP_PREDRIVE_SAVING'} =~ m/YES/i){
				$FeeNumberOfWriteCycles++;
			}
			my $len_correction = $msrEepBlockDescriptor_ph->{$block}{'EEP_BLOCK_SIZE'};
			my $robustness_config = 'FALSE';
			if ($blockname ne 'Envram'){
				$len_correction += 4;
			}
			else
			{
			    # Activate the Fee robustness feature for the ENVRAM
			    $robustness_config = 'TRUE';
			}
		    conf_process::Push(
		    	"Adapter",
		    	["Fee"],
	    		{
	    			'Fee__KEY'  => {'content' => 'Fee'},
		    		'FeeBlockConfiguration' => {
		    			'FeeBlockConfiguration__KEY' => {'content' => "$blockname"},
#		    			'FeeBlockNumber'			 => {'content' => "$$ecucNvMBlockDescriptor_ph{$block}{NvMNvBlockNum}"},
		    			'FeeRbBlockPersistentId'	 => {'content' => "$msrEepBlockDescriptor_ph->{$block}{'EEP_BLOCK_UUID'}"},
						'FeeBlockSize'			     => {'content' => "$len_correction"},   # Eep adds 4 Bytes for content hash. Size to Fee is greater then to the user...
	 					'FeeRbDeviceIndex'			 => {'content' => "0"},
						'FeeImmediateData'			 => {'content' => "FALSE"},
						'FeeNumberOfWriteCycles'	 => {'content' => "$FeeNumberOfWriteCycles"},
                        'FeeRbSecLevel'              => {'content' => "$seclevel"},
###                        'FeeNVMBlkIdx'               => {'content' => "$cnt"},
                        'FeeRbOrigin'                => {'content' => "ADAPTER"},
                        'FeeRbCallbackEnd'           => {'content' => "$FeeCallBackEnd"},
					    'FeeRbCallbackError'         => {'content' => "$FeeCallBackError"},
					    'FeeRbRobustness'            => {'content' => "$robustness_config"}
		    			},
		    		},
		    	'/AUTOSAR_Fee/EcucModuleDefs'
		    );
		}
	}
}
#**********************************************************************************************************************
# Generator methods
#**********************************************************************************************************************
#**********************************************************************************************************************
#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) FeeBlockDescriptor information [IN]
# $_[4]: Name of template file
# $_[5]: Reference to layout hash [IN]
# $_[6]: Reference to global configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
	# Store supplied information
	my $nameAction_s         = $_[0];
	my $dirSource_s          = $_[1];
	my $dirDestination_s     = $_[2];
	my $msrEepBlockConfig_ph = $_[3];
	my $nameTemplateFile_s 	 = $_[4];
	my $Layout_hs            = $_[5];
	my $glbCfg               = $_[6];

	my $nameGenFile_s 	   = 'rba_EepAdaptDGS_Cfg.c';	# name of required, generated AUTOSAR configuration file

	# Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
	my $contentsGenFile_s = '';
	open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
	{
		local $/;
		$contentsGenFile_s = <TEMPLATE>;
	}
	close(TEMPLATE);

	# Generate c-structure for this block
	my %DataType_hs = rba_EepAdaptDGS_TransTemplate->GetEepDataTypes();
	my $blocktemplate = '';
	my $AdapterUsed = 0;
	my $list_firstinit = '';
	my $list_replace = '';
	my $list_repl_2 = '';
	my $BlkProp = sprintf " /* %-50s, %-50s, %-50s , %-50s, %-50s ,%-4s, %-6s, %-50s */\n", "FirstInitCallBackFkt", "Pointer 2 Firstinitvalues", "Pointer 2 Replacementvalues", "Pointer 2 Migrationvalues",
						  "Pointer 2 Eepram", "Len", "Flags", "Fee Access blocknr";
	$BlkProp .= " /* MISRA RULE 11.4 VIOLATION: Type cast neccessary, cause of generic uint8 pointer in configuration structure */\n";

	my $biggestBlock = 0;
    my $sumidentstring = "";
    my $sumidentstartvalue = "1";

	foreach my $blk (sort numerisch keys %$msrEepBlockConfig_ph){
		my $BlkName = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_NAME'};
		$blocktemplate .= rba_EepAdaptDGS_TransTemplate->GetEepBlkTemplateForHeader();
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_SIZE'} > $biggestBlock){
            if ($BlkName ne "Envram"){
                # the biggest block is used for generating an array with defaultvalues. Because Envram has no Replace-
                # Firstinit- or Defaultvalues, the blocksize of ENVRAM must not be considered
                $biggestBlock = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_SIZE'};
            }
		}
		my $feeMacro = "FeeConf_FeeBlockConfiguration_".$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_NAME'};

		# generate firstinitialization list
		# ---------------------------------
		# even if FIRSTINITVALUES = REPLACEMENT-VALUES, an entry in the FIRSTINITIALIZATION table will be added
		# this solution is taken to reduce effort in old Mx17 Adapter
		my $block_list_firstinit = '';
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_FIRSTINIT_USED'} > 0){
			my $list_firstinit_tmp = '';
			foreach my $hashelement (sort numerisch keys %{$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_ELEMENTS}})
			{
                if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_FIRSTINIT_LIST'}){
                    if (($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_COLUMN'} == 1) && ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_ROW'} == 1)){
                        # non-arrays without braces
                        $list_firstinit_tmp .= "$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_FIRSTINIT_LIST'},";
                    }else{
                        # arrays with braces
                        $list_firstinit_tmp .=  "{$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_FIRSTINIT_LIST'}},";
                    }
                }else{
                    # For this element no first init values are defined
                    if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_ROW'} > 1){
                        $list_firstinit_tmp .= "{";
                        for (my $i = 0; $i < $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_ROW'}; $i++){
                            $list_firstinit_tmp .= "{";
                            for (my $j = 0; $j < ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_COLUMN'} - 1); $j++){
                                $list_firstinit_tmp .= "0,";
                            }
                            $list_firstinit_tmp .= "0},";
                        }
                        $list_firstinit_tmp =~ s/,$//; #Remove last ","
                        $list_firstinit_tmp .= "},";
                    }else{
                        if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_COLUMN'} > 1){
                            $list_firstinit_tmp .= "{";
                            for (my $i = 0; $i < ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_COLUMN'} - 1); $i++){
                            	$list_firstinit_tmp .= "0,";
                          	}
                        	$list_firstinit_tmp .= "0},";
                       	}else{
                        	$list_firstinit_tmp .= "0,";
                   		}
                   	}
               	}
            }
            $block_list_firstinit = $list_firstinit_tmp;
			$block_list_firstinit =~ s/,$//; #Remove last ",";
            $list_firstinit_tmp .= sprintf "0x%04x",$msrEepBlockConfig_ph->{$blk}{'EEP_CONTENT_HASH'};
#			$list_firstinit_tmp =~ s/,$//; #Remove last ",";
            $list_firstinit_tmp = "{${list_firstinit_tmp}}";
            if (($msrEepBlockConfig_ph->{$blk}{'EEP_FIRSTINIT_VALUES'} eq "REPLACEVALUES") || ($msrEepBlockConfig_ph->{$blk}{'EEP_FIRSTINIT_VALUES'} eq "DEFAULTVALUES")){
            	$list_firstinit .= "/* static const Eep_${BlkName}_t Eep_FirstInitList_${BlkName}_cs = $list_firstinit_tmp;  $BlkName has replacevalues as firstinitivalues! */\n";
            }else{
				$list_firstinit .= "static const Eep_FIR_${BlkName}_t Eep_FirstInitList_${BlkName}_cs = $list_firstinit_tmp; /* $BlkName */\n";
            }
		}
		# generate replacementvalue list
		# ------------------------------
		my $block_list_replace = '';
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_REPLACEVALUES_USED'} > 0)
		{
			my $list_replace_tmp = '';
			foreach my $hashelement (sort numerisch keys %{$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_ELEMENTS}})
			{
                # Value list
                if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_REPLACE_LIST'}){
                    if (($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_COLUMN'} == 1) && ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_ROW'} == 1)){
                        # non-arrays without braces
                        $list_replace_tmp .= "$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_REPLACE_LIST'},";
                    }else{
                        # arrays with braces
                        $list_replace_tmp .=  "{$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_REPLACE_LIST'}},";
                    }
                }else{
                    # For this element no first init values are defined
                    if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_ROW'} > 1){
                        $list_replace_tmp .= "{";
                        for (my $i = 0; $i < $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_ROW'}; $i++){
                            $list_replace_tmp .= "{";
                            for (my $j = 0; $j < ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_COLUMN'} - 1); $j++){
                                $list_replace_tmp .= "0,";
                            }
                            $list_replace_tmp .= "0},";
                        }
                        $list_replace_tmp .= "},";
                    }else{
                        if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_COLUMN'} > 1){
                            $list_replace_tmp .= "{";
                            for (my $i = 0; $i < ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_COLUMN'} - 1); $i++){
                            	$list_replace_tmp .= "0,";
                          	}
                        	$list_replace_tmp .= "0},";
                       	}else{
                        	$list_replace_tmp .= "0,";
                   		}
                   	}
               	}
            }
            $block_list_replace = $list_replace_tmp;
			$block_list_replace =~ s/,$//; #Remove last ","
			$list_replace_tmp .= sprintf "0x%04x",$msrEepBlockConfig_ph->{$blk}{'EEP_CONTENT_HASH'};
			#$list_replace_tmp =~ s/,$//; #Remove last ","
			$list_replace_tmp = "{${list_replace_tmp}}";
            $list_replace .= "static const Eep_FIR_${BlkName}_t Eep_RepList_${BlkName}_cs = $list_replace_tmp;\n";
		}
		else
		{
		  $block_list_replace = 'NONE';
		}

		my $block_list_default = '';
		my $default_elem = '';

		# create default list for export report only
		foreach my $hashelement (sort numerisch keys %{$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_ELEMENTS}})
		{
		  $default_elem = join(',',(0) x $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_COLUMN'});

		  if (($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_COLUMN'} > 1) ||
		      ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_ROW'} > 1))
		  {
		    # here braces are needed
			$default_elem = '{'.$default_elem.'}';

            # if two dim
			if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_ROW'} > 1)
		    {
			  $default_elem = join(',',($default_elem) x $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$hashelement}{'EEP_ARRAY_ROW'});
			  $default_elem = '{'.$default_elem.'}';
	        }
		  }
		  $block_list_default.=$default_elem.=',';
		}
		$block_list_default =~ s/,$//; #Remove last ","
		my $FirstInitPtr = "NULL_PTR";
		my $ReplPtr		 = "NULL_PTR";
		my $MigVal_ptr   = "NULL_PTR";

		my $FirstInitList = '';
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_FIRSTINIT_USED'} > 0){
			if ($msrEepBlockConfig_ph->{$blk}{'EEP_FIRSTINIT_VALUES'} eq "REPLACEVALUES"){
				if ($msrEepBlockConfig_ph->{$blk}{'EEP_REPLACEVALUES_USED'} > 0){
					$FirstInitPtr = "(const uint8*)&(Eep_RepList_${BlkName}_cs)";
					$FirstInitList = $block_list_replace;
				}
			}else{
				$FirstInitPtr = "(const uint8*)&(Eep_FirstInitList_${BlkName}_cs)";
				$FirstInitList = $block_list_firstinit;
			}
		}
		else
		{
		  # if there is not a single init value in the config --> no 1st init
		  $FirstInitList = 'NONE';
		}

		$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_DEFAULT_LIST'}   = $block_list_default;
		$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_REPLACE_LIST'}   = $block_list_replace;

		if ($msrEepBlockConfig_ph->{$blk}{'EEP_FIRSTINIT_VALUES'} eq "DEFAULTVALUES"){
			$FirstInitPtr = "Eep_DefaultValues_cau8";
			$FirstInitList = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_DEFAULT_LIST'}
		}
		$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_FIRSTINIT_LIST'} = $FirstInitList;
		my $FirstInitCallBack = 'NULL_PTR';
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_CALLBACK_FUNC'} ne ''){
			$FirstInitCallBack = "&".$msrEepBlockConfig_ph->{$blk}{'EEP_CALLBACK_FUNC'};
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_REPLACEVALUES_USED'} > 0){
			$ReplPtr = "(const uint8*)&Eep_RepList_${BlkName}_cs";
		}
		my $Len = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_SIZE'};

		if ($msrEepBlockConfig_ph->{$blk}{'EEP_MIGRATION_VALUES'} eq "DEFAULTVALUES"){
			$MigVal_ptr = "Eep_DefaultValues_cau8";
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_MIGRATION_VALUES'} eq "FIRSTINITVALUES"){
			$MigVal_ptr = $FirstInitPtr;
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_MIGRATION_VALUES'} eq "REPLACEVALUES"){
			$MigVal_ptr = $ReplPtr;
		}

		# calculate Blockflags in the configuration table
		my $BlkStatus = 0;
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_WRITE_PERMISSION'} eq "YES"){
			$BlkStatus |= 0x80 ;
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_READ_PERMISSION'} eq "YES"){
			$BlkStatus |= 0x40 ;
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_FIRSTINIT_VALUES'} eq "DEFAULTVALUES"){
			$BlkStatus |= 0x20;
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_PREDRIVE_SAVING'} eq "YES"){
			$BlkStatus |= 0x10;
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_WRITEBACK_MOMENT'} eq "BEGPD"){
			$BlkStatus |= 0x04;
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_WRITEBACK_MOMENT'} eq "ENDPD"){
			$BlkStatus |= 0x08;
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_WRITEBACK_MOMENT'} eq "BEGENDPD"){
			$BlkStatus |= 0x0C;
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_CHECKSUM'} eq "YES"){
			$BlkStatus |= 0x02;
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_MIGRATION'} eq "YES"){
			$BlkStatus |= 0x01;
		}
		my $addrEepram = 'NULL_PTR';
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_IN_RAM'} eq "YES"){
			$addrEepram = "(uint8*)&Eep_Ram_s.${BlkName}_s";
		}
        my $BlkContent = $msrEepBlockConfig_ph->{$blk}{'EEP_CONTENT_HASH'};

        $BlkProp .= sprintf "  { %-50s, %-50s, %-50s , %-50s, %-50s ,%-4s, 0x%04X, 0x%04X, %-50s}, /* Configuration of block %-30s */\n", $FirstInitCallBack, $FirstInitPtr, $ReplPtr, $MigVal_ptr, $addrEepram, $Len, $BlkStatus, $BlkContent, $feeMacro, $BlkName;

        # Put hash values for summary ident together
        $sumidentstring .= rba_EepAdaptDGS_Check_Proc->crc16($BlkName);
        $sumidentstring .= $msrEepBlockConfig_ph->{$blk}{'EEP_CONTENT_HASH'};
        $sumidentstring .= $msrEepBlockConfig_ph->{$blk}{'EEP_SECURITY_LEVEL'};

        # Calculate start value of summary ident calculation
        $sumidentstartvalue += $Len;

	}
    $$Layout_hs = sprintf "%#010xul", rba_EepAdaptDGS_Check_Proc->crc32($sumidentstring,$sumidentstartvalue);

	# remove the last , in the configuration table for $BlkProp
    $BlkProp = reverse ($BlkProp);
	$BlkProp =~ s/,//; #Remove last ","
	$BlkProp = reverse ($BlkProp);

	while ($biggestBlock % 4){
		$biggestBlock++;
	}
    $biggestBlock += 4;
	my $Eep_DefaultValue =  "#define RBA_EEPADAPTDGS_START_SEC_CONST_8\n"
							."#include \"rba_EepAdaptDGS_MemMap.h\"\n"
							."const uint8 Eep_DefaultValues_cau8[$biggestBlock]={";
	for (my $i=0;$i<$biggestBlock;$i++){
		$Eep_DefaultValue .= "0,";
	}
	chop($Eep_DefaultValue);
	$Eep_DefaultValue .= "}; /* Flash array containing defaultvalues for transparent access */";
	$Eep_DefaultValue .= "\n#define RBA_EEPADAPTDGS_STOP_SEC_CONST_8\n";
	$Eep_DefaultValue .= "#include \"rba_EepAdaptDGS_MemMap.h\"\n";

	$contentsGenFile_s =~ s/<\/DEFAULTVALUES\/>/$Eep_DefaultValue/i;
	$contentsGenFile_s =~ s/<\/SINGLE_FIRSTINIT_LISTS\/>/$list_firstinit/i;
	$contentsGenFile_s =~ s/<\/SINGLE_REPLACE_LISTS\/>/$list_replace/i;
	$contentsGenFile_s =~ s/<\/BLOCK_PROP\/>/$BlkProp/i;
    $contentsGenFile_s =~ s/<\/LAYOUT_HASH\/>/$$Layout_hs/i;

    # Diagnosis callback
	my $diagClbck = $glbCfg->{'EEP_DIAG_CALLBACK_FUNC'};
	if ($diagClbck ne 'NULL_PTR') {
		# Diagnosis callback is used
		$diagClbck = '&' . $diagClbck;
	}
    $contentsGenFile_s =~ s/<\/DIAG_CLBCK\/>/$diagClbck/i;

	# Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgPavast: Generates the pre-compile time pavast file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) FeeBlockDescriptor information [IN]
# $_[4]: Name of template file
# $_[5]: Reference to global configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgPavast
{
	# Store supplied information
	my $nameAction_s         = $_[0];
	my $dirSource_s          = $_[1];
	my $dirDestination_s     = $_[2];
	my $msrEepBlockConfig_ph = $_[3];
	my $nameTemplateFile_s 	 = $_[4];
	my $glbCfg               = $_[5];

	my $nameGenFile_s = 'rba_EepAdaptDGS_Cfg_pavast.xml';

    my $numBlock = scalar (keys %$msrEepBlockConfig_ph);

	# Generate pavast only if adapter is used
    if ($numBlock > 0)
    {
    	# Load the template file
	    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
		my $contentsGenFile_s = '';
		open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
		{
			local $/;
			$contentsGenFile_s = <TEMPLATE>;
		}
		close(TEMPLATE);

    	$contentsGenFile_s =~ s/<\/NUM_MX17_BLOCKS\/>/$numBlock/i;

	    # Write the filled out template to the output file
	    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
		conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
    }
    else
    {
    	conf_process::Log("File \"$nameGenFile_s\".");
    }
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates report of the configuration
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) FeeBlockDescriptor information [IN]
# $_[4]: Name of template file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReport {
	# Store supplied information
	my $nameAction_s         = $_[0];
	my $dirSource_s          = $_[1];
	my $dirDestination_s     = $_[2];
	my $msrEepBlockConfig_ph = $_[3];
	my $nameTemplateFile_s 	 = $_[4];
	my $Layout_hs            = $_[5];
	my $contentsGenFile_s = "";
	my $predrive = 'NO';
	my $begPostDrv = 'NO';
    my $endPostDrv = 'NO';
	my $writeback = 'NONE';
	my $blockInRam = 'NO';
	my $checksum = 'NO';
	my $migration = 'NO';
	my $migrationValues = 'NONE';
	my $firstinitValues = 'NONE';
	my $confHash;
	my $nameGenFileTxt_s = 'rba_EepAdaptDGS_Report.txt';
	my $nameGenFileXML_s = 'rba_EepAdaptDGS_Report.xml';
    my $blockConfig_s = "";
    my $blockContent_s = "";
    my $blockContentXML_s = "<EEP_BLOCK_OVERVIEW>\n";
    my $blockXML_s = "";
    my $blockLineXML_s = "";
    my $blockOverviewXML_s = "";
	my %DataType_hs = rba_EepAdaptDGS_TransTemplate->GetEepDataTypes();
    my $element_line;
    my @firstInitList_a;
    my @ReplaceInitList_a;
    my $addLineFirst;
    my $addLineReplace;
    my $cnt;

    my $blockTemplateXML_s = <<EEP_BLOCK_CONTENT;
    <EEP_BLOCK>
       <EEP_BLOCK_NAME>__EEP_BLOCK_NAME__</EEP_BLOCK_NAME>
       <EEP_BLOCK_INDEX>__EEP_BLOCK_INDEX__</EEP_BLOCK_INDEX>
       <EEP_BLOCK_SIZE>__EEP_BLOCK_SIZE__</EEP_BLOCK_SIZE>
       <EEP_BLOCK_SECURITY_LEVEL>__EEP_BLOCK_SECURITY_LEVEL__</EEP_BLOCK_SECURITY_LEVEL>
       <EEP_BLOCK_CALLBACK>__EEP_BLOCK_CALLBACK__</EEP_BLOCK_CALLBACK>
       <EEP_BLOCK_PREDRIVE>__EEP_BLOCK_PREDRIVE__</EEP_BLOCK_PREDRIVE>
       <EEP_BLOCK_BEGPOSTDRIVE>__EEP_BLOCK_BEGPOSTDRIVE__</EEP_BLOCK_BEGPOSTDRIVE>
       <EEP_BLOCK_ENDPOSTDRIVE>__EEP_BLOCK_ENDPOSTDRIVE__</EEP_BLOCK_ENDPOSTDRIVE>
       <EEP_BLOCK_FIRSTINIT_LIST>__EEP_BLOCK_FIRSTINIT_LIST__</EEP_BLOCK_FIRSTINIT_LIST>
       <EEP_BLOCK_REPLACE_LIST>__EEP_BLOCK_REPLACE_LIST__</EEP_BLOCK_REPLACE_LIST>
       <EEP_BLOCK_DEFAULT_LIST>__EEP_BLOCK_DEFAULT_LIST__</EEP_BLOCK_DEFAULT_LIST>
       <EEP_BLOCK_FIRSTINIT_VALUES>__EEP_BLOCK_FIRSTINITVALUES__</EEP_BLOCK_FIRSTINIT_VALUES>
       <EEP_BLOCK_MIGRATION_VALUES>__EEP_BLOCK_MIGRATIONVALUES__</EEP_BLOCK_MIGRATION_VALUES>
       <EEP_BLOCK_MIGRATION>__EEP_BLOCK_MIGRATION__</EEP_BLOCK_MIGRATION>
       <EEP_BLOCK_CONFHASH>__EEP_BLOCK_CONFHASH__</EEP_BLOCK_CONFHASH>
       <EEP_BLOCK_BLOCKINRAM>__EEP_BLOCK_BLOCKINRAM__</EEP_BLOCK_BLOCKINRAM>
       <EEP_BLOCK_CHECKSUM>__EEP_BLOCK_CHECKSUM__</EEP_BLOCK_CHECKSUM>
       <EEP_BLOCK_CONTENT>
__EEP_BLOCK_CONTENT__
       </EEP_BLOCK_CONTENT>
    </EEP_BLOCK>

EEP_BLOCK_CONTENT

    my $blockContentTemplate_s = <<EEP_BLOCK_LINE;
           <EEP_ELEMENT>
               <EEP_BLOCK_ELEMENT_NAME>__EEP_ELEMENT_NAME__</EEP_BLOCK_ELEMENT_NAME>
               <EEP_BLOCK_ELEMENT_TYPE>__EEP_ELEMENT_TYPE__</EEP_BLOCK_ELEMENT_TYPE>
               <EEP_BLOCK_ELEMENT_OFFSET>__EEP_ELEMENT_OFFSET__</EEP_BLOCK_ELEMENT_OFFSET>
               <EEP_BLOCK_ELEMENT_SIZE>__EEP_ELEMENT_SIZE__</EEP_BLOCK_ELEMENT_SIZE>
               <EEP_BLOCK_ELEMENT_FIRSTINIT>__EEP_ELEMENT_FIRSTINIT__</EEP_BLOCK_ELEMENT_FIRSTINIT>
               <EEP_BLOCK_ELEMENT_REPLACE>__EEP_ELEMENT_REPLACE__</EEP_BLOCK_ELEMENT_REPLACE>
           </EEP_ELEMENT>
EEP_BLOCK_LINE


	# Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
	open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
	{
		local $/;
		$contentsGenFile_s = <TEMPLATE>;
	}
	close(TEMPLATE);

    foreach my $blk (sort numerisch keys %$msrEepBlockConfig_ph){
		$predrive = 'NO';
		$begPostDrv = 'NO';
		$endPostDrv = 'NO';
		$writeback = 'NONE';
		$blockInRam = 'NO';
		$checksum = 'NO';
		$migration = 'PART';
		$migrationValues = 'NONE';
		$firstinitValues = 'NONE';
		$confHash = 0x0000;

		my $BlkName     = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_NAME'};
		my $BlkSecLevel = $msrEepBlockConfig_ph->{$blk}{'EEP_SECURITY_LEVEL'};
		if ($BlkSecLevel eq '3') {
            $BlkSecLevel = '3 -> 2';
		}
		my $BlkSize     = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_SIZE'};
        my $BlkCallback = 'NONE';

		if ($msrEepBlockConfig_ph->{$blk}{'EEP_CALLBACK_FUNC'} ne ''){
             $BlkCallback = $msrEepBlockConfig_ph->{$blk}{'EEP_CALLBACK_FUNC'};
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_WRITE_PERMISSION'} eq "YES"){
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_READ_PERMISSION'} eq "YES"){
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_FIRSTINIT_VALUES'} eq "FIRSTINITVALUES"){
		    $firstinitValues = 'FIRSTINIT';
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_FIRSTINIT_VALUES'} eq "REPLACEVALUES"){
		    $firstinitValues = 'REPLACE';
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_FIRSTINIT_VALUES'} eq "DEFAULTVALUES"){
		    $firstinitValues = 'DEFAULT';
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_MIGRATION_VALUES'} eq "DEFAULTVALUES"){
			$migrationValues = 'DEFAULT';
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_MIGRATION_VALUES'} eq "FIRSTINITVALUES"){
			$migrationValues = 'FIRSTINIT';
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_MIGRATION_VALUES'} eq "REPLACEVALUES"){
			$migrationValues = 'REPLACE';
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_PREDRIVE_SAVING'} eq "YES"){
			$predrive = 'YES';
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_WRITEBACK_MOMENT'} eq "BEGPD"){
			$begPostDrv = 'YES';
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_WRITEBACK_MOMENT'} eq "ENDPD"){
			$endPostDrv = 'YES';
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_WRITEBACK_MOMENT'} eq "BEGENDPD"){
			$begPostDrv = 'YES';
			$endPostDrv = 'YES';
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_IN_RAM'} eq "YES"){
			$blockInRam = 'YES'
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_CHECKSUM'} eq "YES"){
			$checksum = 'YES';
		}
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_MIGRATION'} eq "YES"){
			$migration = 'FULL';
		}
		$confHash = $msrEepBlockConfig_ph->{$blk}{'EEP_CONTENT_HASH'};

        $blockConfig_s .= sprintf "| %-30s | %-8s | %-5s | %-20s | %-8s | %-10s | %-11s | %-9s | %-4s | 0x%-4X | %-10s | %-9s|\n", $BlkName, $BlkSecLevel, $BlkSize, $BlkCallback, $predrive, $begPostDrv, $endPostDrv, $migrationValues, $migration, $confHash, $blockInRam, $checksum;

		$blockContent_s .= "Block overview for $BlkName:\n";
		$blockContent_s .= "+---------------------------------------------------------------------------------------------+\n";
        $blockContent_s .= "|         Element name           |     Data Type     |  Offset  | Size | First Init | Replace |\n";
		$blockContent_s .= "+---------------------------------------------------------------------------------------------+\n";

#$predrive, $begPostDrv, $endPostDrv, $migrationValues, $migration, $confHash, $blockInRam, $checksum
        if ($BlkName ne "Envram") {
            $blockXML_s = $blockTemplateXML_s;
            $blockXML_s =~ s/__EEP_BLOCK_NAME__/$BlkName/i;
			$blockXML_s =~ s/__EEP_BLOCK_INDEX__/$blk/i;
            $blockXML_s =~ s/__EEP_BLOCK_SIZE__/$BlkSize/i;
            $blockXML_s =~ s/__EEP_BLOCK_SECURITY_LEVEL__/$BlkSecLevel/i;
            $blockXML_s =~ s/__EEP_BLOCK_CALLBACK__/$BlkCallback/i;

            $blockXML_s =~ s/__EEP_BLOCK_PREDRIVE__/$predrive/i;
            $blockXML_s =~ s/__EEP_BLOCK_BEGPOSTDRIVE__/$begPostDrv/i;
            $blockXML_s =~ s/__EEP_BLOCK_ENDPOSTDRIVE__/$endPostDrv/i;
            $blockXML_s =~ s/__EEP_BLOCK_FIRSTINIT_LIST__/$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_FIRSTINIT_LIST}/i;
            $blockXML_s =~ s/__EEP_BLOCK_REPLACE_LIST__/$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_REPLACE_LIST}/i;
			$blockXML_s =~ s/__EEP_BLOCK_DEFAULT_LIST__/$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_DEFAULT_LIST}/i;
            $blockXML_s =~ s/__EEP_BLOCK_MIGRATIONVALUES__/$migrationValues/i;
			$blockXML_s =~ s/__EEP_BLOCK_FIRSTINITVALUES__/$firstinitValues/i;
            $blockXML_s =~ s/__EEP_BLOCK_MIGRATION__/$migration/i;
            my $tmpStr_s = sprintf("0x%X", $confHash);
            $blockXML_s =~ s/__EEP_BLOCK_CONFHASH__/$tmpStr_s/i;
            $blockXML_s =~ s/__EEP_BLOCK_BLOCKINRAM__/$blockInRam/i;
            $blockXML_s =~ s/__EEP_BLOCK_CHECKSUM__/$checksum/i;
        }

        $blockOverviewXML_s = "";
		foreach my $element (sort numerisch keys %{$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_ELEMENTS}}){
	        my $elemen_name = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_ELEMENT_NAME'};
	        my $dataType = $DataType_hs{$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_DATA_TYPE'}}[0];
	        my $dataTypeEnding = $DataType_hs{$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_DATA_TYPE'}}[1];
	        my $elemen_offset = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'ELEMENT_OFFSET'};
	        my $elemen_size = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'ELEMENT_SIZE'};
			my $EEP_ARRAY_COLUMN    = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_ARRAY_COLUMN'};
			my $EEP_ARRAY_ROW       = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_ARRAY_ROW'};
			my $EEP_FIRSTINIT_LIST  = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_FIRSTINIT_LIST'};
			my $EEP_REPLACE_LIST    = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_REPLACE_LIST'};

			my $postfix = '';
			if ($EEP_ARRAY_ROW>1){
				$postfix .= "\[$EEP_ARRAY_ROW\]";
			}
			if ($EEP_ARRAY_COLUMN>1){
				$postfix .= "\[$EEP_ARRAY_COLUMN\]";
			}
            $dataType .= $postfix;
            $dataType =~ s/\s*//g;
            @firstInitList_a = {};
            @ReplaceInitList_a = {};
            $addLineFirst = 0;
            $addLineReplace = 0;
            my $firstInit = 'NONE';
            my $replace = 'NONE';
            if ($EEP_FIRSTINIT_LIST ne '') {
                $firstInit = $EEP_FIRSTINIT_LIST;
                if (($EEP_ARRAY_ROW > 1) || ($EEP_ARRAY_COLUMN > 1)) {
                    @firstInitList_a = split(/,/, $firstInit);
                    $firstInit = "";
                    $addLineFirst = 1;
                }
            }
            if ($EEP_REPLACE_LIST ne '') {
                $replace = $EEP_REPLACE_LIST;
                if (($EEP_ARRAY_ROW > 1) || ($EEP_ARRAY_COLUMN > 1)) {
                    @ReplaceInitList_a = split(/,/, $replace);
                    $replace = "";
                    $addLineReplace = 1;
                }
            }
	        $blockContent_s .= sprintf "| %-30s | %-17s | %-8d | %-5d| %-10s | %-7s |\n", $elemen_name, $dataType, $elemen_offset, $elemen_size, $firstInit , $replace;
	        if ($BlkName ne "Envram") {
	            $blockLineXML_s = $blockContentTemplate_s;
                $blockLineXML_s =~ s/__EEP_ELEMENT_NAME__/$elemen_name/i;
                $blockLineXML_s =~ s/__EEP_ELEMENT_TYPE__/$dataType/i;
                $blockLineXML_s =~ s/__EEP_ELEMENT_OFFSET__/$elemen_offset/i;
                $blockLineXML_s =~ s/__EEP_ELEMENT_SIZE__/$elemen_size/i;
                $blockLineXML_s =~ s/__EEP_ELEMENT_FIRSTINIT__/$firstInit/i;
                $blockLineXML_s =~ s/__EEP_ELEMENT_REPLACE__/$replace/i;
	            $blockOverviewXML_s .=  $blockLineXML_s;
	        }
            if (($addLineFirst > 0) || ($addLineReplace > 0)){
                my $len1 = @firstInitList_a;
                my $len2 = @ReplaceInitList_a;
                if ($len1 == $len2) {
                    for  ($cnt=0; $cnt<$len1;$cnt++) {
                 	    my $byte1 = $firstInitList_a[$cnt];
                 	    my $byte2 = $ReplaceInitList_a[$cnt];
           	           $blockContent_s .= sprintf "| %-30s | %-17s | %-8s | %-5s| %-10s | %-7s |\n", " ", " ", " ", " ", $byte1, $byte2;
                    }
                }
                if ($len1 > $len2) {
                    for  ($cnt=0; $cnt<$len1;$cnt++) {
                	   my $byte1 = $firstInitList_a[$cnt];
           	           $blockContent_s .= sprintf "| %-30s | %-17s | %-8s | %-5s| %-10s | %-7s |\n", " ", " ", " ", " ", $byte1, "";
                    }
                }
                if ($len1 < $len2) {
                    for  ($cnt=0; $cnt<$len2;$cnt++) {
                	    my $byte1 = $ReplaceInitList_a[$cnt];
           	            $blockContent_s .= sprintf "| %-30s | %-17s | %-8s | %-5s| %-10s | %-7s |\n", " ", " ", " ", " ", "", $byte1;
                    }
                }
            }
   		    $blockContent_s .= "+---------------------------------------------------------------------------------------------+\n";
		}
        if ($BlkName ne "Envram") {
    		$blockXML_s =~ s/__EEP_BLOCK_CONTENT__/$blockOverviewXML_s/i;
	    	$blockContentXML_s .= $blockXML_s;
        }
        $blockContent_s .= "\n\n\n\n";
    }
 	$blockConfig_s .= '+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+';


#		foreach my $element (sort numerisch keys %{$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_ELEMENTS}}){
#			my $EEP_ARRAY_COLUMN    = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_ARRAY_COLUMN'};
#			my $EEP_ARRAY_ROW       = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_ARRAY_ROW'};
#			my $dataType       		= $DataType_hs{$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_DATA_TYPE'}}[0];
#			my $dataTypeEnding 		= $DataType_hs{$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_DATA_TYPE'}}[1];
#			my $EEP_ELEMENT_DESC    = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_ELEMENT_DESC'};
#			my $EEP_ELEMENT_NAME 	= $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_ELEMENT_NAME'};
#			my $EEP_FIRSTINIT_LIST  = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_FIRSTINIT_LIST'};
#			my $EEP_REPLACE_LIST    = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_REPLACE_LIST'};
#			my $ELEMENT_SIZE		= $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'ELEMENT_SIZE'};
#			my $ELEMENT_OFFSET		= $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'ELEMENT_OFFSET'};
#			$struct_flash .= "  $dataType ${EEP_ELEMENT_NAME}_";

    $blockContentXML_s .= "</EEP_BLOCK_OVERVIEW>\n";

	$contentsGenFile_s =~ s/<\/LAYOUT_HASH\/>/$Layout_hs/i;
	$contentsGenFile_s =~ s/<\/BLOCK_CONFIG_OVERVIEW\/>/$blockConfig_s/i;
	$contentsGenFile_s =~ s/<\/BLOCK_CONTENT\/>/$blockContent_s/i;
	$contentsGenFile_s =~ s/<\/BLOCK_CONTENT_XML\/>/$blockContentXML_s/i;

	# Write the filled out template to the output file as txt file
    conf_process::Log("Writing generated file \"$nameGenFileTxt_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFileTxt_s, $contentsGenFile_s);

	# Write the filled out template to the output file as xml file
    conf_process::Log("Writing generated file \"$nameGenFileXML_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFileXML_s, $contentsGenFile_s);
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
# $_[5]: Reference to global configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
	# Store supplied information
	my $nameAction_s         = $_[0];
	my $dirSource_s          = $_[1];
	my $dirDestination_s     = $_[2];
	my $msrEepBlockConfig_ph = $_[3];
	my $nameTemplateFile_s 	 = $_[4];
	my $glbCfg               = $_[5];

	my $nameGenFile_s 	   = 'rba_EepAdaptDGS_Cfg.h';	# name of required, generated AUTOSAR configuration file

	# Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
	my $contentsGenFile_s = '';
	open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
	{
		local $/;
		$contentsGenFile_s = <TEMPLATE>;
	}
	close(TEMPLATE);

	# Generate c-structure for this block
	my %DataType_hs = rba_EepAdaptDGS_TransTemplate->GetEepDataTypes();
	my $blocktemplate = '';
	my $AdapterUsed = 0;
	my $EepramTypeDef 		 		= "typedef struct\n{\n";
	my $FirstInitListTypeDef 		= "typedef struct\n{\n";
	my $ReplacemendValueListTypeDef = "typedef struct\n{\n";
	my $biggestBlock = 0;
	my %ExternalList;
    my $Envram_Index = 0;
    my $LayoutHashVal = 0;  # variable contains hashvalue over the complete layout
	my $BlkPropMapping_s = "";

    foreach my $blk (sort numerisch keys %$msrEepBlockConfig_ph){
        my $BlkName = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_NAME'};
		if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_SIZE'} > $biggestBlock){
            if ($BlkName ne "Envram"){
                # the biggest block is used for generating an array with defaultvalues. Because Envram has no Replace-
                # Firstinit- or Defaultvalues, the blocksize of ENVRAM must not be considered
                $biggestBlock = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_SIZE'};
            }
		}

        # Store blockindex of Envram
        if ($BlkName eq "Envram"){
            $Envram_Index = $blk;
        }

		$AdapterUsed = 1;
		$blocktemplate .= rba_EepAdaptDGS_TransTemplate->GetEepBlkTemplateForHeader();
		# ------------------------------------------------------------------------------------------------------------------
		# Rule for building structure for flash
		# typedef struct{
		#     <datatype> ElementName_<a?><datatype_ending>;		<datatype> .......... e.g. uint16
		#					:									<a?> ................ if column or row > 1 this is an array
		#					:									<datatype_ending> ... short datatype as extension e.g. u16
		# }Eep_<BlockName>_t;									<BlockName> ......... blockname#
		#
		# typedef struct
		# {
    	#	 real32  DXSl_ar32[2][12];
    	#	 uint8   Badpt_au8[2];
    	#	 uint8   Eep_FillByte_u8;
		# } Eep_FbcData_t;
		# ------------------------------------------------------------------------------------------------------------------
		my $struct_flash = "typedef struct{\n";

        my $function_access_makro = "\n/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */\n";
        $function_access_makro .= "#define EEP_".uc($msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME})."_BLOCK_LENGTH_NOT_USE_IN_API\t$msrEepBlockConfig_ph->{$blk}{'EEP_USER_BLOCK_SIZE'}\n\n";

		$function_access_makro .= "/* Access-makros to be used as parameter for Eep-Interface functions */\n";
		my $ram_access_makro = "/* Access-makros to be used as interface to access RAM-mirror */\n";
		my $BLOCKNAME = uc($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_NAME'});
        $function_access_makro .= "#define EEP_${BLOCKNAME} $blk,0,$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_SIZE'}\n";
        $ram_access_makro = "#define EEP_DA_${BLOCKNAME} Eep_Ram_s.$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}_s\n";

		my $FirstInitCallBack = 'NULL_PTR';
        if (($msrEepBlockConfig_ph->{$blk}{'EEP_CALLBACK_FUNC'} ne '') && ($msrEepBlockConfig_ph->{$blk}{'EEP_CALLBACK_FUNC'} ne 'NULL_PTR') &&
            ($msrEepBlockConfig_ph->{$blk}{'EEP_CALLBACK_FUNC'} ne 'NULL') && ($msrEepBlockConfig_ph->{$blk}{'EEP_CALLBACK_FUNC'} ne '0')){
			if (!exists ($ExternalList{$msrEepBlockConfig_ph->{$blk}{'EEP_CALLBACK_FUNC'}})){
				$ExternalList{$msrEepBlockConfig_ph->{$blk}{'EEP_CALLBACK_FUNC'}} = "extern boolean $msrEepBlockConfig_ph->{$blk}{'EEP_CALLBACK_FUNC'}(void);\n";
			}
		}

		foreach my $element (sort numerisch keys %{$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_ELEMENTS}}){
			my $EEP_ARRAY_COLUMN    = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_ARRAY_COLUMN'};
			my $EEP_ARRAY_ROW       = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_ARRAY_ROW'};
			my $dataType       		= $DataType_hs{$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_DATA_TYPE'}}[0];
			my $dataTypeEnding 		= $DataType_hs{$msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_DATA_TYPE'}}[1];
			my $EEP_ELEMENT_DESC    = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_ELEMENT_DESC'};
			my $EEP_ELEMENT_NAME 	= $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_ELEMENT_NAME'};
			my $EEP_FIRSTINIT_LIST  = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_FIRSTINIT_LIST'};
			my $EEP_REPLACE_LIST    = $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'EEP_REPLACE_LIST'};
			my $ELEMENT_SIZE		= $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'ELEMENT_SIZE'};
			my $ELEMENT_OFFSET		= $msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'ELEMENT_OFFSET'};
			$struct_flash .= "  $dataType ${EEP_ELEMENT_NAME}_";

			my $ELEMENTNAME = uc($EEP_ELEMENT_NAME);
            if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'ELEMENT_MACRO_GEN'} eq "YES"){
		        $function_access_makro .= "#define EEP_${BLOCKNAME}_${ELEMENTNAME}_";
		        $ram_access_makro 	   .= "#define EEP_DA_${BLOCKNAME}_${ELEMENTNAME}_";
            }
			my $prefix;
			if (($EEP_ARRAY_ROW>1) || ($EEP_ARRAY_COLUMN>1)){
				# data type is an array
				$struct_flash .= "a";
                if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'ELEMENT_MACRO_GEN'} eq "YES"){
	   			    $function_access_makro .= "A";
				    $ram_access_makro .= "A";
                }
				$prefix = "a";
			}
			$struct_flash .= "${dataTypeEnding}";
			$prefix .= "${dataTypeEnding}";
            if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'ELEMENT_MACRO_GEN'} eq "YES"){
      			$function_access_makro .= uc("${dataTypeEnding}");
        		$ram_access_makro 	   .= uc("${dataTypeEnding}");
            }

			if ($EEP_ARRAY_ROW>1){

				$struct_flash .= "\[$EEP_ARRAY_ROW\]";
			}
			if ($EEP_ARRAY_COLUMN>1){
				$struct_flash .= "\[$EEP_ARRAY_COLUMN\]";
			}
			$struct_flash .= ";\n";

            if ($msrEepBlockConfig_ph->{$blk}{'EEP_BLOCK_ELEMENTS'}{$element}{'ELEMENT_MACRO_GEN'} eq "YES"){
     			$function_access_makro .= "	$blk,$ELEMENT_OFFSET,$ELEMENT_SIZE\n";
        		$ram_access_makro	   .= "    Eep_Ram_s.$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}_s.${EEP_ELEMENT_NAME}_${prefix}\n";


    			# for arrays it is necessary to create an accessmakro for each element
    			if (($EEP_ARRAY_ROW > 1) && ($EEP_ARRAY_COLUMN > 1)){
    				my $elementsize = $DataType_hs{$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_ELEMENTS}{$element}{EEP_DATA_TYPE}}[2];
    				my $elementoffset = $ELEMENT_OFFSET;
    				for (my $row = 0; $row<$EEP_ARRAY_ROW; $row++){
    					for (my $column = 0; $column<$EEP_ARRAY_COLUMN;$column++){
    						$function_access_makro .= "#define EEP_${BLOCKNAME}_${ELEMENTNAME}_A_${row}_${column}_".uc("${dataTypeEnding}");
    						$function_access_makro .= "    $blk,$elementoffset,$elementsize\n";
    						$ram_access_makro	   .= "#define EEP_DA_${BLOCKNAME}_${ELEMENTNAME}_A_${row}_${column}_".uc("${dataTypeEnding}");
    						$ram_access_makro	   .= "    Eep_Ram_s.$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}_s.${EEP_ELEMENT_NAME}_${prefix}\[$row\]\[$column\]\n";
    						$elementoffset += $elementsize;
    					}
    				}
    			}else{
    				if ($EEP_ARRAY_ROW > 1){
    					my $elementsize = $DataType_hs{$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_ELEMENTS}{$element}{EEP_DATA_TYPE}}[2];
    					my $elementoffset = $ELEMENT_OFFSET;
    					for (my $row = 0; $row<$EEP_ARRAY_ROW; $row++){
    						$function_access_makro .= "#define EEP_${BLOCKNAME}_${ELEMENTNAME}_A_${row}_".uc("${dataTypeEnding}");
    						$function_access_makro .= "    $blk,$elementoffset,$elementsize\n";
    						$ram_access_makro	   .= "#define EEP_DA_${BLOCKNAME}_${ELEMENTNAME}_A_${row}_".uc("${dataTypeEnding}");
    						$ram_access_makro	   .= "    Eep_Ram_s.$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}_s.${EEP_ELEMENT_NAME}_${prefix}\[$row\]\n";
    						$elementoffset += $elementsize;
    					}
    				}else{
    					if ($EEP_ARRAY_COLUMN > 1){
    						# I think this combination was not allowed in Mx17 environment
    						my $elementsize = $DataType_hs{$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_ELEMENTS}{$element}{EEP_DATA_TYPE}}[2];
    						my $elementoffset = $ELEMENT_OFFSET;
    						for (my $column = 0; $column<$EEP_ARRAY_COLUMN; $column++){
    							$function_access_makro .= "#define EEP_${BLOCKNAME}_${ELEMENTNAME}_A_${column}_".uc("${dataTypeEnding}");
    							$function_access_makro .= "    $blk,$elementoffset,$elementsize\n";
    							$ram_access_makro	   .= "#define EEP_DA_${BLOCKNAME}_${ELEMENTNAME}_A_${column}_".uc("${dataTypeEnding}");
    							$ram_access_makro	   .= "    Eep_Ram_s.$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}_s.${EEP_ELEMENT_NAME}_${prefix}\[$column\]\n";
    							$elementoffset += $elementsize;
    						}
    					}else{
    						# current element is not an array
    					}
    				}
    			}
            }
		}
		my $struct_ram = $struct_flash;
		if ($msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_IN_RAM} =~ m/YES/i){
			# generate typedef for RAM-Mirror
			$EepramTypeDef .= "  Eep_$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}Ram_t $msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}_s;\n";
			if ($msrEepBlockConfig_ph->{$blk}{EEP_CHECKSUM} =~ m/YES/i){
				# block has a checksum in RAM-mirror
				$struct_ram .= "  uint32  Eep_CheckSum_u32;\n"
			}else{
				# block has no checksum in RAM-mirror
			}
			$struct_ram .= "} Eep_$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}Ram_t;";
		}else{
			# block is not in RAM --> not structure for RAM-Mirror necessary! */
			$struct_ram = "/* block is not in RAM! */";
			$ram_access_makro = "/* block is not in RAM! */";
		}
		my $struct_fir = $struct_flash;
		$struct_flash  .= "} Eep_$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}_t;";

		$struct_fir .= "   uint16 ContentHash_u16;\n";
        $struct_fir  .= "} Eep_FIR_$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}_t;";

		if ($msrEepBlockConfig_ph->{$blk}{EEP_FIRSTINIT_USED}){
			$FirstInitListTypeDef .= "  Eep_$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}_t $msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}_s;\n";
		}
		if ($msrEepBlockConfig_ph->{$blk}{EEP_REPLACEVALUES_USED}){
			$ReplacemendValueListTypeDef .= "  Eep_$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}_t $msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}_s;\n";
		}
		$blocktemplate =~ s/<\/EEP_BLOCKNAME\/>/$msrEepBlockConfig_ph->{$blk}{EEP_BLOCK_NAME}/i;
		$blocktemplate =~ s/<\/EEP_BLOCK_STRUCT_FLASH\/>/$struct_flash/i;
        $blocktemplate =~ s/<\/EEP_BLOCK_STRUCT_FIRSTINIT_AND_REPLACE\/>/$struct_fir/i;
		$blocktemplate =~ s/<\/EEP_BLOCK_STRUCT_RAM\/>/$struct_ram/i;
		$blocktemplate =~ s/<\/EEP_INTERFACE_DEFINES\/>/$function_access_makro/i;
		$blocktemplate =~ s/<\/EEP_RAM_DEFINES\/>/$ram_access_makro/i;
	}
	$EepramTypeDef .= "} Eep_Ram_t;";
	$FirstInitListTypeDef .= "} Eep_FirstInitList_t;";
	$ReplacemendValueListTypeDef .= "} Eep_ReplaceList_t;";

	$contentsGenFile_s =~ s/<\/EEPRAM_TYPE_DEFINITION\/>/$EepramTypeDef/i;
	$contentsGenFile_s =~ s/<\/EEP_BLOCK_REPLACEMENT\/>/$blocktemplate/i;
	$contentsGenFile_s =~ s/<\/EEP_ADAPTER_USED\/>/$AdapterUsed/i;
	# biggest block has to be a multiple of 4
	while ($biggestBlock % 4){
		$biggestBlock++;
	}
	my $numBlock = scalar (keys %$msrEepBlockConfig_ph);
	$contentsGenFile_s =~ s/<\/NUM_MX17_BLOCKS\/>/$numBlock/i;
	$contentsGenFile_s =~ s/<\/BIGGEST_BLOCK\/>/$biggestBlock/i;
	$contentsGenFile_s =~ s/<\/EEP_FIRSTINIT_TYPEDEF\/>/$FirstInitListTypeDef/i;
	$contentsGenFile_s =~ s/<\/EEP_REPLACEVAL_TYPEDEF\/>/$ReplacemendValueListTypeDef/i;
	my $FirstInitExtList = '';
	foreach (sort keys %ExternalList){
		$FirstInitExtList .= "$ExternalList{$_}";
	}
	$contentsGenFile_s =~ s/<\/EEP_EXTERNALS\/>/$FirstInitExtList/i;

    # replace envram blockindex in configuration headerfile
    $contentsGenFile_s =~ s/<\/ENVRAM_BLK_IDX\/>/$Envram_Index/i;

    my $diagClbck = $glbCfg->{'EEP_DIAG_CALLBACK_FUNC'};
	my $diagClbckExtern;

	if ($diagClbck ne 'NULL_PTR') {
		# Diagnosis callback is used
		$diagClbckExtern = "extern void ${diagClbck}(uint16 xBlkIdx_u16, uint8 xMode_e, uint8 stOrder_u8);";
	} else {
		# Diagnosis callback is not used
		$diagClbckExtern = '/* Diagnosis callback not used */';
	}
	$contentsGenFile_s =~ s/<\/DIAG_CLBCK_EXTERN\/>/$diagClbckExtern/i;

	# Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);

}

#----------------------------------------------------------------------------------------------------------------------
# GenerateEepH: Generates the Eep.h file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) FeeBlockDescriptor information [IN]
# $_[4]: Name of template file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateEepH
{
	# Store supplied information
	my $nameAction_s         = $_[0];
	my $dirSource_s          = $_[1];
	my $dirDestination_s     = $_[2];
	my $msrEepBlockConfig_ph = $_[3];
	my $nameTemplateFile_s 	 = $_[4];
	my $nameGenFile_s 	     = $_[5];
	my $headerInclude_s = "";

	# Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
	my $contentsGenFile_s = '';
	open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
	{
		local $/;
		$contentsGenFile_s = <TEMPLATE>;
	}
	close(TEMPLATE);

	if ($nameGenFile_s eq 'rba_EepAdaptDGS.h') {
		$headerInclude_s =  "#ifndef _RBA_EEPADAPTDGS_H\n"
						   ."#define _RBA_EEPADAPTDGS_H\n";
	}
	else {
		$headerInclude_s =  "#ifndef _EEP_H\n"
						   ."#define _EEP_H\n";
	}


    $contentsGenFile_s =~ s/<\/HEADER_INCLUDE_REPLACEMENT\/>/$headerInclude_s/i;

	# Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);

}

#----------------------------------------------------------------------------------------------------------------------
# GenerateEmptyEepH: Generates the empty interface header file Eep.h
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) FeeBlockDescriptor information [IN]
# $_[4]: Name of template file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateEmptyEepH
{
    # Store supplied information
    my $nameAction_s         = $_[0];
    my $dirSource_s          = $_[1];
    my $dirDestination_s     = $_[2];
    my $msrEepBlockConfig_ph = $_[3];
    my $nameTemplateFile_s   = $_[4];
    my $nameGenFile_s        = $_[5];
    my $headerInclude_s = "";
    my $DirtyWorkaroundForBASDHeaderReplacementAtCheckin_s = " * \$Domain____:\$\n * \$Namespace_:\$\n * \$Class_____:\$\n * \$Name______:\$\n * \$Variant___:\$\n * \$Revision__:\$";
    my $DirtyWorkaroundForBASDHeaderReplacementEndOfHeader_s = "\$";

    my $templateHeader_s = <<TEMPLATE_HEADER;
/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
$DirtyWorkaroundForBASDHeaderReplacementAtCheckin_s
 **********************************************************************************************************************
</BASDKey>*/

#ifndef EEP_H
#define EEP_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
#include "Std_Types.h"
#include "rba_EepAdaptDGS.h"

#endif

/*<BASDKey>
 **********************************************************************************************************************
 * \$History___:$DirtyWorkaroundForBASDHeaderReplacementEndOfHeader_s
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: \$Name______:$DirtyWorkaroundForBASDHeaderReplacementEndOfHeader_s
 **********************************************************************************************************************
</BASDKey>*/

TEMPLATE_HEADER

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $templateHeader_s);

}

#**********************************************************************************************************************
# Helper methods
#**********************************************************************************************************************
#----------------------------------------------------------------------------------------------------------------------
# GetBlockContent: Checks blockcontent
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetBlockContent{
	my $nameAction_s 		 = $_[0];
	my $ecuc_ph      		 = $_[1];
	my $msrEepBlockConfig_ph = $_[2];

	my @BlkContents = @{$ecuc_ph->{'EEP_BLOCK_CONTENTS'}};
	my %DataType_hs = rba_EepAdaptDGS_TransTemplate->GetEepDataTypes();
	my $cnt = 0;
    my %CrcValOverview = ();
    my $stBlockContent_s;

	foreach my $blk (@BlkContents)
	{
		my $BlkName = $blk->{'EEP_BLOCK_NAME'}{content};
		my $FileRef = $blk->{'FileRef'};
		my $Module  = $blk->{'Module'};
		my %Element_hs = ();
		my $cnt = 0;
		my $gapctr = 0;
		my $GapByteNum = 0;
		my $elementoffset = 0;
		my $BlockSize = 0;
		my $FirstInitUsed = 0;
		my $ReplaceValuesUsed = 0;
		my $BlkIndex = 0;
		foreach my $blk (sort numerisch keys %{$msrEepBlockConfig_ph}){
			if ($$msrEepBlockConfig_ph{$blk}->{'EEP_BLOCK_NAME'} eq "$BlkName"){
				$BlkIndex = $blk;
			}
		}

        foreach my $element (@{$blk->{'EEP_BLOCK_ELEMENT'}}){
            my $datatype = uc $element->{'EEP_DATA_TYPE'}{content};
            my $column = $element->{'EEP_ARRAY_COLUMN'}{content};
            my $row = $element->{'EEP_ARRAY_ROW'}{content};
            my $elementsize = $DataType_hs{$datatype}[2] * $column * $row;
            $gapctr += $elementsize;

            # Check if gap bytes must be insered to ensure natural alignment of each single block element
            my $gapsize = $DataType_hs{$datatype}[2] - ($gapctr % ($DataType_hs{$datatype}[2]));
            if ($gapsize != $DataType_hs{$datatype}[2])
            {
                $Element_hs{$cnt} = {(
                    'EEP_ARRAY_COLUMN'	=> "$gapsize",
                    'EEP_ARRAY_ROW'		=> '1',
                    'EEP_DATA_TYPE'		=> 'UINT8',
                    'EEP_ELEMENT_DESC'	=> 'GapByte to guarantee natural alignment of next element, inserted by Eep configuration script',
                    'EEP_ELEMENT_NAME'	=> "Eep_GapByte${GapByteNum}",
                    'EEP_FIRSTINIT_LIST'=> "",
                    'EEP_REPLACE_LIST'	=> "",
                    'ELEMENT_SIZE'		=> "$gapsize",
                    'ELEMENT_OFFSET'	=> "$elementoffset",
                    'ELEMENT_MACRO_GEN' => "NO"
                    )};
                $GapByteNum++;
                $cnt++;
                $elementoffset += $gapsize;
                $BlockSize += $gapsize;
                $gapctr += $gapsize;
            }
            my $FirstInitList = '';
            if (defined($element->{EEP_FIRSTINIT_LIST}->{content}) &&
                       ($element->{EEP_FIRSTINIT_LIST}->{content} ne ""))
            {
                $FirstInitList = rba_EepAdaptDGS_Check_Proc->Check_ValueList($element->{'EEP_FIRSTINIT_LIST'}{content},
                                                             $column, $row, $BlkName, $element->{'EEP_ELEMENT_NAME'}{content}, "first init");
                $FirstInitUsed = 1;
            }


            my $ReplacementList = '';
            if (defined($element->{EEP_REPLACE_LIST}->{content}) &&
                ($element->{EEP_REPLACE_LIST}->{content} ne "") )
            {
                $ReplacementList = rba_EepAdaptDGS_Check_Proc->Check_ValueList($element->{'EEP_REPLACE_LIST'}{content},
                                                             $column, $row, $BlkName, $element->{'EEP_ELEMENT_NAME'}{content}, "replace");
                $ReplaceValuesUsed = 1;
            }

            if ($$msrEepBlockConfig_ph{$BlkIndex}->{'EEP_FIRSTINIT_VALUES'} eq 'REPLACEVALUES'){
                # replacement value should be taken as firstinitvalues
                $FirstInitUsed = $ReplaceValuesUsed;
                $FirstInitList = $ReplacementList;
            }

            $Element_hs{$cnt} = {(
                'EEP_ARRAY_COLUMN'	=> $column,
                'EEP_ARRAY_ROW'		=> $row,
                'EEP_DATA_TYPE'		=> $datatype,
                'EEP_ELEMENT_DESC'	=> $element->{'EEP_ELEMENT_DESC'}{content},
                'EEP_ELEMENT_NAME'	=> $element->{'EEP_ELEMENT_NAME'}{content},
                'EEP_FIRSTINIT_LIST'=> $FirstInitList,
                'EEP_REPLACE_LIST'	=> $ReplacementList,
                'ELEMENT_SIZE'		=> "$elementsize",
                'ELEMENT_OFFSET'	=> "$elementoffset",
                'ELEMENT_MACRO_GEN' => "YES"
                )};
            $elementoffset += $elementsize;
            $BlockSize += $elementsize;
            $cnt++;
        }

        AddElement2Block($BlkName, $msrEepBlockConfig_ph,'EEP_USER_BLOCK_SIZE',$BlockSize);

		my $tmp = 0;
		while (($elementoffset % 4)){
			$tmp++;
			$elementoffset++;
		};
		if ($tmp){
			$elementoffset -= 2;
			$Element_hs{$cnt} = {(
				'EEP_ARRAY_COLUMN'	=> "$tmp",
				'EEP_ARRAY_ROW'		=> '1',
				'EEP_DATA_TYPE'		=> 'UINT8',
				'EEP_ELEMENT_DESC'	=> 'GapByte to guarantee struct length as multiple of 4 bytes',
				'EEP_ELEMENT_NAME'	=> "Eep_FillByte",
				'EEP_FIRSTINIT_LIST'=> "",
				'EEP_REPLACE_LIST'	=> "",
				'ELEMENT_SIZE'		=> "$tmp",
				'ELEMENT_OFFSET'	=> "$elementoffset",
                'ELEMENT_MACRO_GEN' => "NO"
				)};
		}
		$BlockSize += $tmp;

        # Limit size of block to 240 byte
        if ($BlockSize > 240) {
            conf_process::Exit("ERROR ($nameAction_s): Block size of $BlockSize bytes for block $blk->{'EEP_BLOCK_NAME'}->{content} is not valid, block size is limited to 240 byte!");
        }

		AddElement2Block($BlkName, $msrEepBlockConfig_ph,'EEP_REPLACEVALUES_USED',$ReplaceValuesUsed);
		AddElement2Block($BlkName, $msrEepBlockConfig_ph,'EEP_FIRSTINIT_USED',$FirstInitUsed);
		AddElement2Block($BlkName, $msrEepBlockConfig_ph,'EEP_BLOCK_SIZE',$BlockSize);
		AddElementHash2Block($BlkName, $msrEepBlockConfig_ph, \%Element_hs);

        # -----------------------------------------------------
        # Generate UUID for block
        # -----------------------------------------------------
        my $blockUUID = rba_EepAdaptDGS_Check_Proc->CalcUUIDBlkNr($blk->{'EEP_BLOCK_NAME'}->{content}, $BlockSize, \%CrcValOverview);
		AddElement2Block($BlkName, $msrEepBlockConfig_ph,'EEP_BLOCK_UUID',$blockUUID);

        my $string = $BlockSize;

	    my $sortMigHash = 'NO';
        if (defined($ecuc_ph->{EEP_SORT_MIGHASH}->{content}) &&
            ((uc $ecuc_ph->{EEP_SORT_MIGHASH}->{content}) eq 'YES')) {
            $sortMigHash = 'YES';
        }

        #re-calculation of block hash

            if($sortMigHash eq 'YES'){
               foreach my $cnt (sort numerisch keys %Element_hs){
                $string .= "$Element_hs{$cnt}{'EEP_ELEMENT_NAME'}".
                           "$Element_hs{$cnt}{'EEP_DATA_TYPE'}".
                           "$Element_hs{$cnt}{'ELEMENT_SIZE'}";
                }
             }
              #no re-calculation of block hash by "no" configuration or default value
             else{
                foreach my $cnt (keys %Element_hs){
                $string .= "$Element_hs{$cnt}{'EEP_ELEMENT_NAME'}".
                           "$Element_hs{$cnt}{'EEP_DATA_TYPE'}".
                           "$Element_hs{$cnt}{'ELEMENT_SIZE'}";
                }
             }

	    my $crc = rba_EepAdaptDGS_Check_Proc->crc16($string);
        AddElement2Block($BlkName, $msrEepBlockConfig_ph,'EEP_CONTENT_HASH',$crc);
	}

    {
        my $BlkIndex = 0;
        foreach my $blk (sort numerisch keys %{$msrEepBlockConfig_ph}){
            if ($$msrEepBlockConfig_ph{$blk}->{'EEP_BLOCK_NAME'} eq "Envram"){
                $BlkIndex = $blk;
            }
        }
        if ($$msrEepBlockConfig_ph{$BlkIndex}->{'EEP_BLOCK_NAME'} eq "Envram"){
            # this is a special handling for the Envram block, because there exists no "normal" configuration
            my $BlockSize = $ecuc_ph->{EEP_ENVRAM}->{EEP_ENVRAM_MAXSIZE}->{content};
            my %Element_hs = ();
            $Element_hs{0} = {(
                'EEP_ARRAY_COLUMN'	=> $BlockSize,
                'EEP_ARRAY_ROW'		=> '1',
                'EEP_DATA_TYPE'		=> 'UINT8',
                'EEP_ELEMENT_DESC'	=> 'This is an array as long as the configured ENVRAM',
                'EEP_ELEMENT_NAME'	=> 'Envram_Array_u8',
                'EEP_FIRSTINIT_LIST'=> '',
                'EEP_REPLACE_LIST'	=> '',
                'ELEMENT_SIZE'		=> $BlockSize,
                'ELEMENT_OFFSET'	=> '0',
                'ELEMENT_MACRO_GEN' => "NO"
                )};

            AddElement2Block("Envram", $msrEepBlockConfig_ph,'EEP_REPLACEVALUES_USED', '0');
            AddElement2Block("Envram", $msrEepBlockConfig_ph,'EEP_FIRSTINIT_USED','0');
            AddElement2Block("Envram", $msrEepBlockConfig_ph,'EEP_BLOCK_SIZE',$BlockSize);
            my $crc = 53263;
            AddElement2Block("Envram", $msrEepBlockConfig_ph,'EEP_CONTENT_HASH',$crc);
            # -----------------------------------------------------
            # Generate UUID for block for ENVRAM
            # -----------------------------------------------------
            my $blockUUID = rba_EepAdaptDGS_Check_Proc->CalcUUIDBlkNr("Envram", $BlockSize, \%CrcValOverview);
            AddElement2Block("Envram", $msrEepBlockConfig_ph,'EEP_BLOCK_UUID',$blockUUID);
            AddElementHash2Block("Envram", $msrEepBlockConfig_ph, \%Element_hs);
        }
    }
	foreach my $blk (@BlkContents){

    }
}

sub AddElementHash2Block{
	my ($BlkName, $msrEepBlockConfig_ph, $Element_ph) = @_;
	foreach my $blk (sort numerisch keys %{$msrEepBlockConfig_ph}){
		if ($$msrEepBlockConfig_ph{$blk}->{'EEP_BLOCK_NAME'} eq "$BlkName"){
			%{$$msrEepBlockConfig_ph{$blk}->{EEP_BLOCK_ELEMENTS}} = %{$Element_ph};
		}
	}
}

sub AddElement2Block{
	my ($BlkName, $msrEepBlockConfig_ph, $Element_name, $Element_value) = @_;
	foreach my $blk (sort numerisch keys %{$msrEepBlockConfig_ph}){
		if ($$msrEepBlockConfig_ph{$blk}->{'EEP_BLOCK_NAME'} eq "$BlkName"){
			$$msrEepBlockConfig_ph{$blk}->{$Element_name} = $Element_value;
		}
	}
}

#----------------------------------------------------------------------------------------------------------------------
# GetBlockProperties: Checks the validity of the general configuration data and stores it in a more efficient
#						   structure
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetBlockProperties{
	# Store supplied information and declare result hash
	my $nameAction_s = $_[0];
	my $ecuc_ph      = $_[1];
	my %result_h;

    my @BlkProperties = @{$ecuc_ph->{'EEP_BLOCK_PROPERTIES'}};
	my $cnt = 0;

	foreach my $blk (@BlkProperties)
	{
		# initialize current configuration with default values
		%{$result_h{$cnt}} = rba_EepAdaptDGS_TransTemplate->GetFeeBlkDefaultValHash();

		if (exists ($blk->{'EEP_BLOCK_NAME'}->{content})){
			$result_h{$cnt}{'EEP_BLOCK_NAME'} = $blk->{'EEP_BLOCK_NAME'}->{content};
		}
		if (exists ($blk->{'EEP_BLOCK_DESC'}->{content})){
			$result_h{$cnt}{'EEP_BLOCK_DESC'} = $blk->{'EEP_BLOCK_DESC'}->{content};
		}
		# Mx17_Native_Conf: EEP_AUTOSAVE_RASTER_MIN (5<=x<=100)
		# -----------------------------------------------------
		{
			my $config_tag_name = 'EEP_AUTOSAVE_RASTER_MIN';
			my $min = 5;
			my $max = 100;
			my $multiplicity = 0;
			rba_EepAdaptDGS_Check_Proc->Get_CheckInteger($blk, $nameAction_s, $config_tag_name, \%{$result_h{$cnt}}, $min, $max, $multiplicity);
		}
		if (exists ($blk->{'EEP_MEM_NAME'}->{content})){
			$result_h{$cnt}{'EEP_MEM_NAME'} = $blk->{'EEP_MEM_NAME'}->{content};
		}
		if (exists ($blk->{'EEP_SECURITY_LEVEL'}->{content})){
			$result_h{$cnt}{'EEP_SECURITY_LEVEL'} = $blk->{'EEP_SECURITY_LEVEL'}->{content};
		}
		# Mx17_Native_Conf: EEP_SECURITY_LEVEL (1<=x<=3)
		# ----------------------------------------------
		{
			my $config_tag_name = 'EEP_SECURITY_LEVEL';
			my $min = 1;
			my $max = 3;
			my $multiplicity = 0;
			rba_EepAdaptDGS_Check_Proc->Get_CheckInteger($blk, $nameAction_s, $config_tag_name, \%{$result_h{$cnt}}, $min, $max, $multiplicity);
		}

		# Mx17_Native_Conf: EEP_READ_PERMISSION (YES|NO)
		# ----------------------------------------------
		{
			my $config_tag_name = 'EEP_READ_PERMISSION';
			my $multiplicity = 0;
			rba_EepAdaptDGS_Check_Proc->Get_CheckYesNo($blk, $nameAction_s, $config_tag_name, \%{$result_h{$cnt}}, $multiplicity);
		}
		# Mx17_Native_Conf: EEP_WRITE_PERMISSION (YES|NO)
		# -----------------------------------------------
		{
			my $config_tag_name = 'EEP_WRITE_PERMISSION';
			my $multiplicity = 0;
			rba_EepAdaptDGS_Check_Proc->Get_CheckYesNo($blk, $nameAction_s, $config_tag_name, \%{$result_h{$cnt}}, $multiplicity);
		}
		# Mx17_Native_Conf: EEP_ERROR_HEALING (YES|NO)
		# --------------------------------------------
		{
			my $config_tag_name = 'EEP_ERROR_HEALING';
			my $multiplicity = 0;
			rba_EepAdaptDGS_Check_Proc->Get_CheckYesNo($blk, $nameAction_s, $config_tag_name, \%{$result_h{$cnt}}, $multiplicity);
		}
		# Mx17_Native_Conf: EEP_BLOCK_IN_RAM (YES|NO)
		# -------------------------------------------
		{
			my $config_tag_name = 'EEP_BLOCK_IN_RAM';
			my $multiplicity = 0;
			rba_EepAdaptDGS_Check_Proc->Get_CheckYesNo($blk->{'EEP_RAM'}, $nameAction_s, $config_tag_name, \%{$result_h{$cnt}}, $multiplicity);
		}
		# Mx17_Native_Conf: EEP_CHECKSUM (YES|NO)
		# ---------------------------------------
		{
			my $config_tag_name = 'EEP_CHECKSUM';
			my $multiplicity = 0;
			rba_EepAdaptDGS_Check_Proc->Get_CheckYesNo($blk->{'EEP_RAM'}, $nameAction_s, $config_tag_name, \%{$result_h{$cnt}}, $multiplicity);
		}
		# Mx17_Native_Conf: EEP_WRITEBACK_MOMENT (NONE,BEGPD,ENDPD,BEGENDPD)
		# ------------------------------------------------------------------
		{
			my $config_tag_name = 'EEP_WRITEBACK_MOMENT';
			my @values = ('NEVER', 'BEGPD' ,'ENDPD','BEGENDPD');
			my $multiplicity = 0;
			rba_EepAdaptDGS_Check_Proc->Get_CheckEnumeratorList($blk->{'EEP_RAM'}, $nameAction_s, $config_tag_name, \%{$result_h{$cnt}}, \@values, $multiplicity);
		}
		# Mx17_Native_Conf: EEP_PREDRIVE_SAVING (YES|NO)
		# ----------------------------------------------
		{
			my $config_tag_name = 'EEP_PREDRIVE_SAVING';
			my $multiplicity = 0;
			rba_EepAdaptDGS_Check_Proc->Get_CheckYesNo($blk->{'EEP_RAM'}, $nameAction_s, $config_tag_name, \%{$result_h{$cnt}}, $multiplicity);
		}
		# Mx17_Native_Conf: EEP_FIRSTINIT_VALUES (NONE,FIRSTINITVALUES,REPLACEVALUES,DEFAULTVALUES)
		# -----------------------------------------------------------------------------------------
		{
			my $config_tag_name = 'EEP_FIRSTINIT_VALUES';
			my @values = ('NONE', 'FIRSTINITVALUES' ,'REPLACEVALUES','DEFAULTVALUES');
			my $multiplicity = 0;
			rba_EepAdaptDGS_Check_Proc->Get_CheckEnumeratorList($blk->{'EEP_INITS'}, $nameAction_s, $config_tag_name, \%{$result_h{$cnt}}, \@values, $multiplicity);
		}
		if (exists ($blk->{'EEP_INITS'}->{'EEP_CALLBACK_FUNC'}->{content})){
			$result_h{$cnt}{'EEP_CALLBACK_FUNC'} = $blk->{'EEP_INITS'}->{'EEP_CALLBACK_FUNC'}->{content};
		}else{
			$result_h{$cnt}{'EEP_CALLBACK_FUNC'} = '';
		}
		# Mx17_Native_Conf: EEP_HISTORY (YES|NO)
		# --------------------------------------
		{
			my $config_tag_name = 'EEP_HISTORY';
			my $multiplicity = 0;
			rba_EepAdaptDGS_Check_Proc->Get_CheckYesNo($blk->{'EEP_INITS'}, $nameAction_s, $config_tag_name, \%{$result_h{$cnt}}, $multiplicity);
		}
		# Mx17_Native_Conf: EEP_MIGRATION (YES|NO)
		# ----------------------------------------
		{
			my $config_tag_name = 'EEP_MIGRATION';
			my $multiplicity = 0;
			rba_EepAdaptDGS_Check_Proc->Get_CheckYesNo($blk->{'EEP_INITS'}, $nameAction_s, $config_tag_name, \%{$result_h{$cnt}}, $multiplicity);
		}
		# Mx17_Native_Conf: EEP_MIGRATION_VALUES (NONE,FIRSTINITVALUES,REPLACEVALUES,DEFAULTVALUES)
		# -----------------------------------------------------------------------------------------
		{
			my $config_tag_name = 'EEP_MIGRATION_VALUES';
			my @values = ('NONE', 'FIRSTINITVALUES' ,'REPLACEVALUES','DEFAULTVALUES');
			my $multiplicity = 0;
			rba_EepAdaptDGS_Check_Proc->Get_CheckEnumeratorList($blk->{'EEP_INITS'}, $nameAction_s, $config_tag_name, \%{$result_h{$cnt}}, \@values, $multiplicity);
		}


		if (exists ($blk->{'EEP_INITS'}->{'EEP_MIGRATION_HASH'}->{content})){
			$result_h{$cnt}{'EEP_MIGRATION_HASH'} = $blk->{'EEP_INITS'}->{'EEP_MIGRATION_HASH'}->{content};
		}
		if (exists ($blk->{'FileRef'})){
			$result_h{$cnt}{'FileRef'} = $blk->{'FileRef'};
		}
		if (exists ($blk->{'Module'})){
			$result_h{$cnt}{'Module'} = $blk->{'Module'};
		}
		$cnt++;
	}

    # Add blockproperties for Envram
    $result_h{$cnt}{'EEP_BLOCK_NAME'} = "Envram";
    $result_h{$cnt}{'EEP_BLOCK_DESC'} = "Emulated None Volatile RAM";
    $result_h{$cnt}{'EEP_MEM_NAME'} = "Emulation";
    $result_h{$cnt}{'EEP_FIRSTINIT_VALUES'} = "NONE";
    $result_h{$cnt}{'EEP_SECURITY_LEVEL'} = "1";
    $result_h{$cnt}{'EEP_READ_PERMISSION'} = "YES";
    $result_h{$cnt}{'EEP_WRITE_PERMISSION'} = "YES";
    $result_h{$cnt}{'EEP_ERROR_HEALING'} = "NO";
    $result_h{$cnt}{'EEP_BLOCK_IN_RAM'} = "NO";
    $result_h{$cnt}{'EEP_CHECKSUM'} = "NO";
    $result_h{$cnt}{'EEP_WRITEBACK_MOMENT'} = "NEVER";
    $result_h{$cnt}{'EEP_PREDRIVE_SAVING'} = "NO";
    $result_h{$cnt}{'EEP_CALLBACK_FUNC'} = 'rba_EepAdaptDGS_EnvRamCB';
    $result_h{$cnt}{'EEP_HISTORY'} = "YES";
    $result_h{$cnt}{'EEP_MIGRATION'} = "YES";
    $result_h{$cnt}{'EEP_MIGRATION_VALUES'} = "NONE";
    $result_h{$cnt}{'FileRef'} = "eep_process.pm";
    $result_h{$cnt}{'Module'} = "Mx17 Adapter for MDG1";

	return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetGlobalConfig: Check global configuration elements
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetGlobalConfig{
	# Store supplied information and declare result hash
	my $nameAction_s = $_[0];
	my $ecuc_ph      = $_[1];
	my %result_h;

	# Evaluate diagnosis callback
	my $diagClbck = 'NULL_PTR';
	if (defined($ecuc_ph->{EEP_DIAG_CALLBACK_FUNC}->{content})) {
		$diagClbck = $ecuc_ph->{EEP_DIAG_CALLBACK_FUNC}->{content};
		$diagClbck =~ s/^\s+|\s+$//g; # Trim diag callback
		if (length($diagClbck)==0) {
			$diagClbck = 'NULL_PTR'; # Replace value for empty tag
		}
	}
	$result_h{EEP_DIAG_CALLBACK_FUNC} = $diagClbck;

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


