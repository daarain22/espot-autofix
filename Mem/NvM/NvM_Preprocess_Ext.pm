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
# $Name______:NvM_Preprocess_Ext$
# $Variant___:AR40.6.0.0$
# $Revision__:0$
#**********************************************************************************************************************
#</BASDKey>

package NvM_Preprocess_Ext;
use strict;
use conf_process;
# use Data::Dumper;

#**********************************************************************************************************************
# Preprocessing methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GetCommon: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetCommon
{
	# Store supplied information
	my $nameAction_s = $_[0];
	my $ecuc_ph      = $_[1];

	# Get the ECUC values
	# TASK TRACE [NVM539_Conf] Check existence of NvM configuration
	if (!defined($ecuc_ph))
	{
        conf_process::Exit("ERROR ($nameAction_s): No NvM ECU configuration values found!");
	}

	# Get common information from ECUC values
	# TASK TRACE [NVM028_Conf] Check existence of NvMCommon section
	my $ecucCommon_ph = $ecuc_ph->{'NvMCommon'};
	if (!defined($ecucCommon_ph))
	{
		conf_process::Exit("ERROR ($nameAction_s): No NvMCommon section found in ECU configuration parameters!");
	}

	# Extract the actual parameter values (incl. default handling and validation)
	my %result_h;
	# TASK TRACE [NVM491_Conf] Extract NvMApiConfigClass
	# TASK TRACE [NVM149] Currently, only API class 3 is supported
	GetEcucValueEnumeration	($ecucCommon_ph, $nameAction_s, 'NvMApiConfigClass',			        \%result_h, 1, ['NVM_API_CONFIG_CLASS_3']);
	# TASK TRACE [NVM492_Conf] Extract NvMCompiledConfigId
	GetEcucValueInteger ($ecucCommon_ph, $nameAction_s, 'NvMCompiledConfigId',                      \%result_h, 1, 0, 65535);
	# TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2803] Extract NvMBswMMultiBlockJobStatusInformation
	GetEcucValueBoolean     ($ecucCommon_ph, $nameAction_s, 'NvMBswMMultiBlockJobStatusInformation',\%result_h, 0, 0, 1, 0);
	# TASK TRACE [NVM493_Conf] Extract NvMCrcNumOfBytes
	GetEcucValueInteger		($ecucCommon_ph, $nameAction_s, 'NvMCrcNumOfBytes',				        \%result_h, 1, 1, 65535);
	# TASK TRACE [NVM495_Conf] Extract NvMDevErrorDetect
	# TASK TRACE [NVM597] NvMDevErrorDetect is a switch to activate or deactivate the detection of development errors
	GetEcucValueBoolean		($ecucCommon_ph, $nameAction_s, 'NvMDevErrorDetect',			        \%result_h, 1, 0, 1);
	# TASK TRACE [NVM496_Conf] Extract NvMDrvModeSwitch
	GetEcucValueBoolean		($ecucCommon_ph, $nameAction_s, 'NvMDrvModeSwitch',				        \%result_h, 1, 0, 0);
	# TASK TRACE [NVM497_Conf] Extract NvMDynamicConfiguration
	GetEcucValueBoolean		($ecucCommon_ph, $nameAction_s, 'NvMDynamicConfiguration',		        \%result_h, 1, 0, 1);
	# TASK TRACE [NVM498_Conf] Extract NvMJobPrioritization
	GetEcucValueBoolean		($ecucCommon_ph, $nameAction_s, 'NvMJobPrioritization',			        \%result_h, 1, 0, 1);
	# TASK TRACE [NVM540_Conf] Extract NvMMainFunctionCycleTime
	GetEcucValueFloat		($ecucCommon_ph, $nameAction_s, 'NvMMainFunctionCycleTime',		        \%result_h, 1, 0.0, 1.0);
	# TASK TRACE [NVM500_Conf] Extract NvMMultiBlockCallback
	GetEcucValueFunctionName($ecucCommon_ph, $nameAction_s, 'NvMMultiBlockCallback',		        \%result_h, 0);
	# TASK TRACE [NVM501_Conf] Extract NvMPollingMode
	GetEcucValueBoolean		($ecucCommon_ph, $nameAction_s, 'NvMPollingMode',                       \%result_h, 1, 1, 1);
	# TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2746] Extract NvMRbGenArxmlVersion
	GetEcucValueEnumeration	($ecucCommon_ph, $nameAction_s, 'NvMRbGenArxmlVersion',			        \%result_h, 0, ['NVM_GEN_ARXML_VERSION_402'], 'NVM_GEN_ARXML_VERSION_402');
	# TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2893] Extract NvMRbInitAtLayoutChange
    GetEcucValueBoolean     ($ecucCommon_ph, $nameAction_s, 'NvMRbInitAtLayoutChange',              \%result_h, 0, 0, 1, 0);
	# TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2843] Extract NvMRbObserverCallback
	GetEcucValueFunctionName($ecucCommon_ph, $nameAction_s, 'NvMRbObserverCallback',				\%result_h, 0);
	# TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2786] Extract NvMRbRamInitCheck
	GetEcucValueEnumeration	($ecucCommon_ph, $nameAction_s, 'NvMRbRamInitCheck',			        \%result_h, 0, ['NVM_RB_RAM_INIT_CHECK_NONE', 'NVM_RB_RAM_INIT_CHECK_QUICK'], 'NVM_RB_RAM_INIT_CHECK_NONE');
	# TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2787] Extract NvMRbRemoveNonResistantBlocks
	GetEcucValueBoolean		($ecucCommon_ph, $nameAction_s, 'NvMRbRemoveNonResistantBlocks',        \%result_h, 0, 0, 1, 0);
	# TASK TRACE [NVM518_Conf] Extract NvMRepeatMirrorOperations
	GetEcucValueInteger     ($ecucCommon_ph, $nameAction_s, 'NvMRepeatMirrorOperations',            \%result_h, 0, 0, 7, 0);
	# TASK TRACE [NVM502_Conf] Extract NvMSetRamBlockStatusApi
	GetEcucValueBoolean		($ecucCommon_ph, $nameAction_s, 'NvMSetRamBlockStatusApi',		        \%result_h, 1, 1, 1);
	# TASK TRACE [NVM503_Conf] Extract NvMSizeImmediateJobQueue
	GetEcucValueInteger		($ecucCommon_ph, $nameAction_s, 'NvMSizeImmediateJobQueue',		        \%result_h, 0, 1, 255, 1);
	# TASK TRACE [NVM504_Conf] Extract NvMSizeStandardJobQueue
	GetEcucValueInteger		($ecucCommon_ph, $nameAction_s, 'NvMSizeStandardJobQueue',		        \%result_h, 1, 1, 255);
	# TASK TRACE [NVM505_Conf] Extract NvMVersionInfoApi
	GetEcucValueBoolean		($ecucCommon_ph, $nameAction_s, 'NvMVersionInfoApi',			        \%result_h, 1, 0, 1);

    # Additional inter-parameter validations
    if ($result_h{'NvMRbRemoveNonResistantBlocks'} && !($result_h{'NvMDynamicConfiguration'}))
    {
        # TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2787] Allow enhanced dynamic configuration only if dynamic configuration is enabled at all
        conf_process::Exit("ERROR ($nameAction_s): Enhanced dynamic configuration feature is only available if dynamic configuration is enabled!");
    }

    # TASK TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2885] The config ID is used to detect a block layout change if NvMRbInitAtLayoutChange is set to "true" even when dynamic configuration is not active.
    my $Prv_isConfigIdNeeded_s = $result_h{'NvMRbInitAtLayoutChange'} || $result_h{'NvMDynamicConfiguration'};
    # Add Prv_isConfigIdNeeded_s to the result hash
    $result_h{'Prv_isConfigIdNeeded'} = $Prv_isConfigIdNeeded_s;

	# Return result
	return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetBlockDescriptors: Checks the validity of the block descriptors and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to the (preprocessed) common configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetBlockDescriptors
{
	# Store supplied information
	my $nameAction_s  = $_[0];
	my $ecuc_ph       = $_[1];
	my $ecucCommon_ph = $_[2];

	# Get the ECUC values
	# TASK TRACE [NVM539_Conf] Check existence of NvM configuration
	if (!defined($ecuc_ph))
	{
        conf_process::Exit("ERROR ($nameAction_s): No NvM ECU configuration values found!");
	}

	# Get block descriptors from ECUC values
	# TASK TRACE [NVM061_Conf] Check existence of NvMBlockDescriptor section
	my $ecucBlockDescriptor_pa = $ecuc_ph->{'NvMBlockDescriptor'};
	if (!defined($ecucBlockDescriptor_pa))
	{
		conf_process::Exit("ERROR ($nameAction_s): No NvMBlockDescriptor section found in ECU configuration parameters!");
	}

	# Loop over all configured blocks
	my %result_h;
	foreach my $ecucBlockDescriptor_ph (@{$ecucBlockDescriptor_pa})
	{
		# Extend the action name with block information for better error reporting
		my $nameBlock_s = ${$ecucBlockDescriptor_ph}{'NvMBlockDescriptor__KEY'}{'content'};
		my $nameActionWithBlock_s = $nameAction_s . " (Block: $nameBlock_s)";

        # ---------------------------------------------------------------------------
		# Extract the actual parameter values (incl. default handling and validation)
        # ---------------------------------------------------------------------------

		# TASK TRACE [NVM476_Conf] Extract NvMBlockCrcType
		GetEcucValueEnumeration	($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMBlockCrcType',				\%{$result_h{'ByName'}{$nameBlock_s}}, 0, ['NVM_CRC16'], 'NVM_CRC16');
		# TASK TRACE [NVM477_Conf] Extract NvMBlockJobPriority
		GetEcucValueInteger		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMBlockJobPriority',			\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 0, 1);
        # TASK TRACE [NVM379]: Immediate priority blocks are not supported when  priority based job processing is disabled
		my $blockPriority_s = $result_h{'ByName'}{$nameBlock_s}{'NvMBlockJobPriority'};
        if (!($ecucCommon_ph->{'NvMJobPrioritization'}) && ($blockPriority_s == 0))
        {
            conf_process::Exit("ERROR ($nameActionWithBlock_s): If priority based job processing is disabled, NvM blocks could only have standard priority: 1..255");
        }
		# TASK TRACE [NVM062_Conf] Extract NvMBlockManagementType
		# TASK TRACE [NVM137] NvM supports the block types NVM_BLOCK_NATIVE, NVM_BLOCK_REDUNDANT and NVM_BLOCK_DATASET.
		GetEcucValueEnumeration	($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMBlockManagementType',			\%{$result_h{'ByName'}{$nameBlock_s}}, 1, ['NVM_BLOCK_NATIVE', 'NVM_BLOCK_REDUNDANT', 'NVM_BLOCK_DATASET']);
		# TASK TRACE [NVM036_Conf] Extract NvMBlockUseCrc
		GetEcucValueBoolean		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMBlockUseCrc',					\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 1, 1);
		# TASK TRACE [NVM519_Conf] Extract NvMBlockUseSyncMechanism
		GetEcucValueBoolean		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMBlockUseSyncMechanism',		\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 0, 1);
		# TASK TRACE [NVM033_Conf] Extract NvMBlockWriteProt
		GetEcucValueBoolean		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMBlockWriteProt',				\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 0, 1);
		# TASK TRACE [NVM119_Conf] Extract NvMCalcRamBlockCrc
		GetEcucValueBoolean		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMCalcRamBlockCrc',				\%{$result_h{'ByName'}{$nameBlock_s}}, 0, 0, 0);
		# TASK TRACE [NVM116_Conf] Extract NvMInitBlockCallback
		GetEcucValueFunctionName($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMInitBlockCallback',			\%{$result_h{'ByName'}{$nameBlock_s}}, 0);
		# TASK TRACE [NVM533_Conf] Extract NvMMaxNumOfReadRetries
		GetEcucValueInteger		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMMaxNumOfReadRetries',			\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 0, 0);
		# TASK TRACE [NVM499_Conf] Extract NvMMaxNumOfWriteRetries
		GetEcucValueInteger		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMMaxNumOfWriteRetries',		\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 0, 0);
		# NvMNvBlockBaseNumber is not used
		# TASK TRACE [NVM479_Conf] Extract NvMNvBlockLength
		GetEcucValueInteger		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMNvBlockLength',				\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 1, 65535);
		# TASK TRACE [NVM000] Native blocks have only a single NV block
		# TASK TRACE [NVM480_Conf] Extract NvMNvBlockNum
		GetEcucValueInteger		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMNvBlockNum',					\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 1, 255);
		# TASK TRACE [NVM481_Conf] Extract NvMNvramBlockIdentifier
		if (defined($ecucBlockDescriptor_ph->{'NvMNvramBlockIdentifier'}->{'content'}))
		{
			# If a block ID has been defined in configuration, take it and validate it against the allowed range
			GetEcucValueInteger	($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMNvramBlockIdentifier',		\%{$result_h{'ByName'}{$nameBlock_s}}, 0, 2, 65534);
		}
		else
		{
			# If no block ID has been defined in configuration, store a special value internally
			# to trigger automatic ID generation (see below)
			$result_h{'ByName'}{$nameBlock_s}{'NvMNvramBlockIdentifier'} = -1;
		}
		# TASK TRACE [NVM035_Conf] Extract NvMNvramDeviceId
		GetEcucValueInteger		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMNvramDeviceId',				\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 0, 254);
		# TASK TRACE [NVM482_Conf] Extract NvMRamBlockDataAddress
		GetEcucValueAddress		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMRamBlockDataAddress',			\%{$result_h{'ByName'}{$nameBlock_s}}, 0);
		# TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2749] Extract NvMRbBlockPersistentId
		if (defined($ecucBlockDescriptor_ph->{'NvMRbBlockPersistentId'}->{'content'}))
		{
			# If a persistent ID has been defined in configuration, take it and validate it against the allowed range
			GetEcucValueInteger	($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMRbBlockPersistentId',			\%{$result_h{'ByName'}{$nameBlock_s}}, 0, 1, 65534);
		}
		else
		{
			# If no persistent ID has been defined in configuration, store a special value internally
			# to trigger automatic ID generation (see below)
			$result_h{'ByName'}{$nameBlock_s}{'NvMRbBlockPersistentId'} = -1;
		}
        # TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2747] Extract NvMRbGenRteAdminPort
        GetEcucValueBoolean     ($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMRbGenRteAdminPort',           \%{$result_h{'ByName'}{$nameBlock_s}}, 0, 0, 1, 0);
        # TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2748] Extract NvMRbGenRteServicePort
        GetEcucValueBoolean     ($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMRbGenRteServicePort',         \%{$result_h{'ByName'}{$nameBlock_s}}, 0, 0, 1, 1);
        # TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2881] Extract NvMRbInitBlockAtLayoutChange
        GetEcucValueBoolean     ($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMRbInitBlockAtLayoutChange',   \%{$result_h{'ByName'}{$nameBlock_s}}, 0, 0, 1, 0);
        # TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2783] Extract NvMRbResistantToLayoutRemoval
        GetEcucValueBoolean     ($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMRbResistantToLayoutRemoval',  \%{$result_h{'ByName'}{$nameBlock_s}}, 0, 0, 1, 0);
        # TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2828] Extract NvMRbSelectBlockForFirstInitAll
        GetEcucValueBoolean     ($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMRbSelectBlockForFirstInitAll',\%{$result_h{'ByName'}{$nameBlock_s}}, 0, 0, 1, 0);
		# TASK TRACE [NVM521_Conf] Extract NvMReadRamBlockFromNvCallback
		GetEcucValueFunctionName($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMReadRamBlockFromNvCallback',	\%{$result_h{'ByName'}{$nameBlock_s}}, 0);
		# TASK TRACE [NVM483_Conf] Extract NvMResistantToChangedSw
		GetEcucValueBoolean		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMResistantToChangedSw',		\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 0, 1);
		# TASK TRACE [NVM484_Conf] Extract NvMRomBlockDataAddress
		GetEcucValueAddress		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMRomBlockDataAddress',			\%{$result_h{'ByName'}{$nameBlock_s}}, 0);
		# TASK TRACE [NVM485_Conf] Extract NvMRomBlockNum
		GetEcucValueInteger		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMRomBlockNum',					\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 0, 254);
		# TASK TRACE [NVM117_Conf] Extract NvMSelectBlockForReadAll
		GetEcucValueBoolean		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMSelectBlockForReadAll',		\%{$result_h{'ByName'}{$nameBlock_s}}, 0, 0, 1);
		# TASK TRACE [NVM549_Conf] Extract NvMSelectBlockForWriteAll
		GetEcucValueBoolean		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMSelectBlockForWriteAll',		\%{$result_h{'ByName'}{$nameBlock_s}}, 0, 0, 1);
		# TASK TRACE [NVM506_Conf] Extract NvMSingleBlockCallback
		GetEcucValueFunctionName($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMSingleBlockCallback',			\%{$result_h{'ByName'}{$nameBlock_s}}, 0);
		# TASK TRACE [NVM532_Conf] Extract NvMStaticBlockIDCheck
		GetEcucValueBoolean		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMStaticBlockIDCheck',			\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 0, 0);
		# TASK TRACE [NVM072_Conf] Extract NvMWriteBlockOnce
		GetEcucValueBoolean		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMWriteBlockOnce',				\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 0, 1);
		# TASK TRACE [NVM520_Conf] Extract NvMWriteRamBlockToNvCallback
		GetEcucValueFunctionName($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMWriteRamBlockToNvCallback',	\%{$result_h{'ByName'}{$nameBlock_s}}, 0);
		# TASK TRACE [NVM534_Conf] Extract NvMWriteVerification
		GetEcucValueBoolean		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMWriteVerification',			\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 0, 0);
		# TASK TRACE [NVM538_Conf] Extract NvMWriteVerificationDataSize
		GetEcucValueInteger		($ecucBlockDescriptor_ph, $nameActionWithBlock_s, 'NvMWriteVerificationDataSize',	\%{$result_h{'ByName'}{$nameBlock_s}}, 1, 0, 65535);

        # --------------------------------------
		# Additional inter-parameter validations
		# --------------------------------------

        # Ensure that immediate priority blocks are not selected for multi-block operations
        # (it is OK, however, to select such blocks for first initialization because this typically does not interfere with immediate write requests)
        if (($blockPriority_s == 0) && (($result_h{'ByName'}{$nameBlock_s}{'NvMSelectBlockForReadAll'}) || ($result_h{'ByName'}{$nameBlock_s}{'NvMSelectBlockForWriteAll'})))
        {
            conf_process::Exit("ERROR ($nameActionWithBlock_s): Immediate priority blocks shall participate neither in multi-block-read nor in multi-block-write operations!");
        }

        # TASK TRACE [NVM245] Ensure that dataset blocks are not selected for ReadAll
        if (($result_h{'ByName'}{$nameBlock_s}{'NvMBlockManagementType'} eq 'NVM_BLOCK_DATASET') && ($result_h{'ByName'}{$nameBlock_s}{'NvMSelectBlockForReadAll'}))
        {
            conf_process::Exit("ERROR ($nameActionWithBlock_s): Dataset blocks cannot be selected for NvM_ReadAll!");
        }

        # Validate number of NV and ROM blocks and the existence of a ROM block pointer
		my $managementType_s = $result_h{'ByName'}{$nameBlock_s}{'NvMBlockManagementType'};
		my $numNvBlocks_s = $result_h{'ByName'}{$nameBlock_s}{'NvMNvBlockNum'};
		my $numRomBlocks_s = $result_h{'ByName'}{$nameBlock_s}{'NvMRomBlockNum'};
		my $numTotalBlocks_s = $numNvBlocks_s + $numRomBlocks_s;
		if (($managementType_s eq 'NVM_BLOCK_NATIVE') && ($numNvBlocks_s != 1))
		{
		    # TASK TRACE [NVM480_Conf] Check that a native block has 1 Nv block
		    # TASK TRACE [NVM557] Check that a native block has 1 Nv block
		    conf_process::Exit("ERROR ($nameActionWithBlock_s): The number of configured NV blocks for this configured native block is not equal to 1!");
		}
		elsif (($managementType_s eq 'NVM_BLOCK_REDUNDANT') && ($numNvBlocks_s != 2))
        {
            # TASK TRACE [NVM480_Conf] Check that a redundant block has 2 Nv blocks
            # TASK TRACE [NVM558] Check that a redundant block has 2 Nv blocks
            conf_process::Exit("ERROR ($nameActionWithBlock_s): The number of configured NV blocks for this configured redundant block is not equal to 2!");
        }
        if ((($managementType_s eq 'NVM_BLOCK_NATIVE') || ($managementType_s eq 'NVM_BLOCK_REDUNDANT')) && ($numRomBlocks_s > 1))
        {
            # TASK TRACE [NVM485_Conf] Check that the number of ROM blocks is <=1
            conf_process::Exit("ERROR ($nameActionWithBlock_s): The number of configured ROM blocks for this configured block of type $managementType_s is bigger than 1!");
        }
		if (($numTotalBlocks_s < 1) || ($numTotalBlocks_s > 255))
		{
			# TASK TRACE [NVM444] (NvMNvBlockNum + NvMRomBlockNum) must be within (1..255) range
			conf_process::Exit("ERROR ($nameActionWithBlock_s): The total number of (NV + ROM) blocks which has been configured for this block ($numNvBlocks_s + $numRomBlocks_s = $numTotalBlocks_s) is not within the range of 1..255!");
		}
		if ($numRomBlocks_s > 0)
		{
			# TASK TRACE [NVM484_Conf] Check that a rom block data address is provided if rom blocks have been configured
			if ($result_h{'ByName'}{$nameBlock_s}{'NvMRomBlockDataAddress'} eq 'NULL_PTR')
			{
				conf_process::Exit("ERROR ($nameActionWithBlock_s): This block has been configured to have $numRomBlocks_s ROM block(s) but no ROM block data address has been configured!");
			}
		}
		else
		{
			# TASK TRACE [NVM484_Conf] Check that no rom block data address is provided if no rom blocks have been configured
			if ($result_h{'ByName'}{$nameBlock_s}{'NvMRomBlockDataAddress'} ne 'NULL_PTR')
			{
				conf_process::Exit("ERROR ($nameActionWithBlock_s): This block has been configured to have no ROM blocks but a ROM block data address has been configured!");
			}
		}

		# TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2883] Validate whether the block is allowed to be initialized in case of a layout change
		if ($result_h{'ByName'}{$nameBlock_s}{'NvMRbInitBlockAtLayoutChange'})
		{
		    if (!$ecucCommon_ph->{'NvMRbInitAtLayoutChange'})
		    {
		        conf_process::Exit("ERROR ($nameActionWithBlock_s): If block initialization is not active via the common configuration parameter NvMRbInitAtLayoutChange, the block cannot be configured to be initialized in case of a layout change!");
		    }
		    if ($result_h{'ByName'}{$nameBlock_s}{'NvMBlockManagementType'} eq 'NVM_BLOCK_DATASET')
		    {
		        conf_process::Exit("ERROR ($nameActionWithBlock_s): A block of type DATASET cannot be configured to be initialized in case of a layout change!");
		    }
		    if ($blockPriority_s == 0)
		    {
		        conf_process::Exit("ERROR ($nameActionWithBlock_s): A block configured with immediate priority cannot be configured to be initialized in case of a layout change!");
		    }
		    if (($result_h{'ByName'}{$nameBlock_s}{'NvMInitBlockCallback'} eq 'NULL_PTR') && ($result_h{'ByName'}{$nameBlock_s}{'NvMRomBlockDataAddress'} eq 'NULL_PTR'))
		    {
		        conf_process::Exit("ERROR ($nameActionWithBlock_s): A block having no ROM block and no initialization callback cannot be configured to be initialized in case of a layout change!");
		    }
		    if (($result_h{'ByName'}{$nameBlock_s}{'NvMRamBlockDataAddress'} eq 'NULL_PTR') && (!($result_h{'ByName'}{$nameBlock_s}{'NvMBlockUseSyncMechanism'})))
		    {
		        conf_process::Exit("ERROR ($nameActionWithBlock_s): A block which has no RAM block and which is not configured with explicit synchronization cannot be configured to be initialized in case of a layout change!");
		    }
		    if (!$result_h{'ByName'}{$nameBlock_s}{'NvMSelectBlockForReadAll'})
		    {
		        conf_process::Exit("ERROR ($nameActionWithBlock_s): A block not configured for ReadAll cannot be configured to be initialized in case of a layout change!");
		    }
		    if (($ecucCommon_ph->{'NvMDynamicConfiguration'}) && (!($result_h{'ByName'}{$nameBlock_s}{'NvMResistantToChangedSw'})))
            {
                conf_process::Exit("ERROR ($nameActionWithBlock_s): If dynamic configuration is active, a non-resistant-to-changed-SW block cannot be configured to be initialized in case of a layout change!");
            }
		}

		# TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2831] Validate whether the block is allowed to participate in FirstInitAll:
        # A block
        #   - which is not of type DATASET [NOTE: A block of type DATASET will be invalidated if configured for FirstInitAll],
        #   - which has a recovery data source (i.e ROM or InitBlockCallback). [NOTE: A block not having a recovery data source will be invalidated if configured for FirstInitAll], and
        #   - with no permanent RAM block and no explicit Sync
        # cannot be selected for FirstInitAll
        if ($result_h{'ByName'}{$nameBlock_s}{'NvMRbSelectBlockForFirstInitAll'} &&
            ($result_h{'ByName'}{$nameBlock_s}{'NvMBlockManagementType'} ne 'NVM_BLOCK_DATASET') &&
            ($result_h{'ByName'}{$nameBlock_s}{'NvMRomBlockDataAddress'} || $result_h{'ByName'}{$nameBlock_s}{'NvMInitBlockCallback'}) &&
            (($result_h{'ByName'}{$nameBlock_s}{'NvMRamBlockDataAddress'} eq 'NULL_PTR') && (!($result_h{'ByName'}{$nameBlock_s}{'NvMBlockUseSyncMechanism'}))))
        {
            my $errorMsg_s = "\n" . 'The NvM block ' . $nameBlock_s . ':'
                            ."\n" . '    - is not of type DATASET and'
                            ."\n" . '    - has a ROM block or an InitBlockCallback.'
                            ."\n" . 'It can not be selected for NvM_Rb_FirstInitAll because it is not configured with a permanent RAM block or with explicit synchronization!';
            conf_process::Exit("ERROR ($nameActionWithBlock_s): $errorMsg_s");
        }

        # Validate whether the block is allowed to participate in ReadAll, WriteAll, or FirstInitAll
        if (($result_h{'ByName'}{$nameBlock_s}{'NvMRamBlockDataAddress'} eq 'NULL_PTR') && (!($result_h{'ByName'}{$nameBlock_s}{'NvMBlockUseSyncMechanism'})))
        {
            # TASK TRACE [NVM117_Conf] Allow selection for read all only if permanent RAM block is configured
            if ($result_h{'ByName'}{$nameBlock_s}{'NvMSelectBlockForReadAll'})
            {
                conf_process::Exit("ERROR ($nameActionWithBlock_s): A block without a permanent RAM block and which doesn't use explicit synchronization cannot be selected for NvM_ReadAll!");
            }
            # TASK TRACE [NVM549_Conf] Allow selection for write all only if permanent RAM block is configured
            if ($result_h{'ByName'}{$nameBlock_s}{'NvMSelectBlockForWriteAll'})
            {
                conf_process::Exit("ERROR ($nameActionWithBlock_s): A block without a permanent RAM block and which doesn't use explicit synchronization cannot be selected for NvM_WriteAll!");
            }
        }

        # Do validations related to explicit synchronization and permanent RAM block pointer
		if (!($result_h{'ByName'}{$nameBlock_s}{'NvMBlockUseSyncMechanism'}))
		{
			# TASK TRACE [NVM521_Conf] Check that NvMReadRamBlockFromNvCallback is not provided if explicit sync is disabled
			if ($result_h{'ByName'}{$nameBlock_s}{'NvMReadRamBlockFromNvCallback'} ne 'NULL_PTR')
			{
				conf_process::Exit("ERROR ($nameActionWithBlock_s): This block has been configured to not use explicit synchronization but a read callback has been configured!");
			}
			# TASK TRACE [NVM520_Conf] Check that NvMWriteRamBlockToNvCallback is not provided if explicit sync is disabled
			if ($result_h{'ByName'}{$nameBlock_s}{'NvMWriteRamBlockToNvCallback'} ne 'NULL_PTR')
			{
				conf_process::Exit("ERROR ($nameActionWithBlock_s): This block has been configured to not use explicit synchronization but a write callback has been configured!");
			}
		}
		else
		{
		    if ($result_h{'ByName'}{$nameBlock_s}{'NvMRamBlockDataAddress'} ne 'NULL_PTR')
		    {
		        conf_process::Exit("ERROR ($nameActionWithBlock_s): A block selected for explicit synchronization is not allowed to have a permanent RAM block!");
		    }
		    # TASK TRACE [NVM521_Conf] Check that NvMReadRamBlockFromNvCallback is provided if explicit sync is enabled
            if ($result_h{'ByName'}{$nameBlock_s}{'NvMReadRamBlockFromNvCallback'} eq 'NULL_PTR')
            {
                conf_process::Exit("ERROR ($nameActionWithBlock_s): This block has been configured to use explicit synchronization but no read callback has been configured!");
            }
            # TASK TRACE [NVM520_Conf] Check that NvMWriteRamBlockToNvCallback is provided if explicit sync is enabled
            if ($result_h{'ByName'}{$nameBlock_s}{'NvMWriteRamBlockToNvCallback'} eq 'NULL_PTR')
            {
                conf_process::Exit("ERROR ($nameActionWithBlock_s): This block has been configured to use explicit synchronization but no write callback has been configured!");
            }

		}

        # Do special validations if the block is configured as being a resistant-to-layout-removal block
        if ($result_h{'ByName'}{$nameBlock_s}{'NvMRbResistantToLayoutRemoval'})
        {
            # TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2788] Don't allow resistant-to-layout-removal blocks to be non-resistant-to-changed-SW if dynamic configuration is active
            if ( ($ecucCommon_ph->{'NvMDynamicConfiguration'}) && (!($result_h{'ByName'}{$nameBlock_s}{'NvMResistantToChangedSw'})) )
            {
                conf_process::Exit("ERROR ($nameActionWithBlock_s): If dynamic configuration is active, then resistant-to-layout-removal blocks must be resistant-to-changed-SW!");
            }
        }

        # Do special validations if the write once feature is enabled
		if ($result_h{'ByName'}{$nameBlock_s}{'NvMWriteBlockOnce'})
		{
			# TASK TRACE [NVM724] NvMBlockUseCrc shall be true and NvMBlockWriteProt shall be false if NvMWriteBlockOnce is true
			if (!($result_h{'ByName'}{$nameBlock_s}{'NvMBlockUseCrc'}) || $result_h{'ByName'}{$nameBlock_s}{'NvMBlockWriteProt'})
			{
				conf_process::Exit("ERROR ($nameActionWithBlock_s): CRC usage must be enabled and write protection must be disabled for write once blocks!");
			}
		}

        # Validate parameters related to the RTE interface
        if ($result_h{'ByName'}{$nameBlock_s}{'NvMRbGenRteAdminPort'} && !($result_h{'ByName'}{$nameBlock_s}{'NvMRbGenRteServicePort'}))
        {
            # TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2747] Allow to have admin port generation enabled only if service port generation is also enabled
            conf_process::Exit("ERROR ($nameActionWithBlock_s): This block has RTE admin port generation enabled while service port generation is disabled; this combination is not allowed!");
        }
        if ($result_h{'ByName'}{$nameBlock_s}{'NvMRbGenRteServicePort'})
        {
            # TASK TRACE [rte_sws_1102] Client/server operation calls always take the form Rte_Call_<Port>_<Operation>
            if ($result_h{'ByName'}{$nameBlock_s}{'NvMInitBlockCallback'} ne 'NULL_PTR')
            {
                # TASK TRACE [NVM735] The client/server operation name of init block callbacks is "InitBlock"
                # The client/server port name is always "<BlockName>_Init" in our implementation
                my $callbackName_s = 'Rte_Call_' . $nameBlock_s . '_Init_InitBlock';
                if ($result_h{'ByName'}{$nameBlock_s}{'NvMInitBlockCallback'} ne $callbackName_s)
                {
                    conf_process::Exit("ERROR ($nameActionWithBlock_s): This block has RTE service port generation enabled and a NvMInitBlockCallback configured. The name of the NvMInitBlockCallback has to be equal to: \"$callbackName_s\"!");
                }
            }
            if ($result_h{'ByName'}{$nameBlock_s}{'NvMSingleBlockCallback'} ne 'NULL_PTR')
            {
                # TASK TRACE [NVM735] The client/server operation name of single block callbacks is "JobFinished"
                # The client/server port name is always "<BlockName>_Finished" in our implementation
                my $callbackName_s = 'Rte_Call_' . $nameBlock_s . '_Finished_JobFinished';
                if ($result_h{'ByName'}{$nameBlock_s}{'NvMSingleBlockCallback'} ne $callbackName_s)
                {
                    conf_process::Exit("ERROR ($nameActionWithBlock_s): This block has RTE service port generation enabled and a SingleBlockCallback configured. The name of the SingleBlockCallback has to be equal to: \"$callbackName_s\"!");
                }
            }
            if ($result_h{'ByName'}{$nameBlock_s}{'NvMBlockUseSyncMechanism'})
            {
                # TASK TRACE [NVM735] The client/server operation name of NvMReadRamBlockFromNvCallback callbacks is "ReadRamBlockFromNvmNvM"
                # The client/server port name is always "<BlockName>_Mirror" in our implementation
                my $callbackName_s = 'Rte_Call_' . $nameBlock_s . '_Mirror_ReadRamBlockFromNvmNvM';
                if ($result_h{'ByName'}{$nameBlock_s}{'NvMReadRamBlockFromNvCallback'} ne $callbackName_s)
                {
                    conf_process::Exit("ERROR ($nameActionWithBlock_s): This block has RTE service port generation enabled and a NvMReadRamBlockFromNvCallback configured. The name of the NvMReadRamBlockFromNvCallback has to be equal to: \"$callbackName_s\"!");
                }
                # TASK TRACE [NVM735] The client/server operation name of NvMWriteRamBlockToNvCallback callbacks is "WriteRamBlockToNvmNvM"
                # The client/server port name is always "<BlockName>_Mirror" in our implementation
                $callbackName_s = 'Rte_Call_' . $nameBlock_s . '_Mirror_WriteRamBlockToNvmNvM';
                if ($result_h{'ByName'}{$nameBlock_s}{'NvMWriteRamBlockToNvCallback'} ne $callbackName_s)
                {
                    conf_process::Exit("ERROR ($nameActionWithBlock_s): This block has RTE service port generation enabled and a NvMWriteRamBlockToNvCallback configured. The name of the NvMWriteRamBlockToNvCallback has to be equal to: \"$callbackName_s\"!");
                }
            }
        }
	}

	# TASK TRACE [BSW_SWS_AR4_0_R2_NVRAMManager-9637][RB_RS_Remark] Check that the number of block descriptors is not bigger than 65535
	if (scalar(@{$ecucBlockDescriptor_pa}) > 65535)
	{
	    conf_process::Exit("ERROR ($nameAction_s): The number of NvM block descriptors is bigger than 65535. NvM does not support more than 65535 NvM blocks!");
	}

	# In case dynamic configuration and InitAtLayoutChange are disabled, overwrite some configured settings of the config ID block
	# ------
    if (!$ecucCommon_ph->{'Prv_isConfigIdNeeded'})
    {
        $result_h{'ByName'}{'NvM_ConfigId'}{'NvMRamBlockDataAddress'}     = 'NULL_PTR';
        $result_h{'ByName'}{'NvM_ConfigId'}{'NvMSelectBlockForReadAll'}   = 0;
        $result_h{'ByName'}{'NvM_ConfigId'}{'NvMSelectBlockForWriteAll'}  = 0;
    }

	# Avoid an overflow of the number of persistent IDs
	my $PersisIdsNum_s = 0;
	foreach my $nameBlock_s (keys(%{$result_h{'ByName'}}))
	{
	    if (($nameBlock_s eq 'NvM_MultiBlock') || (($nameBlock_s eq 'NvM_ConfigId') && (!$ecucCommon_ph->{'Prv_isConfigIdNeeded'})))
	    {
	        # No persistent ID is generated for block #0 or for block #1 when dynamic config is disabled and init at layout change is disabled
	    }
	    elsif ('NVM_BLOCK_REDUNDANT' eq $result_h{'ByName'}{$nameBlock_s}{'NvMBlockManagementType'})
	    {
	        $PersisIdsNum_s += 1; # Only 1 persistent ID is generated for both NV blocks of a redundant NVRAM block
        }
        else
        {
            $PersisIdsNum_s += $result_h{'ByName'}{$nameBlock_s}{'NvMNvBlockNum'};
        }
	}
	if ($PersisIdsNum_s > 65534)
	{
	    conf_process::Exit("ERROR ($nameAction_s): The configured layout leads to an overflow of persistent IDs number. The number of NVRAM blocks or the number of NV blocks for dataset NVRAM blocks needs to be reduced!");
	}
	# Add the number of persistent IDs to the result hash
	$result_h{'PersisIdsNum'} = $PersisIdsNum_s;

 	# TASK TRACE [NVM442] Generate the NvMNvramBlockIdentifiers for all blocks
 	# TASK TRACE [NVM443] Don't modify any manually configured block IDs
 	# Start with collecting all already used (i.e. manually configured) block IDs
 	my @usedBlockIds_a = ();
	foreach my $nameBlock_s (sort(keys(%{$result_h{'ByName'}})))
	{
		my $idConfigured_s = $result_h{'ByName'}->{$nameBlock_s}->{'NvMNvramBlockIdentifier'};
		if ($idConfigured_s >= 0)
		{
			# This block's ID has been manually configured
			# -> if the current block is the multi block or the config id block, throw an error
			#    because these blocks must get special IDs which are not in the valid range of manually configured IDs
			if (($nameBlock_s eq 'NvM_MultiBlock') || ($nameBlock_s eq 'NvM_ConfigId'))
			{
				conf_process::Exit("ERROR ($nameAction_s): You must not manually configure the block ID for the block $nameBlock_s!");
			}

			# Check that this ID has not already been used by another block as well
			if (defined($usedBlockIds_a[$idConfigured_s]))
			{
				conf_process::Exit("ERROR ($nameAction_s): Same block ID $idConfigured_s is used by blocks $usedBlockIds_a[$idConfigured_s] and $nameBlock_s!");
			}
			$usedBlockIds_a[$idConfigured_s] = $nameBlock_s;
		}
		else
		{
			# This block's ID has not been manually configured
			# -> if the current block is the multi block or the config id block, set the special IDs for them
			if ($nameBlock_s eq 'NvM_MultiBlock')
			{
				$result_h{'ByName'}->{$nameBlock_s}->{'NvMNvramBlockIdentifier'} = 0;
				$usedBlockIds_a[0] = $nameBlock_s;
			}
			elsif ($nameBlock_s eq 'NvM_ConfigId')
			{
				$result_h{'ByName'}->{$nameBlock_s}->{'NvMNvramBlockIdentifier'} = 1;
				$usedBlockIds_a[1] = $nameBlock_s;
			}
			else
			{
				# We can't assign the next unused block ID already here because
				# this number could be used by another block which we have not seen in this loop yet
			}
		}
	}
	# Now we know all used block IDs, assign yet unused IDs to blocks without a manually configured ID
 	my $freeBlockId_s = -1;
	foreach my $nameBlock_s (sort(keys(%{$result_h{'ByName'}})))
	{
		my $idConfigured_s = $result_h{'ByName'}->{$nameBlock_s}->{'NvMNvramBlockIdentifier'};
		if ($idConfigured_s < 0)
		{
			# The current block still needs a block ID because it has not been manually configured
			# -> find the next free block ID
			do { $freeBlockId_s++; } while (defined($usedBlockIds_a[$freeBlockId_s]));

			# Assign this free block ID to the current block
			if (($freeBlockId_s >= 2) && ($freeBlockId_s <= 65534))
			{
				$result_h{'ByName'}->{$nameBlock_s}->{'NvMNvramBlockIdentifier'} = $freeBlockId_s;
				$usedBlockIds_a[$freeBlockId_s] = $nameBlock_s;
			}
			else
			{
				conf_process::Exit("ERROR ($nameAction_s): No valid unused block ID could be found for block $nameBlock_s!");
			}
		}
	}
 	# TASK TRACE [NVM475] Make sure that all block IDs are in sequential order, i.e. there must not be any gaps
 	foreach my $idBlock_s (@usedBlockIds_a)
 	{
 		if (!defined($idBlock_s))
 		{
			conf_process::Exit("ERROR ($nameAction_s): Block ID $idBlock_s has not been assigned to any block, there must not be any gaps in the sequence of block IDs!");
 		}
 	}

 	# Generate the persistent IDs
 	# Note: Like with block IDs, we don't modify any manually configured persistent IDs
 	my %usedPersistentIds_h;
	foreach my $nameBlock_s (sort(keys(%{$result_h{'ByName'}})))
	{
		if (($nameBlock_s eq 'NvM_MultiBlock') || (($nameBlock_s eq 'NvM_ConfigId') && (!$ecucCommon_ph->{'Prv_isConfigIdNeeded'})))
		{
			# No persistent ID is generated for block #0 or for block #1 when dynamic config and the initialization of blocks are disabled
		}
		else
		{
			my $idConfigured_s = $result_h{'ByName'}->{$nameBlock_s}->{'NvMRbBlockPersistentId'};
			if ($idConfigured_s >= 0)
			{
				# This block's persistent ID has been manually configured
				# -> check that this ID has not already been used by another block as well
				if (exists($usedPersistentIds_h{$idConfigured_s}))
				{
					conf_process::Exit("ERROR ($nameAction_s): Same persistent ID $idConfigured_s is used by blocks $usedPersistentIds_h{$idConfigured_s} and $nameBlock_s!");
				}
				$usedPersistentIds_h{$idConfigured_s} = $nameBlock_s;

				# TASK TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2845] Generate persistent IDs for the NV blocks of dataset NvM blocks
				#   - The NV block with dataset index 0 has the same persistent Id as the NvM block itself
				#   - Persistent IDs of the following NV blocks are created in an ascending order i.e.:
				#        (persistent ID of NV with index 1) = (persistent ID of NV block with index 0) + 1
				#        (persistent ID of NV with index 2) = (persistent ID of NV block with index 0) + 2
				#        ...
				if ($result_h{'ByName'}{$nameBlock_s}{'NvMBlockManagementType'} eq 'NVM_BLOCK_DATASET')
				{
				    my $numNvBlocks_s = $result_h{'ByName'}{$nameBlock_s}{'NvMNvBlockNum'};
				    foreach my $idx (1..($numNvBlocks_s - 1))
				    {
				        my $NvPersistentId_s = $idConfigured_s + $idx;
				        my $nameNvBlock_s = $nameBlock_s . '_NV_IDX_' . $idx;
				        if ($NvPersistentId_s > 65534)
                        {
                            conf_process::Exit("ERROR ($nameAction_s): The configured persistent ID of the dataset NVRAM block $nameBlock_s leads to an invalid persistent ID $NvPersistentId_s of its NV dataset $nameNvBlock_s!");
                        }
				        if (exists($usedPersistentIds_h{$NvPersistentId_s}))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): Same persistent ID $NvPersistentId_s is used by blocks $usedPersistentIds_h{$NvPersistentId_s} and $nameNvBlock_s!");
                        }
                        # Store the persistent ID of an NV dataset whose index >= 1 in a block specific hash: datasetPersistentIds_h
                        $result_h{'ByName'}{$nameBlock_s}{'datasetPersistentIds_h'}{$NvPersistentId_s} = $nameNvBlock_s;
                        $usedPersistentIds_h{$NvPersistentId_s} = $nameNvBlock_s;
                    }
				}
			}
			else
			{
				# Automatically generate a persistent ID and check that this ID has not been used by another block as well
				my $ecucBlockLength_s = $result_h{'ByName'}->{$nameBlock_s}->{'NvMNvBlockLength'};
				$idConfigured_s = (CRC16($nameBlock_s) ^ $ecucBlockLength_s) & 0xFFFF;
				if (($idConfigured_s == 0) || ($idConfigured_s == 0xFFFF))
				{
                	conf_process::Exit("ERROR ($nameAction_s): The current combination of name and length of block $nameBlock_s leads to an invalid persistent ID value $idConfigured_s!");
				}
				if (exists($usedPersistentIds_h{$idConfigured_s}))
				{
					conf_process::Exit("ERROR ($nameAction_s): Same persistent ID $idConfigured_s is used by blocks $usedPersistentIds_h{$idConfigured_s} and $nameBlock_s!");
				}
				$result_h{'ByName'}->{$nameBlock_s}->{'NvMRbBlockPersistentId'} = $idConfigured_s;
				$usedPersistentIds_h{$idConfigured_s} = $nameBlock_s;

				# TASK TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2845] Generate persistent IDs for the NV-blocks of dataset-NvM-blocks
                #   - The NV block with the index 0 has the same persistent Id of the NvM-block itself
                #   - Persistent IDs of the following NV blocks are created in an ascenduing order i.e.:
                #        (persistent ID of NV with index 1) = (persistent ID of NV block with index 0) + 1
                #        (persistent ID of NV with index 2) = (persistent ID of NV block with index 0) + 2
                #        ...
                if ($result_h{'ByName'}{$nameBlock_s}{'NvMBlockManagementType'} eq 'NVM_BLOCK_DATASET')
                {
                    my $numNvBlocks_s = $result_h{'ByName'}{$nameBlock_s}{'NvMNvBlockNum'};
                    foreach my $idx (1..($numNvBlocks_s - 1))
                    {
                        my $NvPersistentId_s = $idConfigured_s + $idx;
                        my $nameNvBlock_s = $nameBlock_s . '_NV_IDX_' . $idx;
                        if ($NvPersistentId_s > 65534)
                        {
                            conf_process::Exit("ERROR ($nameAction_s): The current combination of name and length of block $nameBlock_s leads to an invalid persistent ID $NvPersistentId_s of its NV dataset $nameNvBlock_s!");
                        }
                        if (exists($usedPersistentIds_h{$NvPersistentId_s}))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): Same persistent ID $NvPersistentId_s is used by $usedPersistentIds_h{$NvPersistentId_s} and $nameNvBlock_s!");
                        }
                        # Store the persistent ID of an NV dataset whose index >= 1 in a block specific hash: datasetPersistentIds_h
                        $result_h{'ByName'}{$nameBlock_s}{'datasetPersistentIds_h'}{$NvPersistentId_s} = $nameNvBlock_s;
                        $usedPersistentIds_h{$NvPersistentId_s} = $nameNvBlock_s;
                    }
                }
			}
		}
	}

	# Generate another sub hash sorted by block identifier
	$result_h{'ByNumber'} = [ sort {$result_h{'ByName'}{$a}{'NvMNvramBlockIdentifier'} <=> $result_h{'ByName'}{$b}{'NvMNvramBlockIdentifier'}} (keys(%{$result_h{'ByName'}})) ];

	# Print result_h
	# --------------
	# my $myDump = Dumper(\%result_h);
    # open FILE_HANDLE, ">C:\\Users\\AEA1FE\\Dev\\Mx18_Make\\Mem\\NvM\\scripts\\BlockDescriptors_h.txt";
    # print FILE_HANDLE $myDump;
    # close FILE_HANDLE;

	# Return result
	return %result_h;
}

#**********************************************************************************************************************
# Getters for lookup tables
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GetOperationsLookup: Returns a list of NvM operations and their properties (as a reference to an array)
#                      (this list is independent from the chosen ARXML version and is required in several
#                      sections of the ARXML output)
#
# Parameters:
# -
#----------------------------------------------------------------------------------------------------------------------

sub GetOperationsLookup
{
	my @dataOperations_a =
	(
   		{
   			'ShortName'   => 'CancelWriteAll',
			'Interface'   => '',
   			'Arguments'   => [],
   			'Errors'      => [],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 1,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => '',
   			'EntryName'   => 'NvM_CancelWriteAll',
   			'EntityName'  => 'CancelWriteAll',
   			'EntityType'  => 'Called',
			'RunblSymbol' => ''
   		},
   		{
   			'ShortName'   => 'EraseBlock',
			'Interface'   => 'Service',
   			'Arguments'   => [],
   			'Errors'      => [ 'E_NOT_OK' ],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 3,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => 'EENB',
            'EntryName'   => 'NvM_EraseNvBlock',
            'EntityName'  => 'EraseNvBlock',
   			'EntityType'  => 'Called',
			'RunblSymbol' => 'NvM_EraseNvBlock'
   		},
   		{
   			'ShortName'   => 'GetDataIndex',
			'Interface'   => 'Service',
   			'Arguments'   =>
   			[
   				{
   					'ShortName' => 'DataIndexPtr',
   					'Type'      => 'uint8',
   					'Direction' => 'OUT'
   				}
   			],
   			'Errors'      => [ 'E_NOT_OK' ],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 2,
   				'DatasetOnly' => 1,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => 'EGDI',
            'EntryName'   => 'NvM_GetDataIndex',
            'EntityName'  => 'GetDataIndex',
   			'EntityType'  => 'Called',
			'RunblSymbol' => 'NvM_GetDataIndex'
   		},
   		{
   			'ShortName'   => 'GetErrorStatus',
			'Interface'   => 'Service',
   			'Arguments'   =>
   			[
   				{
   					'ShortName' => 'RequestResultPtr',
   					'Type'      => 'custom',
   					'TypeName'  => 'NvM_RequestResultType',
   					'Direction' => 'OUT'
   				}
   			],
   			'Errors'      => [ 'E_NOT_OK' ],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 1,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => 'EGES',
            'EntryName'   => 'NvM_GetErrorStatus',
            'EntityName'  => 'GetErrorStatus',
   			'EntityType'  => 'Called',
			'RunblSymbol' => 'NvM_GetErrorStatus'
   		},
        {
            'ShortName'   => 'GetVersionInfo',
            'Interface'   => '',
            'Arguments'   => [],
            'Errors'      => [],
            'Enabled'     =>
            {
                'ApiClass'    => 1,
                'DatasetOnly' => 0,
                'ByStatusApi' => 0,
            },
            'EventPrefix' => '',
            'EntryName'   => 'NvM_GetVersionInfo',
            'EntityName'  => 'GetVersionInfo',
            'EntityType'  => 'Called',
            'RunblSymbol' => ''
        },
   		{
   			'ShortName'   => 'Init',
			'Interface'   => '',
   			'Arguments'   => [],
   			'Errors'      => [],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 1,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => '',
            'EntryName'   => 'NvM_Init',
            'EntityName'  => 'Init',
   			'EntityType'  => 'Called',
			'RunblSymbol' => ''
   		},
        {
            'ShortName'   => 'InitBlock',
            'Interface'   => 'InitBlock',
            'Arguments'   => [],
            'Errors'      => [],
            'Enabled'     =>
            {
                'ApiClass'    => 1,
                'DatasetOnly' => 0,
                'ByStatusApi' => 0,
            },
            'EventPrefix' => '',
            'EntryName'   => '',
            'EntityName'  => '',
            'EntityType'  => '',
            'RunblSymbol' => ''
        },
   		{
   			'ShortName'   => 'InvalidateNvBlock',
			'Interface'   => 'Service',
   			'Arguments'   => [],
   			'Errors'      => [ 'E_NOT_OK' ],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 3,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => 'EINB',
            'EntryName'   => 'NvM_InvalidateNvBlock',
            'EntityName'  => 'InvalidateNvBlock',
   			'EntityType'  => 'Called',
			'RunblSymbol' => 'NvM_InvalidateNvBlock'
   		},
   		{
   			'ShortName'   => 'JobFinished',
			'Interface'   => 'JobFinished',
   			'Arguments'   =>
   			[
   				{
   					'ShortName' => 'ServiceId',
   					'Type'      => 'uint8',
   					'Direction' => 'IN'
   				},
   				{
   					'ShortName' => 'JobResult',
   					'Type'      => 'custom',
   					'TypeName'  => 'NvM_RequestResultType',
   					'Direction' => 'IN'
   				}
   			],
   			'Errors'      => [],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 1,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => '',
            'EntryName'   => '',
            'EntityName'  => '',
   			'EntityType'  => '',
			'RunblSymbol' => ''
   		},
   		{
   			'ShortName'   => 'MainFunction',
			'Interface'   => '',
   			'Arguments'   => [],
   			'Errors'      => [],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 1,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => '',
            'EntryName'   => 'NvM_MainFunction',
            'EntityName'  => 'MainFunction',
   			'EntityType'  => 'Schedulable',
			'RunblSymbol' => ''
   		},
        {
            'ShortName'   => 'Rb_FirstInitAll',
            'Interface'   => '',
            'Arguments'   => [],
            'Errors'      => [],
            'Enabled'     =>
            {
                'ApiClass'    => 1,
                'DatasetOnly' => 0,
                'ByStatusApi' => 0,
            },
            'EventPrefix' => '',
            'EntryName'   => 'NvM_Rb_FirstInitAll',
            'EntityName'  => 'Rb_FirstInitAll',
            'EntityType'  => 'Called',
            'RunblSymbol' => ''
        },
        {
            'ShortName'   => 'Rb_GetActiveService',
            'Interface'   => '',
            'Arguments'   => [],
            'Errors'      => [],
            'Enabled'     =>
            {
                'ApiClass'    => 1,
                'DatasetOnly' => 0,
                'ByStatusApi' => 0,
            },
            'EventPrefix' => '',
            'EntryName'   => 'NvM_Rb_GetActiveService',
            'EntityName'  => 'Rb_GetActiveService',
            'EntityType'  => 'Called',
            'RunblSymbol' => ''
        },
        {
            'ShortName'   => 'Rb_GetBlockId',
            'Interface'   => '',
            'Arguments'   => [],
            'Errors'      => [],
            'Enabled'     =>
            {
                'ApiClass'    => 1,
                'DatasetOnly' => 0,
                'ByStatusApi' => 0,
            },
            'EventPrefix' => '',
            'EntryName'   => 'NvM_Rb_GetBlockId',
            'EntityName'  => 'Rb_GetBlockId',
            'EntityType'  => 'Called',
            'RunblSymbol' => ''
        },
        {
            'ShortName'   => 'Rb_GetNvBlockLength',
            'Interface'   => '',
            'Arguments'   => [],
            'Errors'      => [],
            'Enabled'     =>
            {
                'ApiClass'    => 1,
                'DatasetOnly' => 0,
                'ByStatusApi' => 0,
            },
            'EventPrefix' => '',
            'EntryName'   => 'NvM_Rb_GetNvBlockLength',
            'EntityName'  => 'Rb_GetNvBlockLength',
            'EntityType'  => 'Called',
            'RunblSymbol' => ''
        },
        {
            'ShortName'   => 'Rb_GetStatus',
            'Interface'   => '',
            'Arguments'   => [],
            'Errors'      => [],
            'Enabled'     =>
            {
                'ApiClass'    => 1,
                'DatasetOnly' => 0,
                'ByStatusApi' => 0,
            },
            'EventPrefix' => '',
            'EntryName'   => 'NvM_Rb_GetStatus',
            'EntityName'  => 'Rb_GetStatus',
            'EntityType'  => 'Called',
            'RunblSymbol' => ''
        },
   		{
   			'ShortName'   => 'ReadAll',
			'Interface'   => '',
   			'Arguments'   => [],
   			'Errors'      => [],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 1,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => '',
            'EntryName'   => 'NvM_ReadAll',
            'EntityName'  => 'ReadAll',
   			'EntityType'  => 'Called',
			'RunblSymbol' => ''
   		},
   		{
   			'ShortName'   => 'ReadBlock',
			'Interface'   => 'Service',
   			'Arguments'   =>
   			[
   				{
   					'ShortName' => 'DstPtr',
   					'Type'      => 'custom',
   					'TypeName'  => 'NvM_Rb_VoidPtr',
   					'Direction' => 'IN'
   				}
   			],
   			'Errors'      => [ 'E_NOT_OK' ],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 2,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => 'ERBL',
            'EntryName'   => 'NvM_ReadBlock',
            'EntityName'  => 'ReadBlock',
   			'EntityType'  => 'Called',
			'RunblSymbol' => 'NvM_ReadBlock'
   		},
        {
            'ShortName'   => 'ReadRamBlockFromNvmNvM',
            'Interface'   => 'Mirror',
            'Arguments'   =>
            [
                {
                    'ShortName' => 'SrcPtr',
                    'Type'      => 'custom',
                    'TypeName'  => 'NvM_Rb_VoidPtr',
                    'Direction' => 'IN'
                }
            ],
            'Errors'      => [ 'E_NOT_OK' ],
            'Enabled'     =>
            {
                'ApiClass'    => 1,
                'DatasetOnly' => 0,
                'ByStatusApi' => 0,
            },
            'EventPrefix' => '',
            'EntryName'   => '',
            'EntityName'  => '',
            'EntityType'  => '',
            'RunblSymbol' => ''
        },
   		{
   			'ShortName'   => 'RestoreBlockDefaults',
			'Interface'   => 'Service',
   			'Arguments'   =>
   			[
   				{
   					'ShortName' => 'DstPtr',
   					'Type'      => 'custom',
   					'TypeName'  => 'NvM_Rb_VoidPtr',
   					'Direction' => 'IN'
   				}
   			],
   			'Errors'      => [ 'E_NOT_OK' ],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 2,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => 'ERBD',
            'EntryName'   => 'NvM_RestoreBlockDefaults',
            'EntityName'  => 'RestoreBlockDefaults',
   			'EntityType'  => 'Called',
			'RunblSymbol' => 'NvM_RestoreBlockDefaults'
   		},
   		{
   			'ShortName'   => 'SetBlockLockStatus',
			'Interface'   => '',
   			'Arguments'   => [],
   			'Errors'      => [],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 1,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => '',
            'EntryName'   => 'NvM_SetBlockLockStatus',
            'EntityName'  => 'SetBlockLockStatus',
   			'EntityType'  => 'Called',
			'RunblSymbol' => ''
   		},
   		{
   			'ShortName'   => 'SetBlockProtection',
			'Interface'   => 'Admin',
   			'Arguments'   =>
   			[
   				{
   					'ShortName' => 'ProtectionEnabled',
   					'Type'      => 'boolean',
   					'Direction' => 'IN'
   				}
   			],
   			'Errors'      => [ 'E_NOT_OK' ],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 3,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => 'ESBP',
            'EntryName'   => 'NvM_SetBlockProtection',
            'EntityName'  => 'SetBlockProtection',
   			'EntityType'  => 'Called',
			'RunblSymbol' => 'NvM_SetBlockProtection'
   		},
   		{
   			'ShortName'   => 'SetDataIndex',
			'Interface'   => 'Service',
   			'Arguments'   =>
   			[
   				{
   					'ShortName' => 'DataIndex',
   					'Type'      => 'uint8',
   					'Direction' => 'IN'
   				}
   			],
   			'Errors'      => [ 'E_NOT_OK' ],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 2,
   				'DatasetOnly' => 1,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => 'ESDI',
            'EntryName'   => 'NvM_SetDataIndex',
            'EntityName'  => 'SetDataIndex',
   			'EntityType'  => 'Called',
			'RunblSymbol' => 'NvM_SetDataIndex'
   		},
   		{
   			'ShortName'   => 'SetRamBlockStatus',
			'Interface'   => 'Service',
   			'Arguments'   =>
   			[
   				{
   					'ShortName' => 'BlockChanged',
   					'Type'      => 'boolean',
   					'Direction' => 'IN'
   				}
   			],
   			'Errors'      => [ 'E_NOT_OK' ],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 1,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 1,
   			},
   			'EventPrefix' => 'ESRS',
            'EntryName'   => 'NvM_SetRamBlockStatus',
            'EntityName'  => 'SetRamBlockStatus',
   			'EntityType'  => 'Called',
			'RunblSymbol' => 'NvM_SetRamBlockStatus'
   		},
   		{
   			'ShortName'   => 'WriteAll',
			'Interface'   => '',
   			'Arguments'   => [],
   			'Errors'      => [],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 1,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => '',
            'EntryName'   => 'NvM_WriteAll',
            'EntityName'  => 'WriteAll',
   			'EntityType'  => 'Called',
			'RunblSymbol' => ''
   		},
   		{
   			'ShortName'   => 'WriteBlock',
			'Interface'   => 'Service',
   			'Arguments'   =>
   			[
   				{
   					'ShortName' => 'SrcPtr',
   					'Type'      => 'custom',
   					'TypeName'  => 'NvM_Rb_ConstVoidPtr',
   					'Direction' => 'IN'
   				}
   			],
   			'Errors'      => [ 'E_NOT_OK' ],
   			'Enabled'     =>
   			{
   				'ApiClass'    => 2,
   				'DatasetOnly' => 0,
   				'ByStatusApi' => 0,
   			},
   			'EventPrefix' => 'EWBL',
            'EntryName'   => 'NvM_WriteBlock',
            'EntityName'  => 'WriteBlock',
   			'EntityType'  => 'Called',
			'RunblSymbol' => 'NvM_WriteBlock'
   		},
        {
            'ShortName'   => 'WriteRamBlockToNvmNvM',
            'Interface'   => 'Mirror',
            'Arguments'   =>
            [
                {
                    'ShortName' => 'DstPtr',
                    'Type'      => 'custom',
                    'TypeName'  => 'NvM_Rb_VoidPtr',
                    'Direction' => 'IN'
                }
            ],
            'Errors'      => [ 'E_NOT_OK' ],
            'Enabled'     =>
            {
                'ApiClass'    => 1,
                'DatasetOnly' => 0,
                'ByStatusApi' => 0,
            },
            'EventPrefix' => '',
            'EntryName'   => '',
            'EntityName'  => '',
            'EntityType'  => '',
            'RunblSymbol' => ''
        }
	);
	return \@dataOperations_a;
}

#**********************************************************************************************************************
# Getters extracting configuration information into a normalized from, including validation where appropriate
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueAddress: Check if configured value is either a valid linker symbol or hex value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueAddress
{
	# Store supplied information
	my $ecuc_ph         = $_[0];
	my $nameAction_s    = $_[1];
	my $nameEcucParam_s = $_[2];
	my $ecucResult_ph   = $_[3];
	my $lowerMult_s     = $_[4];

	# Default value handling
	my $ecucValue_s = 'NULL_PTR'; # Default value taken if no explicit value given
	if (!defined($ecuc_ph->{$nameEcucParam_s}->{'content'}))
	{
		if ($lowerMult_s > 0)
		{
			conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
		}
	}
	else
	{
		$ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};
	}

	# Validate the parameter value
	if (length($ecucValue_s) == 0)
	{
		conf_process::Exit("ERROR ($nameAction_s): Empty $nameEcucParam_s configuration value found!");
	}
	if (($ecucValue_s !~ /&?([a-zA-Z_])([a-zA-Z0-9_])*/) && ($ecucValue_s !~ /0x[0-9a-fA-F]+/))
	{
		conf_process::Exit("ERROR ($nameAction_s): $ecucValue_s is not a valid address or linker symbol or hex value (found in $nameEcucParam_s)!");
	}

	# Store value in the result hash
	$ecucResult_ph->{$nameEcucParam_s} = $ecucValue_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueBoolean: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
# $_[5]: Minimum value [IN]
# $_[6]: Maximum value [IN]
# $_[7]: Default value [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueBoolean
{
	# Store supplied information
	my $ecuc_ph         = $_[0];
	my $nameAction_s    = $_[1];
	my $nameEcucParam_s = $_[2];
	my $ecucResult_ph   = $_[3];
	my $lowerMult_s     = $_[4];
	my $minValue_s      = $_[5];
	my $maxValue_s      = $_[6];
	my $ecucDefault_s   = $_[7];

	# Default value handling
	my $ecucValue_s = 'false'; # Default value taken if no explicit default value is given
	if (!defined($ecuc_ph->{$nameEcucParam_s}->{'content'}))
	{
		if ($lowerMult_s > 0)
		{
			conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
		}
		elsif (defined($ecucDefault_s))
		{
			$ecucValue_s = $ecucDefault_s;
		}
	}
	else
	{
		$ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};
	}

	# Validate supplied parameter value and store it in the result hash
	$ecucValue_s = conf_process::GetBoolean($ecucValue_s, $nameEcucParam_s);
	if (($ecucValue_s < $minValue_s) || ($ecucValue_s > $maxValue_s))
	{
		# Value is beyond the minimum and maximum limits
		conf_process::Exit("ERROR ($nameAction_s): $ecucValue_s is not in allowed range $nameEcucParam_s\[$minValue_s .. $maxValue_s\]!");
	}
	$ecucResult_ph->{$nameEcucParam_s} = $ecucValue_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueEnumeration: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
# $_[5]: Reference to a list of allowed values [IN]
# $_[6]: Default value [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueEnumeration
{
	# Store supplied information
	my $ecuc_ph           = $_[0];
	my $nameAction_s      = $_[1];
	my $nameEcucParam_s   = $_[2];
	my $ecucResult_ph     = $_[3];
	my $lowerMult_s       = $_[4];
	my $allowedContent_pa = $_[5];
	my $ecucDefault_s     = $_[6];

	# Default value handling
	my $ecucValue_s = (@{$allowedContent_pa})[0]; # Default value taken if no explicit default value is given
	if (!defined($ecuc_ph->{$nameEcucParam_s}->{'content'}))
	{
		if ($lowerMult_s > 0)
		{
			conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
		}
		elsif (defined($ecucDefault_s))
		{
			$ecucValue_s = $ecucDefault_s;
		}
	}
	else
	{
		$ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};
	}

	# Validate supplied parameter value
	my $ecucValueValidated_s = undef;
	foreach (@{$allowedContent_pa})
	{
		if ($ecucValue_s eq $_)
		{
			$ecucValueValidated_s = $_;
		}
	}
	if (not defined($ecucValueValidated_s))
	{
		conf_process::Exit("ERROR ($nameAction_s): $ecucValue_s is not a valid value for $nameEcucParam_s!");
	}

	# Store validated value in the result hash
	$ecucResult_ph->{$nameEcucParam_s} = $ecucValueValidated_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueFloat: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
# $_[5]: Minimum value [IN]
# $_[6]: Maximum value [IN]
# $_[7]: Default value [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueFloat
{
	# Store supplied information
	my $ecuc_ph         = $_[0];
	my $nameAction_s    = $_[1];
	my $nameEcucParam_s = $_[2];
	my $ecucResult_ph   = $_[3];
	my $lowerMult_s     = $_[4];
	my $minValue_s      = $_[5];
	my $maxValue_s      = $_[6];
	my $ecucDefault_s   = $_[7];

	# Default value handling
	my $ecucValue_s = $minValue_s; # Default value taken if no explicit default value is given
	if (!defined($ecuc_ph->{$nameEcucParam_s}->{'content'}))
	{
		if ($lowerMult_s > 0)
		{
			conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
		}
		elsif (defined($ecucDefault_s))
		{
			$ecucValue_s = $ecucDefault_s;
		}
	}
	else
	{
		$ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};
	}

	# Validate the parameter value
	if ($ecucValue_s !~ /[+\-]?[0-9]+(\.[0-9]*)?([eE]([+\-]?)[0-9]+)?/)
	{
		# Value is not a valid float number (pattern derived from AUTOSAR_TPS_GenericStructureTemplate, primitive type "Numerical")
		conf_process::Exit("ERROR ($nameAction_s): $ecucValue_s is not a valid float value (found in $nameEcucParam_s)!");
	}
	if (($ecucValue_s < $minValue_s) || ($ecucValue_s > $maxValue_s))
	{
		# Value is beyond the minimum and maximum limits
		conf_process::Exit("ERROR ($nameAction_s): $ecucValue_s is not in allowed range $nameEcucParam_s\[$minValue_s .. $maxValue_s\]!");
	}

	# Store value in the result hash
	$ecucResult_ph->{$nameEcucParam_s} = $ecucValue_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueFunctionName: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueFunctionName
{
	# Store supplied information
	my $ecuc_ph         = $_[0];
	my $nameAction_s    = $_[1];
	my $nameEcucParam_s = $_[2];
	my $ecucResult_ph   = $_[3];
	my $lowerMult_s     = $_[4];

	# Default value handling
	my $ecucValue_s = 'NULL_PTR'; # Default value taken if no explicit value given
	if (!defined($ecuc_ph->{$nameEcucParam_s}->{'content'}))
	{
		if ($lowerMult_s > 0)
		{
			conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
		}
	}
	else
	{
		$ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};
	}

	# Validate the parameter value
	if (length($ecucValue_s) == 0)
	{
		conf_process::Exit("ERROR ($nameAction_s): Empty $nameEcucParam_s configuration value found!");
	}
	if ($ecucValue_s !~ /([a-zA-Z_])([a-zA-Z0-9_])*/)
	{
		conf_process::Exit("ERROR ($nameAction_s): $ecucValue_s is not a valid C function name (found in $nameEcucParam_s)!");
	}

	# Store value in the result hash
	$ecucResult_ph->{$nameEcucParam_s} = $ecucValue_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueInteger: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
# $_[5]: Minimum allowed value [IN]
# $_[6]: Maximum allowed value [IN]
# $_[7]: Default value [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueInteger
{
	# Store supplied information
	my $ecuc_ph         = $_[0];
	my $nameAction_s    = $_[1];
	my $nameEcucParam_s = $_[2];
	my $ecucResult_ph   = $_[3];
	my $lowerMult_s     = $_[4];
	my $minValue_s      = $_[5];
	my $maxValue_s      = $_[6];
	my $ecucDefault_s   = $_[7];

	# Default value handling
	my $ecucValue_s = $minValue_s; # Minimum value taken if no explicit default value is given
	if (!defined($ecuc_ph->{$nameEcucParam_s}->{'content'}))
	{
		if ($lowerMult_s > 0)
		{
			conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
		}
		elsif (defined($ecucDefault_s))
		{
			$ecucValue_s = $ecucDefault_s;
		}
	}
	else
	{
		$ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};
	}

	# Validate the parameter value
	if ($ecucValue_s !~ /(0x[0-9a-fA-F]+)|(0[1-7][0-7]*)|(0b[0-1]+)|([+\-]?[0-9]+)/)
	{
		# Value is not a valid integer number (pattern derived from AUTOSAR_TPS_GenericStructureTemplate, primitive type "Numerical")
		conf_process::Exit("ERROR ($nameAction_s): $ecucValue_s is not a valid integer value (found in $nameEcucParam_s)!");
	}
	elsif ($ecucValue_s =~ /^0/)
	{
		# Value is given in hexadecimal, octal, or binary notation -> convert it to decimal
		$ecucValue_s = oct($ecucValue_s);
	}
	if (($ecucValue_s < $minValue_s) || ($ecucValue_s > $maxValue_s))
	{
		# Value is beyond the minimum and maximum limits
		conf_process::Exit("ERROR ($nameAction_s): $ecucValue_s is not in allowed range $nameEcucParam_s\[$minValue_s .. $maxValue_s\]!");
	}

	# Store value in the result hash
	$ecucResult_ph->{$nameEcucParam_s} = $ecucValue_s;
}

#**********************************************************************************************************************
# CRC16 calculation (used for automatic persistent ID derivation from block name and block length)
#**********************************************************************************************************************

my @CRC16CCITTTAB =
(
  0x0000,0x1189,0x2312,0x329B,0x4624,0x57AD,0x6536,0x74BF,
  0x8C48,0x9DC1,0xAF5A,0xBED3,0xCA6C,0xDBE5,0xE97E,0xF8F7,
  0x1081,0x0108,0x3393,0x221A,0x56A5,0x472C,0x75B7,0x643E,
  0x9CC9,0x8D40,0xBFDB,0xAE52,0xDAED,0xCB64,0xF9FF,0xE876,
  0x2102,0x308B,0x0210,0x1399,0x6726,0x76AF,0x4434,0x55BD,
  0xAD4A,0xBCC3,0x8E58,0x9FD1,0xEB6E,0xFAE7,0xC87C,0xD9F5,
  0x3183,0x200A,0x1291,0x0318,0x77A7,0x662E,0x54B5,0x453C,
  0xBDCB,0xAC42,0x9ED9,0x8F50,0xFBEF,0xEA66,0xD8FD,0xC974,
  0x4204,0x538D,0x6116,0x709F,0x0420,0x15A9,0x2732,0x36BB,
  0xCE4C,0xDFC5,0xED5E,0xFCD7,0x8868,0x99E1,0xAB7A,0xBAF3,
  0x5285,0x430C,0x7197,0x601E,0x14A1,0x0528,0x37B3,0x263A,
  0xDECD,0xCF44,0xFDDF,0xEC56,0x98E9,0x8960,0xBBFB,0xAA72,
  0x6306,0x728F,0x4014,0x519D,0x2522,0x34AB,0x0630,0x17B9,
  0xEF4E,0xFEC7,0xCC5C,0xDDD5,0xA96A,0xB8E3,0x8A78,0x9BF1,
  0x7387,0x620E,0x5095,0x411C,0x35A3,0x242A,0x16B1,0x0738,
  0xFFCF,0xEE46,0xDCDD,0xCD54,0xB9EB,0xA862,0x9AF9,0x8B70,
  0x8408,0x9581,0xA71A,0xB693,0xC22C,0xD3A5,0xE13E,0xF0B7,
  0x0840,0x19C9,0x2B52,0x3ADB,0x4E64,0x5FED,0x6D76,0x7CFF,
  0x9489,0x8500,0xB79B,0xA612,0xD2AD,0xC324,0xF1BF,0xE036,
  0x18C1,0x0948,0x3BD3,0x2A5A,0x5EE5,0x4F6C,0x7DF7,0x6C7E,
  0xA50A,0xB483,0x8618,0x9791,0xE32E,0xF2A7,0xC03C,0xD1B5,
  0x2942,0x38CB,0x0A50,0x1BD9,0x6F66,0x7EEF,0x4C74,0x5DFD,
  0xB58B,0xA402,0x9699,0x8710,0xF3AF,0xE226,0xD0BD,0xC134,
  0x39C3,0x284A,0x1AD1,0x0B58,0x7FE7,0x6E6E,0x5CF5,0x4D7C,
  0xC60C,0xD785,0xE51E,0xF497,0x8028,0x91A1,0xA33A,0xB2B3,
  0x4A44,0x5BCD,0x6956,0x78DF,0x0C60,0x1DE9,0x2F72,0x3EFB,
  0xD68D,0xC704,0xF59F,0xE416,0x90A9,0x8120,0xB3BB,0xA232,
  0x5AC5,0x4B4C,0x79D7,0x685E,0x1CE1,0x0D68,0x3FF3,0x2E7A,
  0xE70E,0xF687,0xC41C,0xD595,0xA12A,0xB0A3,0x8238,0x93B1,
  0x6B46,0x7ACF,0x4854,0x59DD,0x2D62,0x3CEB,0x0E70,0x1FF9,
  0xF78F,0xE606,0xD49D,0xC514,0xB1AB,0xA022,0x92B9,0x8330,
  0x7BC7,0x6A4E,0x58D5,0x495C,0x3DE3,0x2C6A,0x1EF1,0x0F78
);

#----------------------------------------------------------------------------------------------------------------------
# CRC16: Calculate the CRC16 of the provided string
#
# Parameters:
# $_[0]: String to be used as input for CRC calculation [IN]
#----------------------------------------------------------------------------------------------------------------------

sub CRC16
{
    my $data = $_[0];
    my $crc = 0xFFFF;
    my $i = length $data;

    while ($i--)
    {
        my $locrc = $crc & 0xFF;
        my $hicrc = $crc >> 8;
        my $databyte = ord (substr ($data, $i, 1));
        $crc = $CRC16CCITTTAB[$hicrc ^ $databyte] ^ $locrc;
    }

    return $crc;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
    1;
}
