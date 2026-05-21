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

package rba_EepAdaptDGS_TransTemplate;
use strict;
use conf_process;

#----------------------------------------------------------------------------------------------------------------------
# GetFeeBlkDefaultValHash 
# Function returns a hash with default values for each FeeBlock configuration item
#
# Parameters:
# none
# 
# Return:
# translation Hash 
#----------------------------------------------------------------------------------------------------------------------
sub GetFeeBlkDefaultValHash
{
	return ( (
				EEP_BLOCK_NAME			=> "BlockUnknown",
				EEP_BLOCK_DESC 			=> '-',
				EEP_AUTOSAVE_RASTER_MIN	=> '0',				# Autosaveraster disabled
                EEP_MEM_NAME            => '-',
                EEP_SECURITY_LEVEL      => '1',
                EEP_READ_PERMISSION     => 'NO',
                EEP_WRITE_PERMISSION    => 'NO',
                EEP_ERROR_HEALING       => 'YES',
                EEP_BLOCK_IN_RAM        => 'YES',
                EEP_CHECKSUM            => 'NO',
                EEP_WRITEBACK_MOMENT    => 'NEVER',
                EEP_PREDRIVE_SAVING     => 'NO',
                EEP_FIRSTINIT_VALUES    => 'FIRSTINITVALUES',
                EEP_CALLBACK_FUNC       => 'NONE',
                EEP_HISTORY             => 'YES',
                EEP_MIGRATION           => 'NO',
                EEP_MIGRATION_VALUES    => 'FIRSTINITVALUES',
                EEP_MIGRATION_HASH      => '0',
                FileRef                 => "DefaultInitialisierung",
                Module                  => "Default"
	) );
} 

#----------------------------------------------------------------------------------------------------------------------
# GetEepDataTypes 
# Function returns a hash with supported data types from old Mx17 Eeprom-Driver
#
# Parameters:
# none
# 
# Return:
# DataType-Hash 
#----------------------------------------------------------------------------------------------------------------------
sub GetEepDataTypes
{
	return (
		(
		    BIT8     => ['uint8   ' , 'b8'   , 1],
		    BIT16    => ['bit16   ' , 'b16'  , 2],
		    BIT32    => ['bit32   ' , 'b32'  , 4],
		    UINT     => ['uint    ' , 'ui'   , 4],
		    UINT8    => ['uint8   ' , 'u8'   , 1],
		    UINT16   => ['uint16  ' , 'u16'  , 2],
		    UINT32   => ['uint32  ' , 'u32'  , 4],
		    UINT64   => ['eep_uint64  ' , 'u64'  , 8],
		    SINT     => ['sint    ' , 'si'   , 4],
		    SINT8    => ['sint8   ' , 's8'   , 1],
		    SINT16   => ['sint16  ' , 's16'  , 2],
		    SINT32   => ['sint32  ' , 's32'  , 4],
		    SINT64   => ['eep_sint64  ' , 's64'  , 8],
		    REAL     => ['eep_real    ' , 'r'    , 8],
		    REAL32   => ['eep_real32  ' , 'r32'  , 4],
		    REAL64   => ['eep_real64  ' , 'r64'  , 8],
		)	
	)
}

#----------------------------------------------------------------------------------------------------------------------
# GetEepDataTypes 
# Function returns a hash with supported data types from old Mx17 Eeprom-Driver
#
# Parameters:
# none
# 
# Return:
# DataType-Hash 
#----------------------------------------------------------------------------------------------------------------------
sub GetEepBlkTemplateForHeader
{
	return (
"
/* ********************************************************************************************************************
 * Blockname: </EEP_BLOCKNAME/>
 ******************************************************************************************************************* */

/* structure of block in FLASH */
</EEP_BLOCK_STRUCT_FLASH/>

/* structure of block in Ram */
</EEP_BLOCK_STRUCT_RAM/>

/* structure of block in Flash for firstinitialization and replacement values */
</EEP_BLOCK_STRUCT_FIRSTINIT_AND_REPLACE/>

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */
</EEP_INTERFACE_DEFINES/>

/* Defines, generated to be used as fast Eep-RAM access */
</EEP_RAM_DEFINES/>
"	);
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


