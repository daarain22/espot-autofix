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
# $Namespace_:\Comp\Fee$
# $Class_____:PM$
# $Name______:Fee_Check$
# $Variant___:AR40.5.1.0$
# $Revision__:0$
#**********************************************************************************************************************
#</BASDKey>

package Fee_Check_Proc;
use strict;
use conf_process;


#----------------------------------------------------------------------------------------------------------------------
# CheckBlkConfig: Function to check the configuration of blocks and add default values if necessary
#
# Parameters:
# $_[0]: Reference to (already prepared) FeeBlockDescriptor information [IN|OUT]
#----------------------------------------------------------------------------------------------------------------------
sub CheckBlkConfig
{
	my (undef, $ecucFeeBlockDescriptor_ph, $ecucGeneral_ph) = @_;
	my %CrcValOverview = ();

	# Get the default settings
	my %BlkDefVal = Fee_Translation_And_Templates->GetFeeBlkDefaultValHash();

	my %FeeRbBlockPersistentId=();
	my $cnt = 0;

	# Loop over all blocks
	foreach my $hashBlock (keys %{$ecucFeeBlockDescriptor_ph})
	{
		# Assign default values for each tag that is not configured/pushed
		foreach my $tmpKey (keys %BlkDefVal)
		{
			if(!exists($$ecucFeeBlockDescriptor_ph{$hashBlock}->{$tmpKey}))
			{
				$$ecucFeeBlockDescriptor_ph{$hashBlock}->{$tmpKey} = $BlkDefVal{$tmpKey};

				# Log a warning in case a configurable Tag was not set by the user
				if($tmpKey ne 'FeeRbStatusFlags')
				{
					conf_process::Log(
							"#\n" .
							"# Attention in the configuration script of the Fee:\n" .
							"#\n" .
							"#   No $tmpKey setting found for the block $$ecucFeeBlockDescriptor_ph{$hashBlock}->{ShortName}!\n" .
							"#   The default setting $BlkDefVal{$tmpKey} will be used instead\n".
							"#\n");
				}
			}
		}

		# Check if the FeeRbBlockPersistentId is available only once
		if (!exists($FeeRbBlockPersistentId{$$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbBlockPersistentId}}))
		{
			# OK
			$FeeRbBlockPersistentId{$$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbBlockPersistentId}} = $$ecucFeeBlockDescriptor_ph{$hashBlock}->{ShortName};
		}
		else
		{
			# NOT OK
			conf_process::Exit("# The same FeeRbBlockPersistentId ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbBlockPersistentId}) \n" .
							   "# was configured for these blocks: \n" .
							   "# - $$ecucFeeBlockDescriptor_ph{$hashBlock}->{ShortName} \n" .
							   "# - $FeeRbBlockPersistentId{$$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbBlockPersistentId}}\n");
		}

        # Update blocksize: If the block has more than 122 bytes, an additional checksum is necessary, which has influence
        #                   on the blocksize
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeBlockSize} =~ m/0x/i)
        {
            # blocksize is configured as hex-value!
            $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeBlockSize} = hex ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeBlockSize});
        }

        # Block number is a simple counter
        $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeBlockNumber} = $cnt++;

        # Calculate the block status
        #
        #  * StatusFlags:
        #  * Block flags will help to specify a more detailed block configuration. The low Byte of these block flags is also stored
        #  * in the flash (status byte inside the block header). This information (in Flash) can be used to read-/write the layout
        #  * without configuration (e.g. by PAV, CB).
        #  *
        #  *                                                 |<----- Block Status Byte in Block Header ----->|
        #  * |<---------------------------------------- Block Flags ---------------------------------------->|
        #  *    F     E     D     C     B     A     9     8  |  7     6     5     4     3     2     1     0  |
        #  * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
        #  * |     |     |     |     |     |Prio-| Job type  |Ign. |No F.| Rob |Surv.|(Inv)| DataFilter| Sec-|
        #  * |     |     |     |     |     |rity |           |Blk  |back |Attr.|Attr.|     |     Type  | lvl |
        #  * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
        #  *
        #  *
        #  *  0  ... SecurityLevel      => 0...SingleStorage, 1...DoubleStorage
        #  * 1+2 ... Data Filter Type   => 0...Dynamic:         Anybody can erase this block (e.g. during migration)
        #  *                               1...Static:          Only certain users (e.g. repair shops) can erase this block
        #  *                               2...Permanent:       Only very certain users (e.g. OEM) can erase this block
        #  *                               3...Super Permanent: Block can never be erased
        #  *  3 .... Invalid            => 0...Block OK, 1...Block is invalid  --> can be changed by function Fee_InvalidateBlock
        #  *  4 .... Survival Attribute => 0...No survival, 1... Survival (even without being part of the layout)
        #  *  5 .... Robustness Attribute (Robustness against data modification during write execution)
        #  *                            => 0...Deactivated:     No additional checksum is used
        #  *                            => 1...Activated:       Additional checksum is used
        #  *  6 .... NoFallback         => 0...Deactivated:     Fallback is allowed     (old copies are not touched)
        #  *                            => 1...Activated:       Fallback is NOT allowed (old copies are destroyed)
        #  *  7 .... Ignore Block       => 0...Deactivated:     Block is considered
        #  *                            => 1...Activated:       Block is ignored
        #  * 8+9 ... TypeOfBlock        => 0...InternalJob, 1...NvmJob, 2...AdapterJob (e.g. Mx17 Eep adapter)
        #  *  A .... Priority           => Job priority:        0...FEE_NORMAL_PRIO_E --> FeeImmediateData = No
        #  *                                                    1...FEE_HIGH_PRIO_E   --> FeeImmediateData = Yes
        #

		# Reset the status flags
		$$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbStatusFlags} = 0;

		# #### Evaluate Block Flags 0...7 ####
		# Add the Sec Level info
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbSecLevel} > 1)
        {
            $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbStatusFlags} |= 0x01;
        }

        # Add Data Filter Type info
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbDataFilterType} eq "STATIC")
        {
            $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbStatusFlags} |= 0x02;
        }
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbDataFilterType} eq "PERMANENT")
        {
            $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbStatusFlags} |= 0x04;
        }
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbDataFilterType} eq "SUPER_PERMANENT")
        {
            $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbStatusFlags} |= 0x06;
        }

        # Add Survival attribute info
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbSurvival} eq "TRUE")
        {
            $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbStatusFlags} |= 0x10;
        }

        # Add Robustness attribute info
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbRobustness} eq "TRUE")
        {
            $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbStatusFlags} |= 0x20;
        }

        # Add the NoFallback info
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbNoFallback} eq "TRUE")
        {
            $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbStatusFlags} |= 0x40;
        }

        #### Evaluate Block Flags 8...15 ####
        # Add the Priority info
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeImmediateData} eq "TRUE")
        {
            $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbStatusFlags} |= 0x400;
        }

        # Add the Job Type info
        # (this check is actually not necessary, because Fee internal jobs cannot be configured)
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbOrigin} =~ m/FEE/i)
        {
	        $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackEnd}   = $$ecucGeneral_ph{FeeNvmJobEndNotification};
            $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackError} = $$ecucGeneral_ph{FeeNvmJobErrorNotification};
        }
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbOrigin} =~ m/NVM/i)
        {
            $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbStatusFlags} |= 0x100;
        }
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbOrigin} =~ m/ADAPTER/i)
        {
            $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbStatusFlags} |= 0x200;
        }
    }
}


#**********************************************************************************************************************
# Check methods to verify configuation Tags: Get_EcucEnumerationParamDef, Get_EcucIntegerParamDef, Get_EcucBooleanParamDef
# 											 Get_EcucFloatParamDef, Get_EcucFunctionNameDef
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# Get_EcucEnumerationParamDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Hash to upper structure, e.g. FeeGeneral) [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to the result hash [OUT]
# $_[4]: pointer to a list with allowed values [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucEnumerationParamDef
{
	# Store supplied information
	my (undef,$ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $values_ptr, $multiplicity) = @_;

	# Validate supplied parameter value and convert into numeric value
	my $result_s = 'not_configured';
	my $ConfValue;

	# (1) check if configuration tag e.g. NvMCompiledConfigId exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content}))
	{
		if ($multiplicity > 0)
		{
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
		}
		else
		{
			# Per definition of me the default value (if tag is not configured) is the first enumerator value
			$ConfValue = (@{$values_ptr})[0];
		}
	}
	else
	{
		# (2) copy content of $config_tag_name in a local variable
		$ConfValue = $ecuc_ph->{$config_tag_name}->{content};
	}

	# (3) search if configured value is within the list with allowed values
	foreach (@{$values_ptr})
	{
		if ($ConfValue eq $_)
		{
			$result_s = $_;
		}
	}

	# (4) check if an allowed value was found
	if ($result_s eq 'not_configured')
	{
		conf_process::Exit("ERROR ($nameAction_s): $ConfValue is not a valid value for $config_tag_name!");
	}

	$$result_ptr{$config_tag_name} = $result_s;
}


#----------------------------------------------------------------------------------------------------------------------
# EcucIntegerParamDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Hash to upper structure, e.g. NvMCommon) [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
# $_[4]: min allowed value [IN]
# $_[5]: max allowed value [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucIntegerParamDef
{
	# Store supplied information
	my (undef,$ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $min, $max, $multiplicity) = @_;

	# Validate supplied parameter value and convert into numeric value
	my $result_s = 'not_configured';

	# (1) check if configuration tag NvMCompiledConfigId exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content}))
	{
		if ($multiplicity > 0)
		{
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
		}
		else
		{
			# Per definition of me the default value (if tag is not configured) is the min. value
			$result_s = $min;
		}
	}
	else
	{
		# (2) copy content of $config_tag_name in a local variable
		$result_s = $ecuc_ph->{$config_tag_name}->{content};
	}

	# (3) check if the configured value is within the allowed range
	if ( ($result_s < $min) || ($result_s > $max) ){
		conf_process::Exit("ERROR ($nameAction_s): $result_s is not in allowed range $config_tag_name\[$min .. $max\]!");
	}

	$$result_ptr{$config_tag_name} = $result_s;
}


#----------------------------------------------------------------------------------------------------------------------
# Get_EcucBooleanParamDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Caller
# $_[1]: Hash to upper structure, e.g. NvMCommon [IN]
# $_[2]: Name of the invoking action [IN]
# $_[3]: Name of configuration tag which should be checked [IN]
# $_[4]: pointer to a list with allowed values [IN]
# $_[5]: Multiplicity of this TAG
# $_[6]: Default value if nothing is configured
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucBooleanParamDef
{
	# Store supplied information
	my (undef, $ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $multiplicity, $default) = @_;

	# Validate supplied parameter value and convert into numeric value
	my $ConfValue = 'FALSE';

	# (1) check if configuration tag $config_tag_name exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content}))
	{
		if ($multiplicity > 0)
		{
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
		}
		else
		{
			# Take over default
			$ConfValue = $default;
		}
	}
	else
	{
		# (2) copy content of $config_tag_name in a local variable
		$ConfValue = $ecuc_ph->{$config_tag_name}->{content};
	}

	# (3) check if the configured value is within the allowed range
	if(($ConfValue !~ m/^true$/i ) && ( $ConfValue !~ m/^false$/i))
	{
		conf_process::Exit("ERROR ($nameAction_s): $ConfValue is not in allowed range $config_tag_name\[TRUE | FALSE\]!");
	}

	$$result_ptr{$config_tag_name} = uc $ConfValue;
}


#----------------------------------------------------------------------------------------------------------------------
# Get_EcucFloatParamDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Hash to upper structure, e.g. NvMCommon) [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucFloatParamDef
{
	# Store supplied information
	my (undef, $ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $multiplicity) = @_;

	# Validate supplied parameter value and convert into numeric value
	my $result_s = 'not_configured';
	my $ConfValue = 0;

	# (1) check if the configuration tag exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content}))
	{
		if ($multiplicity > 0)
		{
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
		}
		else
		{
			# Default for Float
			$ConfValue = 0;
		}
	}
	else
	{
		# (2) copy content of $config_tag_name in a local variable
		$ConfValue = $ecuc_ph->{$config_tag_name}->{content};
	}

	# (3) check if the configured value is within the allowed range
	# Possible improvement: Prüfe, ob gueltiger Float - Wert vorhanden ist

	$$result_ptr{$config_tag_name} = $ConfValue;
}


#----------------------------------------------------------------------------------------------------------------------
# EcucFunctionNameDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Hash to upper structure, e.g. NvMCommon) [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucFunctionNameDef
{
	# Store supplied information
	my (undef, $ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $multiplicity) = @_;

	# Validate supplied parameter value and convert into numeric value
	my $ConfValue;

	# (1) check if the configuration tag exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content}) ||
	  	($ecuc_ph->{$config_tag_name}->{content} eq ''))
	{
		if ($multiplicity > 0)
		{
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
		}
		else
		{
			# Default for Function Name
			$ConfValue = "NULL_PTR";
		}
	}
	else
	{
		# (2) copy content of $config_tag_name in a local variable
		$ConfValue = $ecuc_ph->{$config_tag_name}->{content};
		$ConfValue =~ s/&//g;
	}

	# (3) check if the configured value is within the allowed range
	# Possible improvement: Prüfe, ob gueltiger Address/FunktionsNamen vorhanden ist

	$$result_ptr{$config_tag_name} = $ConfValue;
}


#----------------------------------------------------------------------------------------------------------------------
# Get_EcucStringParamDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Hash to upper structure, e.g. NvMCommon) [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucStringParamDef
{
	# Store supplied information
	my (undef, $ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $multiplicity) = @_;

	# Validate supplied parameter value and convert into numeric value
	my $ConfValue;

	# (1) check if configuration tag $config_tag_name exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content}) ||
	  	($ecuc_ph->{$config_tag_name}->{content} eq ''))
	{
		if ($multiplicity > 0)
		{
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
		}
		else
		{
			$ConfValue = "NULL_PTR";
		}
	}
	else
	{
		# (2) copy content of $config_tag_name in a local variable
		$ConfValue = $ecuc_ph->{$config_tag_name}->{content};
	}

	# (3) check if the configured value is within the allowes range
	# Possible improvement: Prüfe, ob gueltiger Address/FunktionsNamen vorhanden ist

	$$result_ptr{$config_tag_name} = $ConfValue;
}


#----------------------------------------------------------------------------------------------------------------------
# Get_EcucMachineTypeParamDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Hash to upper structure, e.g. NvMCommon) [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucMachineTypeParamDef
{
	# Store supplied information
	my (undef, $ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $multiplicity) = @_;

	# Validate supplied parameter value and convert into numeric value
	my $ConfValue;

	# (1) check if configuration tag $config_tag_name exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content}) ||
	  	($ecuc_ph->{$config_tag_name}->{content} eq ''))
	{
		if ($multiplicity > 0)
		{
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
		}
		else
		{
			# Default for Machine Type
			$ConfValue = "UNDEFINED";
		}
	}
	else
	{
		# (2) copy content of $config_tag_name in a local variable
		$ConfValue = $ecuc_ph->{$config_tag_name}->{content};
	}

	# (3) check if the configured value is within the allowed range
	# Possible improvement: Prüfe, ob gueltiger String - Wert vorhanden ist

	$$result_ptr{$config_tag_name} = $ConfValue;
}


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


#---------------------------------------------------------------------------------------------------
# crc16
#
# Computes 16bit CRC of the passed string argument
#
#---------------------------------------------------------------------------------------------------
sub crc16
{
    my $data = shift;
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


#---------------------------------------------------------------------------------------------------
#anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}


####################################################################################################
# END OF FILE ######################################################################################
####################################################################################################


