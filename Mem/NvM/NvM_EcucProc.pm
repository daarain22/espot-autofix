#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:BASD$
# $Namespace_:\Comp\NvM$
# $Class_____:PM$
# $Name______:NvM_EcucProc$
# $Variant___:AR40.6.0.0$
# $Revision__:1$
#**********************************************************************************************************************
#</BASDKey>

package NvM_EcucProc;
use strict;
use conf_process;

#**********************************************************************************************************************
# Actions
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# Forward: Generate dependent configuration values of other modules
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------

sub Forward
{
    # Store supplied information
    my $dirScripts_s = $_[2];

    # Include preprocessing routines for this action
    require($dirScripts_s . 'NvM_Preprocess_Ext.pm');

	# Create initial log entry
	my $nameAction_s = 'NvM_Forward';
    conf_process::Log("Starting action \"$nameAction_s\".");

	# Get the ECUC values for this module
	my $ecuc_ph = conf_process::Pop('NvM');

	# Transform raw ECUC data into validated and easy to process data
    my %ecucCommon_h = NvM_Preprocess_Ext::GetCommon($nameAction_s, $ecuc_ph);
	my %ecucBlockDescriptors_h = NvM_Preprocess_Ext::GetBlockDescriptors($nameAction_s, $ecuc_ph, \%ecucCommon_h);

	# Forward data
	ForwardToMemIf($nameAction_s, \%ecucCommon_h, \%ecucBlockDescriptors_h);
	ForwardToMemDrivers($nameAction_s, \%ecucCommon_h, \%ecucBlockDescriptors_h);

	# Create final log entry
	conf_process::Log("Action \"$nameAction_s\" finished.");
    conf_process::Log("");
}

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
	my $dirSources_s   = $_[1][0];
	my $dirHeaders_s   = $_[1][1];
	my $dirReports_s   = $_[1][6];
	my $dirArxmlDesc_s = $_[1][16];
	my $dirScripts_s   = $_[2];

    # Include preprocessing and ARXML helper routines for this action
    require($dirScripts_s . 'NvM_Preprocess_Ext.pm');
    require($dirScripts_s . 'NvM_Arxml_Ext.pm');

	# Create initial log entry
	my $nameAction_s = 'NvM_Generate';
    conf_process::Log("Starting action \"$nameAction_s\".");

	# Get the ECUC values for this module
	my $ecuc_ph = conf_process::Pop('NvM');

	# Transform raw ECUC data into validated and easy to process data
	my %ecucCommon_h = NvM_Preprocess_Ext::GetCommon($nameAction_s, $ecuc_ph);
	my %ecucBlockDescriptors_h = NvM_Preprocess_Ext::GetBlockDescriptors($nameAction_s, $ecuc_ph, \%ecucCommon_h);

	# Invoke the actual generator methods
	GenerateCfgBSWMD($nameAction_s, $dirArxmlDesc_s, \%ecucCommon_h);
	GenerateCfgC($nameAction_s, $dirScripts_s, $dirSources_s, \%ecucCommon_h, \%ecucBlockDescriptors_h);
	GenerateCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucCommon_h, \%ecucBlockDescriptors_h);
	GenerateCfgSWCD($nameAction_s, $dirArxmlDesc_s, \%ecucCommon_h, \%ecucBlockDescriptors_h);
	GenerateReport($nameAction_s, $dirScripts_s, $dirReports_s, \%ecucCommon_h, \%ecucBlockDescriptors_h);

	# Create final log entry
	conf_process::Log("Action \"$nameAction_s\" finished.");
    conf_process::Log("");
}

#**********************************************************************************************************************
# Forwarder methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# ForwardToMemIf: Pushes configuration data to the MemIf module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to (already prepared) NvMCommon configuration [IN]
# $_[2]: Reference to (already prepared) NvMBlockDescriptor information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub ForwardToMemIf
{
	# Store supplied information
	my $nameAction_s = $_[0];
	my $ecucCommon_ph = $_[1];
 	my $ecucBlockDescriptors_ph = $_[2];

	# Determine the number of MemIf devices and whether Fee is used and how many Ea devices are used
	my $idxDeviceMax_s = -1;
	my $isFeeUsed_s = 'false';
	foreach my $nameBlock_s (sort(keys(%{$ecucBlockDescriptors_ph->{'ByName'}})))
	{
		# Check that the current block is a "real" block
		my $idBlock_s = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMNvramBlockIdentifier'};
		if (($idBlock_s >= 2) || ($ecucCommon_ph->{'Prv_isConfigIdNeeded'} && ($idBlock_s == 1)))
		{
			# The current block will really be used across MemIf
			# -> get device index of the current block and check whether it is greater
			#    than all previously encountered device indices
			my $idxDevice_s = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMNvramDeviceId'};
			$idxDeviceMax_s = $idxDevice_s if ($idxDevice_s > $idxDeviceMax_s);

			# Check whether the device index of the current block addresses Fee
			$isFeeUsed_s = 'true' if ($idxDevice_s == 0);
		}
	}
	my $numMemIfDevices_s = $idxDeviceMax_s + 1;
	my $numEaDevices_s = $idxDeviceMax_s;

	# Push the result to MemIf
	conf_process::Push
	(
		'NvM',
		['MemIf'],
		{
			'MemIf__KEY'  => {'content' => 'MemIf'},
			'MemIfGeneral' =>
			{
				'MemIfGeneral__KEY'			=> {'content' => 'MemIfGeneral'},
				'MemIfNumberOfDevices'		=> {'content' => $numMemIfDevices_s},
				'MemIfRbFeeUsed'			=> {'content' => $isFeeUsed_s},
				'MemIfRbNumberOfEADevices'	=> {'content' => $numEaDevices_s}
			},
		},
		'/AUTOSAR_MemIf/EcucModuleDefs'
	);
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToMemDrivers: Pushes configuration data to the Fee and Ea modules
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to (already prepared) NvMCommon configuration [IN]
# $_[2]: Reference to (already prepared) NvMBlockDescriptor information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub ForwardToMemDrivers
{
	# Store supplied information
	my $nameAction_s = $_[0];
	my $ecucCommon_ph = $_[1];
 	my $ecucBlockDescriptors_ph = $_[2];

	# Determine whether Fee and/or Ea modules are used
	my $isFeeUsed_s = 0;
	my $isEaUsed_s  = 0;
	foreach my $nameBlock_s (sort(keys(%{$ecucBlockDescriptors_ph->{'ByName'}})))
	{
		# Check that the current block is a "real" block
		my $idBlock_s = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMNvramBlockIdentifier'};
		if (($idBlock_s >= 2) || ($ecucCommon_ph->{'Prv_isConfigIdNeeded'} && ($idBlock_s == 1)))
		{
			# The current block will really be used across MemIf
			# -> get device index of the current block and determine which device it addresses
			my $idxDevice_s = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMNvramDeviceId'};
			$isFeeUsed_s = 1 if ($idxDevice_s == 0);
			$isEaUsed_s  = 1 if ($idxDevice_s >  0);
		}
	}

	# Push to Fee and/or Ea module (depending on its use) that polling mode shall be enabled
	if ($isFeeUsed_s)
	{
		conf_process::Push
		(
			'NvM',
			['Fee'],
			{
				'Fee__KEY'		=> {'content' => 'Fee'},
				'FeeGeneral'	=>
				{
					'FeeGeneral__KEY'  => {'content' => 'FeeGeneral'},
					'FeePollingMode'   => {'content' => 'true'}
				}
			},
			'/AUTOSAR_Fee/EcucModuleDefs'
		);
	}
	if ($isEaUsed_s)
	{
		conf_process::Push
		(
			'NvM',
			['Ea'],
			{
				'Ea__KEY'		=> {'content' => 'Ea'},
				'EaGeneral'	    =>
				{
					'EaGeneral__KEY'   => {'content' => 'EaGeneral'},
					'EaPollingMode'    => {'content' => 'true'}
				}
			},
			'/AUTOSAR_Ea/EcucModuleDefs'
		);
	}

	# Push the Fee/Ea block(s) for each NvM block
	foreach my $nameBlock_s (sort(keys(%{$ecucBlockDescriptors_ph->{'ByName'}})))
	{
		# Check that the current block is a "real" block
		my $idBlock_s = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMNvramBlockIdentifier'};
		if (($idBlock_s >= 2) || (($idBlock_s == 1) && $ecucCommon_ph->{'Prv_isConfigIdNeeded'}))
		{
			# Determine block properties
			my $ecucBlockLength_s = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMNvBlockLength'};
            my $ecucDeviceId_s = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMNvramDeviceId'};
			my $ecucImmediateData_s = 'false';
			if ($ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMBlockJobPriority'} == 0)
			{
				$ecucImmediateData_s = 'true';
			}
			my $ecucPersistentId = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMRbBlockPersistentId'};
			my $ecucSecLevel_s = 1;
			if ($ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMBlockManagementType'} eq 'NVM_BLOCK_REDUNDANT')
			{
				$ecucSecLevel_s = 2;
			}
			my $ecucResistantToLayoutRemoval_s = 'false';
			if ($ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMRbResistantToLayoutRemoval'})
            {
                $ecucResistantToLayoutRemoval_s = 'true';
            }

			# Push the block to the device determined by the device index
			my $idxDevice_s = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMNvramDeviceId'};
			if ($idxDevice_s == 0)
			{
				# Block is stored on flash
				ForwardBlockConfigurationToFee($nameAction_s, $nameBlock_s, $ecucBlockLength_s, $ecucDeviceId_s, $ecucImmediateData_s, $ecucPersistentId, $ecucSecLevel_s,$ecucResistantToLayoutRemoval_s);

				# Push the NV blocks of NvM-dataset-blocks. These NV blocks are pushed as full Fee blocks.
				if (($ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'NvMBlockManagementType'} eq 'NVM_BLOCK_DATASET') &&
					($ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'NvMNvBlockNum'} > 1))
                {
                    my %datasetPersistentIds_h = %{$ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'datasetPersistentIds_h'}};
                    foreach my $NvPersistentId_s (sort {$a <=> $b} (keys(%datasetPersistentIds_h)))
                    {
                        my $nameNvBlock_s = $ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'datasetPersistentIds_h'}{$NvPersistentId_s};
                        ForwardBlockConfigurationToFee($nameAction_s, $nameNvBlock_s, $ecucBlockLength_s, $ecucDeviceId_s, $ecucImmediateData_s, $NvPersistentId_s, $ecucSecLevel_s,$ecucResistantToLayoutRemoval_s);
                    }
                }
			}
			else
			{
				# Block is stored on "real" EEPROM
				ForwardBlockConfigurationToEa($nameAction_s, $nameBlock_s, $ecucBlockLength_s, $ecucDeviceId_s, $ecucImmediateData_s, $ecucPersistentId, $ecucSecLevel_s,$ecucResistantToLayoutRemoval_s);

				# Push the NV blocks of NvM-dataset-blocks. These NV blocks are pushed as full Ea blocks.
				if (($ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'NvMBlockManagementType'} eq 'NVM_BLOCK_DATASET') &&
					($ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'NvMNvBlockNum'} > 1))
                {
                    my $datasetPersistentIds_ph = $ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'datasetPersistentIds_h'};
                    foreach my $NvPersistentId_s (sort {$a <=> $b} (keys(%{$datasetPersistentIds_ph})))
                    {
                        my $nameNvBlock_s = $ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'datasetPersistentIds_h'}{$NvPersistentId_s};
                        ForwardBlockConfigurationToEa($nameAction_s, $nameNvBlock_s, $ecucBlockLength_s, $ecucDeviceId_s, $ecucImmediateData_s, $NvPersistentId_s, $ecucSecLevel_s,$ecucResistantToLayoutRemoval_s);
                    }
                }
			}
		}
	}
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardBlockConfigurationToFee: Forwards NV block configuration to the Fee module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: NV block name [IN]
# $_[2]: Block length [IN]
# $_[3]: Device ID [IN]
# $_[4]: Immediate block [IN]
# $_[5]: NV persistent ID [IN]
# $_[6]: Security level [IN]
# $_[7]: resistance to layout removal [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardBlockConfigurationToFee
{
    # Store supplied information
    my $nameAction_s                    = $_[0];
    my $nameBlock_s                     = $_[1];
    my $ecucBlockLength_s               = $_[2];
    my $ecucDeviceId_s                  = $_[3];
    my $ecucImmediateData_s             = $_[4];
    my $ecucPersistentId                = $_[5];
    my $ecucSecLevel_s                  = $_[6];
    my $ecucResistantToLayoutRemoval_s  = $_[7];

    # Push configured values to Fee
    conf_process::Push
    (
        'NvM',
        ['Fee'],
        {
            'Fee__KEY'              => {'content' => 'Fee'},
            'FeeBlockConfiguration' =>
            {
                'FeeBlockConfiguration__KEY'    => {'content' => $nameBlock_s},
            #   'FeeBlockNumber'                => Automatically calculated by Fee itself
                'FeeBlockSize'                  => {'content' => $ecucBlockLength_s},
                'FeeRbDeviceIndex'              => {'content' => $ecucDeviceId_s},
                'FeeImmediateData'              => {'content' => $ecucImmediateData_s},
                'FeeNumberOfWriteCycles'        => {'content' => 1},                        # Currently not used by Fee
                'FeeRbBlockPersistentId'        => {'content' => $ecucPersistentId},
                'FeeRbCallbackEnd'              => {'content' => 'NULL_PTR'},
                'FeeRbCallbackError'            => {'content' => 'NULL_PTR'},
                'FeeRbOrigin'                   => {'content' => 'NVM'},
                'FeeRbSecLevel'                 => {'content' => $ecucSecLevel_s},
                'FeeRbSurvival'                 => {'content' => $ecucResistantToLayoutRemoval_s}
            },
        },
       '/AUTOSAR_Fee/EcucModuleDefs'
    );
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardBlockConfigurationToEa: Forwards NV block configuration to the Ea module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: NV block name [IN]
# $_[2]: Block length [IN]
# $_[3]: Device ID [IN]
# $_[4]: Immediate block [IN]
# $_[5]: NV persistent ID [IN]
# $_[6]: Security level [IN]
# $_[7]: resistance to layout removal [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardBlockConfigurationToEa
{
    # Store supplied information
    my $nameAction_s                    = $_[0];
    my $nameBlock_s                     = $_[1];
    my $ecucBlockLength_s               = $_[2];
    my $ecucDeviceId_s                  = $_[3];
    my $ecucImmediateData_s             = $_[4];
    my $ecucPersistentId                = $_[5];
    my $ecucSecLevel_s                  = $_[6];
    my $ecucResistantToLayoutRemoval_s  = $_[7];

    # Push configured values to Ea
    conf_process::Push
    (
        'NvM',
        ['Ea'],
        {
            'Ea__KEY'               => {'content' => 'Ea'},
            'EaBlockConfiguration'  =>
            {
                'EaBlockConfiguration__KEY' => {'content' => $nameBlock_s},
            #   'EaBlockNumber'             => Automatically calculated by Ea itself
                'EaBlockSize'               => {'content' => $ecucBlockLength_s},
                'EaRbDeviceIndex'           => {'content' => $ecucDeviceId_s},
                'EaImmediateData'           => {'content' => $ecucImmediateData_s},
                'EaNumberOfWriteCycles'     => {'content' => 1},                    # Currently not used by Ea
                'EaRbBlockPersistentId'     => {'content' => $ecucPersistentId},
                'EaRbCallbackEnd'           => {'content' => 'NULL_PTR'},
                'EaRbCallbackError'         => {'content' => 'NULL_PTR'},
                'EaRbCallbackStart'         => {'content' => 'NULL_PTR'},
                'EaRbOrigin'                => {'content' => 'NVM'},
                'EaRbSecLevel'              => {'content' => $ecucSecLevel_s},
                'EaRbSurvival'              => {'content' => $ecucResistantToLayoutRemoval_s}
            },
        },
       '/AUTOSAR_Ea/EcucModuleDefs'
    );
}

#**********************************************************************************************************************
# Generator methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgBSWMD: Generation of BSWMD file for RTE
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) NvMCommon configuration [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgBSWMD
{
	# Store supplied information
	my $nameAction_s			= $_[0];
	my $dirDestination_s		= $_[1];
	my $ecucCommon_ph			= $_[2];

	# Get the operations lookup table
	my $dataOperations_pa = NvM_Preprocess_Ext::GetOperationsLookup();

	# Extract the configured ARXML version
	my $ecucVersion_s = $ecucCommon_ph->{'NvMRbGenArxmlVersion'};
	$ecucVersion_s =~ m/NVM_GEN_ARXML_VERSION_([0-9]+)/;
	my $arxmlVersion_s = $1;

    # Generate the header of the file
	my %arxmlContext_h;
    NvM_Arxml_Ext::ArxmlFileBegin(\%arxmlContext_h, $nameAction_s, $arxmlVersion_s);
   	NvM_Arxml_Ext::ArxmlPackagesBegin(\%arxmlContext_h);
   	NvM_Arxml_Ext::ArxmlPackageBegin(\%arxmlContext_h, 'AUTOSAR_NvM');
   	NvM_Arxml_Ext::ArxmlPackagesBegin(\%arxmlContext_h);

   	# Generate the BswModuleDescription element (mostly internal behavior only -> the rest is in manually maintained BSWMD)
	my $nameComponent_s = 'NvM';
	my $nameInternalBehavior_s = 'NVRAMManager';
	my @dataCalledEntities_a = ();
	my @dataSchedulableEntities_a = ();
	my @dataBackgroundEvents_a = ();
	my @dataTimingEvents_a = ();
   	foreach my $dataOperation_ph (@{$dataOperations_pa})
   	{
   	    # Collect called entities
   		if ($dataOperation_ph->{'EntityType'} eq 'Called')
   		{
			push @dataCalledEntities_a,
			{
				'ShortName' => $dataOperation_ph->{'EntityName'},
				'Entry'     => $dataOperation_ph->{'EntryName'}
			};
   		}

   	    # Collect schedulable entities
   		if ($dataOperation_ph->{'EntityType'} eq 'Schedulable')
   		{
			push @dataSchedulableEntities_a,
			{
				'ShortName' => $dataOperation_ph->{'EntityName'},
				'Entry'     => $dataOperation_ph->{'EntryName'}
			};
   		}
   	}
   	my $ecucMainFunctionCycleTime_s = $ecucCommon_ph->{'NvMMainFunctionCycleTime'};
   	if ($ecucMainFunctionCycleTime_s > 0)
   	{
   	    # Create a timing event for the MainFunction
   	    push @dataTimingEvents_a,
   	    {
			'ShortName'   => 'EV_MainFunction',
			'StartEntity' => 'MainFunction',
			'Period'      => $ecucMainFunctionCycleTime_s
   	    };
   	}
   	else
   	{
   	    # Create a background event for the MainFunction
   	    push @dataBackgroundEvents_a,
   	    {
			'ShortName'   => 'EV_MainFunction',
			'StartEntity' => 'MainFunction'
   	    };
   	}
   	NvM_Arxml_Ext::ArxmlBswModuleDescription(\%arxmlContext_h,
   	    {
   	        'ShortName'        => $nameComponent_s,
   			'InternalBehavior' =>
   			{
   				'ShortName'           => $nameInternalBehavior_s,
   				'CalledEntities'      => \@dataCalledEntities_a,
   				'SchedulableEntities' => \@dataSchedulableEntities_a,
   				'Events'    =>
   				{
   					'Background' => \@dataBackgroundEvents_a,
   					'Timing'     => \@dataTimingEvents_a
   				}
   			}
   	    });

   	# Generate the SwcBswMapping
	@dataCalledEntities_a = ();
	@dataSchedulableEntities_a = ();
   	foreach my $dataOperation_ph (@{$dataOperations_pa})
   	{
   	    # Collect called entities
   		if ((($dataOperation_ph->{'Interface'} eq 'Service') || ($dataOperation_ph->{'Interface'} eq 'Admin')) &&
   		    ($dataOperation_ph->{'EntityType'} eq 'Called'))
   		{
			push @dataCalledEntities_a,
			{
				'ShortName' => $dataOperation_ph->{'EntityName'},
				'Runnable'  => $dataOperation_ph->{'EntityName'}
			};
   		}

   	    # Collect schedulable entities
   		if ($dataOperation_ph->{'EntityType'} eq 'Schedulable')
   		{
			push @dataSchedulableEntities_a,
			{
				'ShortName' => $dataOperation_ph->{'EntityName'},
				'Runnable'  => $dataOperation_ph->{'EntityName'}
			};
   		}
   	}
   	NvM_Arxml_Ext::ArxmlSwcBswMapping(\%arxmlContext_h,
   	    {
   	        'ShortName'        => $nameComponent_s,
   			'InternalBehavior' =>
   			{
   			    'BSW' =>
   			    {
   				    'ShortName'         => $nameInternalBehavior_s,
   				    'DescriptionName'   => $nameComponent_s
   			    },
   			    'SWC' =>
   			    {
   				    'ShortName'         => $nameInternalBehavior_s,
   				    'ComponentTypeName' => $nameComponent_s
   			    }
   			},
   			'CalledEntities'      => \@dataCalledEntities_a,
   			'SchedulableEntities' => \@dataSchedulableEntities_a
   	    });

	# Generate the footer of the file and write the file contents to the output file
   	NvM_Arxml_Ext::ArxmlPackagesEnd(\%arxmlContext_h);
   	NvM_Arxml_Ext::ArxmlPackageEnd(\%arxmlContext_h, 'AUTOSAR_NvM');
   	NvM_Arxml_Ext::ArxmlPackagesEnd(\%arxmlContext_h);
    NvM_Arxml_Ext::ArxmlFileEnd(\%arxmlContext_h, 'NvM_Cfg_BSWMD.arxml', $dirDestination_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) NvMCommon configuration [IN]
# $_[4]: Reference to (already prepared) NvMBlockDescriptor information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgC
{
	# Store supplied information
	my $nameAction_s     = $_[0];
	my $dirSource_s      = $_[1];
	my $dirDestination_s = $_[2];
	my $ecucCommon_ph    = $_[3];
	my $ecucBlockDescriptors_ph = $_[4];

	# Load the template file
    my $nameTemplateFile_s = 'NvM_Cfg.ct';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('NvM', $dirSource_s . $nameTemplateFile_s);

	# Fill out everything based on common parameters
	my $codeExternals_s = '';
	foreach my $ecucParam_s (sort(keys(%{$ecucCommon_ph})))
	{
		# Fill out the common parameters
		my $value_s = $ecucCommon_ph->{$ecucParam_s};
		if ($ecucParam_s eq 'NvMMultiBlockCallback')
		{
		    # The multi block callback requires special handling
			if ($value_s ne 'NULL_PTR')
			{
				# Add an external if a multi block callback is configured
				$codeExternals_s .= "\n" . '// Multi block callback';
                $codeExternals_s .= "\n" . '/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */';
				$codeExternals_s .= "\n" . 'extern void ' . $value_s . '(uint8 ServiceId, NvM_RequestResultType JobResult);';
                $codeExternals_s .= "\n";

                # Put "real" pointer to the multiblock callback function in the corresponding structure (not only the name)
                $value_s = '&' . $value_s;
			}
            $contentsGenFile_s =~ s/<\/NVM_MULTI_BLOCK_CALLBACK\/>/$value_s/;
		}
		elsif ($ecucParam_s eq 'NvMRbObserverCallback')
		{
		    # The observer callback requires special handling
			if ($value_s ne 'NULL_PTR')
			{
				# Add an external if an observer callback is configured
				$codeExternals_s .= "\n" . '// Observer callback';
                $codeExternals_s .= "\n" . '/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */';
				$codeExternals_s .= "\n" . 'extern Std_ReturnType ' . $value_s . '(NvM_BlockIdType BlockId, uint8 ServiceId, NvM_RequestResultType JobResult);';
                $codeExternals_s .= "\n";

                # Put "real" pointer to the observer callback function in the corresponding structure (not only the name)
                $value_s = '&' . $value_s;
			}
            $contentsGenFile_s =~ s/<\/NVM_RB_OBSERVER_CALLBACK\/>/$value_s/;
		}
		else
		{
		    # All other common parameters are taken over as is
            $contentsGenFile_s =~ s/<\/$ecucParam_s\/>/$value_s/;
		}
	}

	# Fill the array of (persistent ID, block ID) couples
	my @ByPersIdSortedNames_a = sort {$ecucBlockDescriptors_ph->{'ByName'}{$a}{'NvMRbBlockPersistentId'} <=> $ecucBlockDescriptors_ph->{'ByName'}{$b}{'NvMRbBlockPersistentId'}} (keys(%{$ecucBlockDescriptors_ph->{'ByName'}})) ;
	my $codeSortedPersIBlockId_s = "    //{PersId, BlockId}\n";
	foreach my $nameBlock_s (@ByPersIdSortedNames_a)
	{
		if (($nameBlock_s eq 'NvM_MultiBlock') || (($nameBlock_s eq 'NvM_ConfigId') && (!$ecucCommon_ph->{'Prv_isConfigIdNeeded'})))
		{
			# No (persistent ID, block ID) couple is generated for block #0 or for block #1 when dynamic config is disabled
		}
		else
		{
			my $persId_s = $ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'NvMRbBlockPersistentId'};
			my $blockId_s = $ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'NvMNvramBlockIdentifier'};
			$codeSortedPersIBlockId_s .= "    {$persId_s, $blockId_s}, // NvMConf_NvMBlockDescriptor_$nameBlock_s\n";

			# Fill the (persistent ID, block ID) couple for the NV blocks of NvM-dataset-blocks
			if (($ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'NvMBlockManagementType'} eq 'NVM_BLOCK_DATASET') &&
				($ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'NvMNvBlockNum'} > 1))
			{
			    my $datasetPersistentIds_ph = $ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'datasetPersistentIds_h'};
		        foreach my $NvPersistentId_s (sort {$a <=> $b} (keys(%{$datasetPersistentIds_ph})))
		        {
		            my $nameNvBlock_s = $ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'datasetPersistentIds_h'}{$NvPersistentId_s};
		            $codeSortedPersIBlockId_s .= "    {$NvPersistentId_s, $blockId_s}, // NvMConf_NvMBlockDescriptor_$nameNvBlock_s\n";
		        }
			}
		}
	}

	# Fill out the block properties plus additional externals
	my $codeBlockProperties_s = '';
	my %ecucRamBlockDataAddresses_h = (); # Initialize a hash to be used to avoid the double declaration of RAM blocks shared by different NvM blocks
	my %ecucRomBlockDataAddresses_h = (); # Initialize a hash to be used to avoid the double declaration of ROM blocks shared by different NvM blocks
	foreach my $nameBlock_s (@{$ecucBlockDescriptors_ph->{'ByNumber'}})
	{
		my $ecucBlockDescriptor_ph = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s};
		my $idBlock_s = $ecucBlockDescriptor_ph->{'NvMNvramBlockIdentifier'};

		# Translate ECUC values to code fragments where necessary
		my $ecucRamBlockDataAddress_s = $ecucBlockDescriptor_ph->{'NvMRamBlockDataAddress'};
		my $codeRamBlockDataAddress_s;
		if($ecucBlockDescriptor_ph->{'NvMBlockUseSyncMechanism'})
        {
            $codeRamBlockDataAddress_s = '(void *) &(NvM_Prv_RamMirror_au8)';
        }
        elsif (($ecucRamBlockDataAddress_s =~ /&([a-zA-Z_])([a-zA-Z0-9_])*/) || ($ecucRamBlockDataAddress_s =~ /0x[0-9a-fA-F]+/) || ($ecucRamBlockDataAddress_s eq 'NULL_PTR'))
		{
			$codeRamBlockDataAddress_s = '(void *) ' . $ecucRamBlockDataAddress_s;
		}
		else
		{
			$codeRamBlockDataAddress_s = '(void *) &(' . $ecucRamBlockDataAddress_s . ')';
		}
		my $ecucRomBlockDataAddress_s = $ecucBlockDescriptor_ph->{'NvMRomBlockDataAddress'};
		my $codeRomBlockDataAddress_s;
		if (($ecucRomBlockDataAddress_s =~ /&([a-zA-Z_])([a-zA-Z0-9_])*/) || ($ecucRomBlockDataAddress_s =~ /0x[0-9a-fA-F]+/) || ($ecucRomBlockDataAddress_s eq 'NULL_PTR'))
		{
			$codeRomBlockDataAddress_s = '(const void *) ' . $ecucRomBlockDataAddress_s;
		}
		else
		{
			$codeRomBlockDataAddress_s = '(const void *) &(' . $ecucRomBlockDataAddress_s . ')';
		}
        my $ecucSingleBlockCallback_s = $ecucBlockDescriptor_ph->{'NvMSingleBlockCallback'};
        my $codeSingleBlockCallback_s;
        if ($ecucSingleBlockCallback_s ne 'NULL_PTR')
        {
            $codeSingleBlockCallback_s = '&' . $ecucSingleBlockCallback_s;
        }
        else
        {
            $codeSingleBlockCallback_s = 'NULL_PTR';
        }
        my $ecucInitBlockCallback_s = $ecucBlockDescriptor_ph->{'NvMInitBlockCallback'};
        my $codeInitBlockCallback_s;
        if ($ecucInitBlockCallback_s ne 'NULL_PTR')
        {
            $codeInitBlockCallback_s = '&' . $ecucInitBlockCallback_s;
        }
        else
        {
            $codeInitBlockCallback_s = 'NULL_PTR';
        }
        my $ecucReadRamBlockFromNvCallback_s = $ecucBlockDescriptor_ph->{'NvMReadRamBlockFromNvCallback'};
        my $codeReadRamBlockFromNvCallback_s;
        if ($ecucReadRamBlockFromNvCallback_s ne 'NULL_PTR')
        {
            $codeReadRamBlockFromNvCallback_s = '&' . $ecucReadRamBlockFromNvCallback_s;
        }
        else
        {
            $codeReadRamBlockFromNvCallback_s = 'NULL_PTR';
        }
        my $ecucWriteRamBlockToNvCallback_s = $ecucBlockDescriptor_ph->{'NvMWriteRamBlockToNvCallback'};
        my $codeWriteRamBlockToNvCallback_s;
        if ($ecucWriteRamBlockToNvCallback_s ne 'NULL_PTR')
        {
            $codeWriteRamBlockToNvCallback_s = '&' . $ecucWriteRamBlockToNvCallback_s;
        }
        else
        {
            $codeWriteRamBlockToNvCallback_s = 'NULL_PTR';
        }
		my %codeFlagTranslationHash_h = (
		    'NvMRbInitBlockAtLayoutChange'    => 'NVM_PRV_BLOCK_FLAG_SELECT_FOR_INIT_AT_LAYOUT_CHANGE',
            'NvMRbSelectBlockForFirstInitAll' => 'NVM_PRV_BLOCK_FLAG_SELECT_FOR_FIRST_INIT_ALL',
			'NvMSelectBlockForReadAll'        => 'NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL',
			'NvMSelectBlockForWriteAll'       => 'NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL',
			'NvMBlockWriteProt'               => 'NVM_PRV_BLOCK_FLAG_WRITE_PROTECTED',
			'NvMWriteBlockOnce'               => 'NVM_PRV_BLOCK_FLAG_WRITE_ONCE',
			'NvMResistantToChangedSw'         => 'NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW',
			'NvMBlockUseSyncMechanism'        => 'NVM_PRV_BLOCK_FLAG_USE_SYNC_MECHANISM'
			);
		my $codeFlags_s = '';
		foreach my $ecucFlag_s (sort(keys(%codeFlagTranslationHash_h)))
		{
			if ($ecucBlockDescriptor_ph->{$ecucFlag_s})
			{
				$codeFlags_s .= ' | ' unless ($codeFlags_s eq '');
				$codeFlags_s .= $codeFlagTranslationHash_h{$ecucFlag_s};
			}
		}
		$codeFlags_s = '0' if ($codeFlags_s eq '');

		# TASK TRACE [NVM143] Generate one entry of the block descriptor table
		$codeBlockProperties_s .= "    {\n";
		$codeBlockProperties_s .= "        // Block descriptor of NVRAM block $nameBlock_s (NvM block ID: $idBlock_s";
		if (($idBlock_s == 0) || (($idBlock_s == 1) && (!$ecucCommon_ph->{'Prv_isConfigIdNeeded'})))
		{
			# Multi block or unused config ID block
			$codeBlockProperties_s .= "):\n";
			$codeBlockProperties_s .= "        0, // MemIf block ID (this block is not stored on any memory device)\n";
		}
		else
		{
			# All other blocks including config ID block when dynamic config is enabled
			$codeBlockProperties_s .= ", persistent ID: $ecucBlockDescriptor_ph->{'NvMRbBlockPersistentId'}):\n";
			if ($ecucBlockDescriptor_ph->{NvMNvramDeviceId} == 0)
			{
				$codeBlockProperties_s .= "        FeeConf_FeeBlockConfiguration_$nameBlock_s, // MemIf block ID\n";
			}
			else
			{
				$codeBlockProperties_s .= "        EaConf_EaBlockConfiguration_$nameBlock_s, // MemIf block ID\n";
			}
		}
		$codeBlockProperties_s .= "        $ecucBlockDescriptor_ph->{'NvMNvBlockLength'}, // Block length\n";
		$codeBlockProperties_s .= "        $ecucBlockDescriptor_ph->{'NvMNvramDeviceId'}, // Device index (0: Fee, 1..254: Ea)\n";
		$codeBlockProperties_s .= "        $ecucBlockDescriptor_ph->{NvMNvBlockNum}, // Number of NV blocks\n";
		$codeBlockProperties_s .= "        $ecucBlockDescriptor_ph->{'NvMRomBlockNum'}, // Number of ROM blocks\n";
		$codeBlockProperties_s .= "        $codeRamBlockDataAddress_s, // RAM block data address\n";
		$codeBlockProperties_s .= "        $codeRomBlockDataAddress_s, // ROM block data address\n";
		$codeBlockProperties_s .= "        $codeSingleBlockCallback_s, // Single block callback\n";
		$codeBlockProperties_s .= "        $codeInitBlockCallback_s, // Initialization callback\n";
		$codeBlockProperties_s .= "        $codeReadRamBlockFromNvCallback_s, // Explicit sync read callback\n";
        $codeBlockProperties_s .= "        $codeWriteRamBlockToNvCallback_s, // Explicit sync write callback\n";
		$codeBlockProperties_s .= "        $ecucBlockDescriptor_ph->{'NvMBlockManagementType'}, // Block management type\n";
		$codeBlockProperties_s .= "        $ecucBlockDescriptor_ph->{'NvMBlockJobPriority'}, // Job priority (0: Immediate, 1: Standard)\n";
		$codeBlockProperties_s .= "        $codeFlags_s // Block flags\n";
		$codeBlockProperties_s .= "    },\n";

		# Add externals for all user-defined blocks
		# Note: All externals related to NvM's own special blocks 0 and 1 are declared in NvM header files
		#       because these declarations are also needed for the NvM files defining the related items
		if ($idBlock_s >= 2)
		{
		    my $ecucRbGenRteServicePort_s = $ecucBlockDescriptor_ph->{'NvMRbGenRteServicePort'};

			# Add an external if an initialization callback is configured and the user is not cummunicating with NvM via RTE.
			# NOTE: If the user is communicating with NvM via RTE, the init callback is declared in Rte_NvM.h included in NvM_Cfg.c
			if (($ecucBlockDescriptor_ph->{'NvMInitBlockCallback'} ne 'NULL_PTR') && (! $ecucRbGenRteServicePort_s))
			{
				my $value_s = $ecucBlockDescriptor_ph->{'NvMInitBlockCallback'};
                $codeExternals_s .= "\n" . '// Init block callback of NVRAM block ' . $nameBlock_s;
                $codeExternals_s .= "\n" . '/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */';
                $codeExternals_s .= "\n" . 'extern Std_ReturnType ' . $value_s . '(void);';
                $codeExternals_s .= "\n";
			}

			# Add an external if a single block callback is configured and the user is not cummunicating with NvM via RTE.
            # NOTE: If the user is communicating with NvM via RTE, the single block callback is declared in Rte_NvM.h included in NvM_Cfg.c
			if (($ecucBlockDescriptor_ph->{'NvMSingleBlockCallback'} ne 'NULL_PTR') && (! $ecucRbGenRteServicePort_s))
			{
				my $value_s = $ecucBlockDescriptor_ph->{'NvMSingleBlockCallback'};
                $codeExternals_s .= "\n" . '// Single block callback of NVRAM block ' . $nameBlock_s;
                $codeExternals_s .= "\n" . '/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */';
                $codeExternals_s .= "\n" . 'extern Std_ReturnType ' . $value_s . '(uint8 ServiceId, NvM_RequestResultType JobResult);';
                $codeExternals_s .= "\n";
			}

			# Add an external if a read from mirror callback is configured and the user is not cummunicating with NvM via RTE.
            # NOTE: If the user is communicating with NvM via RTE, the explicit sync read callback is declared in Rte_NvM.h included in NvM_Cfg.c
            if (($ecucBlockDescriptor_ph->{'NvMReadRamBlockFromNvCallback'} ne 'NULL_PTR') && (! $ecucRbGenRteServicePort_s))
            {
                my $value_s = $ecucBlockDescriptor_ph->{'NvMReadRamBlockFromNvCallback'};
                $codeExternals_s .= "\n" . '// Explicit sync read callback of NVRAM block ' . $nameBlock_s;
                $codeExternals_s .= "\n" . '/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */';
                $codeExternals_s .= "\n" . 'extern Std_ReturnType ' . $value_s . '(void* NvMBuffer);';
                $codeExternals_s .= "\n";
            }

            # Add an external if a write to mirror callback is configured and the user is not cummunicating with NvM via RTE.
            # NOTE: If the user is communicating with NvM via RTE, the explicit sync write callback is declared in Rte_NvM.h included in NvM_Cfg.c
            if (($ecucBlockDescriptor_ph->{'NvMWriteRamBlockToNvCallback'} ne 'NULL_PTR') && (! $ecucRbGenRteServicePort_s))
            {
                my $value_s = $ecucBlockDescriptor_ph->{'NvMWriteRamBlockToNvCallback'};
                $codeExternals_s .= "\n" . '// Explicit sync write callback of NVRAM block ' . $nameBlock_s;
                $codeExternals_s .= "\n" . '/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */';
                $codeExternals_s .= "\n" . 'extern Std_ReturnType ' . $value_s . '(void* NvMBuffer);';
                $codeExternals_s .= "\n";
            }

			# Add external declarations if a RAM or ROM variable is configured
			if (($ecucRamBlockDataAddress_s !~ /0x[0-9a-fA-F]+/) && ($ecucRamBlockDataAddress_s ne 'NULL_PTR'))
			{
                $codeExternals_s .= "\n" . '// RAM block of NVRAM block ' . $nameBlock_s;
                # Avoid multiple declarations of a RAM block when different NvM blocks are sharing the same RAM block
                if ($ecucRamBlockDataAddress_s =~ /^&/)
                {
                    $ecucRamBlockDataAddress_s =~ s/&//;
                }
                if(!exists($ecucRamBlockDataAddresses_h{$ecucRamBlockDataAddress_s}))
                {
                    $ecucRamBlockDataAddresses_h{$ecucRamBlockDataAddress_s} = $nameBlock_s;
                    $codeExternals_s .= "\n" . '/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */';
                    $codeExternals_s .= "\n" . 'extern uint8 ' . $ecucRamBlockDataAddress_s . '[' . $ecucBlockDescriptor_ph->{NvMNvBlockLength} . '];';
                }
                else
                {
					$codeExternals_s .= "\n" . '// Same RAM block as used in NVRAM block ' . $ecucRamBlockDataAddresses_h{$ecucRamBlockDataAddress_s};
                }
                $codeExternals_s .= "\n";
			}
			if (($ecucRomBlockDataAddress_s !~ /0x[0-9a-fA-F]+/) && ($ecucRomBlockDataAddress_s ne 'NULL_PTR'))
			{
                $codeExternals_s .= "\n" . '// ROM block start address of NVRAM block ' . $nameBlock_s;
                # Avoid multiple declarations of a ROM block when different NvM blocks are sharing the same ROM block
                if ($ecucRomBlockDataAddress_s =~ /^&/)
                {
                    $ecucRomBlockDataAddress_s =~ s/&//;
                }
			    if(!exists($ecucRomBlockDataAddresses_h{$ecucRomBlockDataAddress_s}))
			    {
                    $ecucRomBlockDataAddresses_h{$ecucRomBlockDataAddress_s} = $nameBlock_s;
                    $codeExternals_s .= "\n" . '/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */';
                    my $RomSize_s = $ecucBlockDescriptor_ph->{NvMNvBlockLength} * $ecucBlockDescriptor_ph->{NvMRomBlockNum};
                    $codeExternals_s .= "\n" . 'extern const uint8 ' . $ecucRomBlockDataAddress_s . '[' . $RomSize_s . '];';

			    }
			    else
			    {
					$codeExternals_s .= "\n" . '// Same ROM block as used in NVRAM block ' . $ecucRomBlockDataAddresses_h{$ecucRomBlockDataAddress_s};
			    }
                $codeExternals_s .= "\n";
			}
		}
	}
	$contentsGenFile_s =~ s/<\/EXTERNALS\/>/$codeExternals_s/;
	$contentsGenFile_s =~ s/<\/PERS_ID_BLOCK_ID\/>/$codeSortedPersIBlockId_s/;
	$contentsGenFile_s =~ s/<\/BLOCK_PROPERTIES\/>/$codeBlockProperties_s/;

	# Write the filled out template to the output file
	my $nameGenFile_s = 'NvM_Cfg.c';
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
# $_[3]: Reference to (already prepared) NvMCommon configuration [IN]
# $_[4]: Reference to (already prepared) NvMBlockDescriptor information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgH
{
	# Store supplied information
	my $nameAction_s     = $_[0];
	my $dirSource_s      = $_[1];
	my $dirDestination_s = $_[2];
	my $ecucCommon_ph    = $_[3];
	my $ecucBlockDescriptors_ph = $_[4];

	# Load the template file
    my $nameTemplateFile_s = 'NvM_Cfg.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('NvM', $dirSource_s . $nameTemplateFile_s);

	# Fill out everything based on common parameters
	foreach my $ecucParam_s (sort(keys(%{$ecucCommon_ph})))
	{
		$contentsGenFile_s =~ s/<\/$ecucParam_s\/>/$ecucCommon_ph->{$ecucParam_s}/;
	}

	# Generate the maintenance feature switch
    my $existRedundantBlock_s = 'STD_OFF';
    foreach my $nameBlock_s (keys(%{$ecucBlockDescriptors_ph->{'ByName'}}))
    {
        if ($ecucBlockDescriptors_ph->{'ByName'}{$nameBlock_s}{'NvMBlockManagementType'} eq 'NVM_BLOCK_REDUNDANT')
        {
            $existRedundantBlock_s = 'STD_ON';
        }
    }
    $contentsGenFile_s =~ s/<\/NvMMaintainRedundantBlocks\/>/$existRedundantBlock_s/;

	# Generate the block ID defines
	my $codeBlockIds = '';
	foreach my $nameBlock_s (@{$ecucBlockDescriptors_ph->{'ByNumber'}})
	{
		# Add an entry for this block in the block enum
		my $idBlock_s = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMNvramBlockIdentifier'};
		$codeBlockIds .= '#define NvMConf_NvMBlockDescriptor_' . $nameBlock_s . ' (' . $idBlock_s . 'u)' . "\n";
	}
	$contentsGenFile_s =~ s/<\/BLOCK_IDS\/>/$codeBlockIds/;

    # Generate the Nv-blocks' lengths defines
    my $codeNvBlocksLengths = '';
    foreach my $nameBlock_s (@{$ecucBlockDescriptors_ph->{'ByNumber'}})
    {
        # Add an entry for this block in the block enum
        my $NvBlockLength_s = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMNvBlockLength'};
        $codeNvBlocksLengths .= '#define NVM_CFG_NV_BLOCK_LENGTH_' . $nameBlock_s . ' (' . $NvBlockLength_s . 'u)' . "\n";
    }
    $contentsGenFile_s =~ s/<\/NV_BLOCKS_LENGTHS\/>/$codeNvBlocksLengths/;

    # Determine RAM mirror size
    my $mirrorLength_s = 0;
    # TASK TRACE[NVM513] the size of the mirror is equal to the length of the longest NvM block configured to use explicit configuration
    foreach my $nameBlock_s (@{$ecucBlockDescriptors_ph->{'ByNumber'}})
    {
        my $ecucBlockDescriptor_ph = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s};
        my $ecucUseSyncMechanism_s = $ecucBlockDescriptor_ph->{'NvMBlockUseSyncMechanism'};
        my $ecucNvBlockLength_s    = $ecucBlockDescriptor_ph->{'NvMNvBlockLength'};
        if ($ecucUseSyncMechanism_s)
        {
            if ($ecucNvBlockLength_s > $mirrorLength_s)
            {
                $mirrorLength_s = $ecucNvBlockLength_s;
            }
        }
    }

	# Generate RAM mirror definitions
    my $codeRamMirrorDefinitions_s = '#define NVM_PRV_HAS_RAM_MIRROR  ' . (($mirrorLength_s > 0) ? 'STD_ON' : 'STD_OFF')."\n";
    $codeRamMirrorDefinitions_s   .= '#define NVM_PRV_SIZE_RAM_MIRROR (' . $mirrorLength_s . 'u)' . "\n";
    $contentsGenFile_s =~ s/<\/RAM_MIRROR_DEFINITIONS\/>/$codeRamMirrorDefinitions_s/;

    # Generate the ID of the last user block
    my $nbBlocks_s = scalar(@{$ecucBlockDescriptors_ph->{'ByNumber'}});
    my $idLastBlock_s = $nbBlocks_s - 1;
    $contentsGenFile_s =~ s/<\/NvMCfgLastUserBlock\/>/$idLastBlock_s/;

	# Generate additional internal helper definitions
	my $codeHelpers_s = '';
	$codeHelpers_s .= '#define NVM_PRV_FIRST_USED_BLOCK (' . ($ecucCommon_ph->{'Prv_isConfigIdNeeded'} ? '1' : '2') . 'u)' . "\n";
	$codeHelpers_s .= '#define NVM_PRV_NR_BLOCKS (' . $nbBlocks_s . 'u)' . "\n";
	$codeHelpers_s .= '#define NVM_PRV_NR_PERSISTENT_IDS (' . $ecucBlockDescriptors_ph->{'PersisIdsNum'} . 'u)';
	$contentsGenFile_s =~ s/<\/HELPER_DEFINITIONS\/>/$codeHelpers_s/;

	# Write the filled out template to the output file
	my $nameGenFile_s = 'NvM_Cfg.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgSWCD: Generation of SWCD file for RTE
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) NvMCommon configuration [IN]
# $_[3]: Reference to (already prepared) NvMBlockDescriptor information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgSWCD
{
	# Store supplied information
	my $nameAction_s			= $_[0];
	my $dirDestination_s		= $_[1];
	my $ecucCommon_ph			= $_[2];
	my $ecucBlockDescriptors_ph	= $_[3];

	# Get the operations lookup table
	my $dataOperations_pa = NvM_Preprocess_Ext::GetOperationsLookup();

	# Extract the configured ARXML version
	my $ecucVersion_s = $ecucCommon_ph->{'NvMRbGenArxmlVersion'};
	$ecucVersion_s =~ m/NVM_GEN_ARXML_VERSION_([0-9]+)/;
	my $arxmlVersion_s = $1;

    # Generate the header of the file
	my %arxmlContext_h;
    NvM_Arxml_Ext::ArxmlFileBegin(\%arxmlContext_h, $nameAction_s, $arxmlVersion_s);
   	NvM_Arxml_Ext::ArxmlPackagesBegin(\%arxmlContext_h);
   	NvM_Arxml_Ext::ArxmlPackageBegin(\%arxmlContext_h, 'AUTOSAR_NvM');
   	NvM_Arxml_Ext::ArxmlPackagesBegin(\%arxmlContext_h);

	# Generate the client/server interfaces
   	NvM_Arxml_Ext::ArxmlPackageBegin(\%arxmlContext_h, 'PortInterfaces');
   	NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'ELEMENTS');
    my $nameAdminInterface_s = 'NvMAdmin';
    NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'CLIENT-SERVER-INTERFACE');
    NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'SHORT-NAME', $nameAdminInterface_s);
    NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'IS-SERVICE', 'true');
    NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'OPERATIONS');
    foreach my $dataOperation_ph (@{$dataOperations_pa})
    {
        if ($dataOperation_ph->{'Interface'} eq 'Admin')
        {
            NvM_Arxml_Ext::ArxmlClientServerOperation(\%arxmlContext_h, $nameAdminInterface_s, $dataOperation_ph);
        }
    }
    NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'OPERATIONS');
    NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'POSSIBLE-ERRORS');
    NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'APPLICATION-ERROR');
    NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'SHORT-NAME', 'E_NOT_OK');
    NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'ERROR-CODE', '1');
    NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'APPLICATION-ERROR');
    NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'POSSIBLE-ERRORS');
    NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'CLIENT-SERVER-INTERFACE');
    my $nameMirrorInterface_s = 'NvMMirror';
    NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'CLIENT-SERVER-INTERFACE');
    NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'SHORT-NAME', $nameMirrorInterface_s);
    NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'IS-SERVICE', 'true');
    NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'OPERATIONS');
    foreach my $dataOperation_ph (@{$dataOperations_pa})
    {
        if ($dataOperation_ph->{'Interface'} eq 'Mirror')
        {
            NvM_Arxml_Ext::ArxmlClientServerOperation(\%arxmlContext_h, $nameMirrorInterface_s, $dataOperation_ph);
        }
    }
    NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'OPERATIONS');
    NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'POSSIBLE-ERRORS');
    NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'APPLICATION-ERROR');
    NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'SHORT-NAME', 'E_NOT_OK');
    NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'ERROR-CODE', '1');
    NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'APPLICATION-ERROR');
    NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'POSSIBLE-ERRORS');
    NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'CLIENT-SERVER-INTERFACE');
    my $nameInitBlockInterface_s = 'NvMNotifyInitBlock';
   	NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'CLIENT-SERVER-INTERFACE');
   	NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'SHORT-NAME', $nameInitBlockInterface_s);
   	NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'IS-SERVICE', 'true');
   	NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'OPERATIONS');
   	foreach my $dataOperation_ph (@{$dataOperations_pa})
   	{
   		if ($dataOperation_ph->{'Interface'} eq 'InitBlock')
   		{
		   	NvM_Arxml_Ext::ArxmlClientServerOperation(\%arxmlContext_h, $nameInitBlockInterface_s, $dataOperation_ph);
   		}
   	}
   	NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'OPERATIONS');
   	NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'CLIENT-SERVER-INTERFACE');
    my $nameJobFinishedInterface_s = 'NvMNotifyJobFinished';
    NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'CLIENT-SERVER-INTERFACE');
    NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'SHORT-NAME', $nameJobFinishedInterface_s);
    NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'IS-SERVICE', 'true');
    NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'OPERATIONS');
    foreach my $dataOperation_ph (@{$dataOperations_pa})
    {
        if ($dataOperation_ph->{'Interface'} eq 'JobFinished')
        {
            NvM_Arxml_Ext::ArxmlClientServerOperation(\%arxmlContext_h, $nameJobFinishedInterface_s, $dataOperation_ph);
        }
    }
    NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'OPERATIONS');
    NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'CLIENT-SERVER-INTERFACE');
	my $nameServiceInterface_s = 'NvMService';
   	NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'CLIENT-SERVER-INTERFACE');
   	NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'SHORT-NAME', $nameServiceInterface_s);
   	NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'IS-SERVICE', 'true');
   	NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'OPERATIONS');
   	foreach my $dataOperation_ph (@{$dataOperations_pa})
   	{
   		if ($dataOperation_ph->{'Interface'} eq 'Service')
   		{
		   	NvM_Arxml_Ext::ArxmlClientServerOperation(\%arxmlContext_h, $nameServiceInterface_s, $dataOperation_ph);
   		}
   	}
   	NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'OPERATIONS');
   	NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'POSSIBLE-ERRORS');
   	NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'APPLICATION-ERROR');
   	NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'SHORT-NAME', 'E_NOT_OK');
   	NvM_Arxml_Ext::ArxmlInlineElement(\%arxmlContext_h, 'ERROR-CODE', '1');
   	NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'APPLICATION-ERROR');
   	NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'POSSIBLE-ERRORS');
   	NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'CLIENT-SERVER-INTERFACE');
   	NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'ELEMENTS');
   	NvM_Arxml_Ext::ArxmlPackageEnd(\%arxmlContext_h, 'PortInterfaces');

   	# Generate the component implementation section
	my $nameComponent_s = 'NvM';
	my $nameInternalBehavior_s = 'NVRAMManager';
   	NvM_Arxml_Ext::ArxmlPackageBegin(\%arxmlContext_h, 'SwcImplementations');
   	NvM_Arxml_Ext::ArxmlBlockBegin(\%arxmlContext_h, 'ELEMENTS');
   	NvM_Arxml_Ext::ArxmlSwcImplementation(\%arxmlContext_h,
   		{
   			'ShortName'        => $nameComponent_s,
   			'Component'        => $nameComponent_s,
   			'InternalBehavior' => $nameInternalBehavior_s,
   			'VendorId'         => '6',
   			'SwcBswMappingRef' => '/AUTOSAR_NvM/SwcBswMappings/NvM'
   		});
   	NvM_Arxml_Ext::ArxmlBlockEnd(\%arxmlContext_h, 'ELEMENTS');
   	NvM_Arxml_Ext::ArxmlPackageEnd(\%arxmlContext_h, 'SwcImplementations');

	# Prepare the service component type (including internal behavior)
	my @dataPPorts_a = ();
	my @dataOperationInvokedEvents_a = ();
	my @dataPortApiOptionsP_a = ();
    my @dataPortApiOptionsR_a = ();
    my @dataRPorts_a = ();
	my @dataSynchronousServerCallPoints_a = ();
	foreach my $nameBlock_s (@{$ecucBlockDescriptors_ph->{'ByNumber'}})
	{
	    my $isAdminPortEnabled_s = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMRbGenRteAdminPort'};
        my $isServicePortEnabled_s = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMRbGenRteServicePort'};

        # TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2748] Don't create anything block-specific if service port creation is disabled for this block
        next if (!$isServicePortEnabled_s);

	    # Prepare PPorts
		push @dataPPorts_a,
		{
			'ShortName' => $nameBlock_s,
			'Interface' => $nameServiceInterface_s
		};
		if ($isAdminPortEnabled_s)
		{
            # TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2747] Only create an admin port for this block if enabled in configuration
            push @dataPPorts_a,
            {
                'ShortName' => $nameBlock_s . '_Admin',
                'Interface' => $nameAdminInterface_s
            };
		}

		# Prepare operation invoked events
	   	foreach my $dataOperation_ph (@{$dataOperations_pa})
	   	{
	   		if ($dataOperation_ph->{'Interface'} eq 'Service')
	   		{
		   		my $nameOperationInvokedEvent_s = $dataOperation_ph->{'EventPrefix'} . '_' . $nameBlock_s;
				push @dataOperationInvokedEvents_a,
				{
					'ShortName'          => $nameOperationInvokedEvent_s,
					'OperationInterface' => $nameServiceInterface_s,
					'OperationName'      => $dataOperation_ph->{'ShortName'},
					'InvokedOnPPort'     => $nameBlock_s,
					'StartRunnable'      => $dataOperation_ph->{'EntityName'}
				};
	   		}
            if ($dataOperation_ph->{'Interface'} eq 'Admin')
            {
                if ($isAdminPortEnabled_s)
                {
                    my $nameOperationInvokedEvent_s = $dataOperation_ph->{'EventPrefix'} . '_' . $nameBlock_s;
                    push @dataOperationInvokedEvents_a,
                    {
                        'ShortName'          => $nameOperationInvokedEvent_s,
                        'OperationInterface' => $nameAdminInterface_s,
                        'OperationName'      => $dataOperation_ph->{'ShortName'},
                        'InvokedOnPPort'     => $nameBlock_s . '_Admin',
                        'StartRunnable'      => $dataOperation_ph->{'EntityName'}
                    };
                }
            }
	   	}

	   	# Prepare port API options for the PPorts
		push @dataPortApiOptionsP_a,
		{
			'ShortName' => 'PDA_' . $nameBlock_s,
			'PPort'     => $nameBlock_s,
			'Type'      => 'NvM_BlockIdType',
			'Value'     => $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMNvramBlockIdentifier'}
		};
		if ($isAdminPortEnabled_s)
		{
            push @dataPortApiOptionsP_a,
            {
                'ShortName' => 'PDA_' . $nameBlock_s . '_Admin',
                'PPort'     => $nameBlock_s . '_Admin',
                'Type'      => 'NvM_BlockIdType',
                'Value'     => $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMNvramBlockIdentifier'}
            };
		}

        # Prepare RPorts and synchronous server call points
        if ($ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMInitBlockCallback'} ne 'NULL_PTR')
        {
            push @dataRPorts_a,
            {
                'ShortName' => $nameBlock_s . '_Init',
                'Interface' => $nameInitBlockInterface_s
            };
            push @dataPortApiOptionsR_a,
            {
                'RPort'     => $nameBlock_s . '_Init'
            };
            push @dataSynchronousServerCallPoints_a,
            {
                'ShortName'          => 'SSCP_' . $nameBlock_s . '_Init',
                'OperationInterface' => $nameInitBlockInterface_s,
                'OperationName'      => 'InitBlock',
                'InvokedOnRPort'     => $nameBlock_s . '_Init'
            };
        }
        if (($ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMReadRamBlockFromNvCallback'} ne 'NULL_PTR') &&
            ($ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMWriteRamBlockToNvCallback'} ne 'NULL_PTR'))
        {
            push @dataRPorts_a,
            {
                'ShortName' => $nameBlock_s . '_Mirror',
                'Interface' => $nameMirrorInterface_s
            };
            push @dataPortApiOptionsR_a,
            {
                'RPort'     => $nameBlock_s . '_Mirror'
            };
            push @dataSynchronousServerCallPoints_a,
            {
                'ShortName'          => 'SSCP_' . $nameBlock_s . '_MirrorRead',
                'OperationInterface' => $nameMirrorInterface_s,
                'OperationName'      => 'ReadRamBlockFromNvmNvM',
                'InvokedOnRPort'     => $nameBlock_s . '_Mirror'
            };
            push @dataSynchronousServerCallPoints_a,
            {
                'ShortName'          => 'SSCP_' . $nameBlock_s . '_MirrorWrite',
                'OperationInterface' => $nameMirrorInterface_s,
                'OperationName'      => 'WriteRamBlockToNvmNvM',
                'InvokedOnRPort'     => $nameBlock_s . '_Mirror'
            };
        }
        if ($ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{'NvMSingleBlockCallback'} ne 'NULL_PTR')
        {
            push @dataRPorts_a,
            {
                'ShortName' => $nameBlock_s . '_Finished',
                'Interface' => $nameJobFinishedInterface_s
            };
            push @dataPortApiOptionsR_a,
            {
                'RPort'     => $nameBlock_s . '_Finished'
            };
            push @dataSynchronousServerCallPoints_a,
            {
                'ShortName'          => 'SSCP_' . $nameBlock_s . '_Finished',
                'OperationInterface' => $nameJobFinishedInterface_s,
                'OperationName'      => 'JobFinished',
                'InvokedOnRPort'     => $nameBlock_s . '_Finished'
            };
        }
    }

    # Prepare runnables
    my @dataRunnables_a = ();
    foreach my $dataOperation_ph (@{$dataOperations_pa})
    {
        if (($dataOperation_ph->{'Interface'} eq 'Service') || ($dataOperation_ph->{'Interface'} eq 'Admin'))
        {
            push @dataRunnables_a,
            {
                'ShortName'   => $dataOperation_ph->{'EntityName'},
                'Symbol'      => $dataOperation_ph->{'RunblSymbol'},
                'IsReentrant' => 'true'
            };
        }
    }
	push @dataRunnables_a,
	{
		'ShortName'                   => 'MainFunction',
		'Symbol'                      => 'NvM_MainFunction',
		'IsReentrant'                 => 'false',
		'SynchronousServerCallPoints' => \@dataSynchronousServerCallPoints_a
	};

    # Now actually generate the service component type (including internal behavior)
   	NvM_Arxml_Ext::ArxmlServiceComponentType(\%arxmlContext_h,
   		{
   			'ShortName'        => $nameComponent_s,
   			'PPorts'           => \@dataPPorts_a,
   			'RPorts'           => \@dataRPorts_a,
   			'InternalBehavior' =>
   			{
   				'ShortName' => $nameInternalBehavior_s,
   				'Events'    =>
   				{
   					'OperationInvoked' => \@dataOperationInvokedEvents_a
   				},
   				'PortApiOptionsP' => \@dataPortApiOptionsP_a,
                'PortApiOptionsR' => \@dataPortApiOptionsR_a,
   				'Runnables'       => \@dataRunnables_a
   			}
   		});

	# Generate the footer of the file and write the file contents to the output file
   	NvM_Arxml_Ext::ArxmlPackagesEnd(\%arxmlContext_h);
   	NvM_Arxml_Ext::ArxmlPackageEnd(\%arxmlContext_h, 'AUTOSAR_NvM');
   	NvM_Arxml_Ext::ArxmlPackagesEnd(\%arxmlContext_h);
    NvM_Arxml_Ext::ArxmlFileEnd(\%arxmlContext_h, 'NvM_Cfg_SWCD.arxml', $dirDestination_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates the report file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) NvMCommon configuration [IN]
# $_[4]: Reference to (already prepared) NvMBlockDescriptor information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateReport
{
	# Store supplied information
	my $nameAction_s     = $_[0];
	my $dirSource_s      = $_[1];
	my $dirDestination_s = $_[2];
	my $ecucCommon_ph    = $_[3];
	my $ecucBlockDescriptors_ph = $_[4];

	# Load the template file
    my $nameTemplateFile_s = 'NvM_Report.rt';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('NvM', $dirSource_s . $nameTemplateFile_s);

	# Fill out the common parameters
	foreach my $ecucParam_s (sort(keys(%{$ecucCommon_ph})))
	{
		$contentsGenFile_s =~ s/<\/$ecucParam_s\/>/$ecucCommon_ph->{$ecucParam_s}/;
	}

	# Generate a report section on every block
	my $codeBlockReport_s = '';
	foreach my $nameBlock_s (sort(keys(%{$ecucBlockDescriptors_ph->{'ByName'}})))
	{
		$codeBlockReport_s .= <<BLOCK_TEMPLATE;
************************************************************************************************************************
* Blockname:	</NVMBLOCKDESCRIPTOR__KEY/>
*
* NvMBlockCrcType (NVM476_Conf):                </NvMBlockCrcType/>
* NvMBlockJobPriority (NVM477_Conf):            </NvMBlockJobPriority/>
* NvMBlockManagementType (NVM062_Conf):         </NvMBlockManagementType/>
* NvMBlockUseCrc (NVM036_Conf):                 </NvMBlockUseCrc/>
* NvMBlockUseSyncMechanism (NVM519_Conf):       </NvMBlockUseSyncMechanism/>
* NvMBlockWriteProt (NVM033_Conf):              </NvMBlockWriteProt/>
* NvMCalcRamBlockCrc (NVM119_Conf):             </NvMCalcRamBlockCrc/>
* NvMInitBlockCallback (NVM116_Conf):           </NvMInitBlockCallback/>
* NvMMaxNumOfReadRetries (NVM533_Conf):         </NvMMaxNumOfReadRetries/>
* NvMMaxNumOfWriteRetries (NVM499_Conf):        </NvMMaxNumOfWriteRetries/>
* NvMNvBlockLength (NVM479_Conf):               </NvMNvBlockLength/> Bytes
* NvMNvBlockNum (NVM480_Conf):                  </NvMNvBlockNum/>
* NvMNvramBlockIdentifier (NVM481_Conf):        </NvMNvramBlockIdentifier/>
* NvMNvramDeviceId (NVM035_Conf):               </NvMNvramDeviceId/>
* NvMRamBlockDataAddress (NVM482_Conf):         </NvMRamBlockDataAddress/>
* NvMRbBlockPersistentId (RB add-on):           </NvMRbBlockPersistentId/>
* NvMRbGenRteAdminPort (RB add-on):             </NvMRbGenRteAdminPort/>
* NvMRbGenRteServicePort (RB add-on):           </NvMRbGenRteServicePort/>
* NvMRbResistantToLayoutRemoval (RB add-on):    </NvMRbResistantToLayoutRemoval/>
* NvMRbSelectBlockForFirstInitAll (RB add-on):  </NvMRbSelectBlockForFirstInitAll/>
* NvMReadRamBlockFromNvCallback (NVM521_Conf):  </NvMReadRamBlockFromNvCallback/>
* NvMResistantToChangedSw (NVM483_Conf):        </NvMResistantToChangedSw/>
* NvMRomBlockDataAddress (NVM484_Conf):         </NvMRomBlockDataAddress/>
* NvMRomBlockNum (NVM485_Conf):                 </NvMRomBlockNum/>
* NvMSelectBlockForReadAll (NVM117_Conf):       </NvMSelectBlockForReadAll/>
* NvMSelectBlockForWriteAll (NVM549_Conf):      </NvMSelectBlockForWriteAll/>
* NvMSingleBlockCallback (NVM506_Conf):         </NvMSingleBlockCallback/>
* NvMStaticBlockIDCheck (NVM532_Conf):          </NvMStaticBlockIDCheck/>
* NvMWriteBlockOnce (NVM072_Conf):              </NvMWriteBlockOnce/>
* NvMWriteRamBlockToNvCallback (NVM520_Conf):   </NvMWriteRamBlockToNvCallback/>
* NvMWriteVerification (NVM534_Conf):           </NvMWriteVerification/>
* NvMWriteVerificationDataSize (NVM538_Conf):   </NvMWriteVerificationDataSize/>
************************************************************************************************************************"

BLOCK_TEMPLATE
		$codeBlockReport_s =~ s/<\/NVMBLOCKDESCRIPTOR__KEY\/>/$nameBlock_s/;
		foreach my $ecucParam_s (sort(keys(%{$ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}})))
		{
			my $value_s = $ecucBlockDescriptors_ph->{'ByName'}->{$nameBlock_s}->{$ecucParam_s};
			$codeBlockReport_s =~ s/<\/$ecucParam_s\/>/$value_s/;
		}
	}
	$contentsGenFile_s =~ s/<\/BLOCK_PROPERTIES\/>/$codeBlockReport_s/;

	# Write the filled out template to the output file
	my $nameGenFile_s = "NvM_Report.txt";
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
    1;
}
