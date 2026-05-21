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
# $Name______:MemIf_Helper$ 
# $Variant___:AR40.5.0.0$ 
# $Revision__:1$ 
#**********************************************************************************************************************
#</BASDKey>

package MemIf_Helper;
use strict;
use conf_process;

#----------------------------------------------------------------------------------------------------------------------
# GetVersionInformation 
# Function returns version information. This information is visible e.g. in file MemIf_Cfg.h
#
# Parameters:
# none
# 
# Return:
# translation Hash 
#----------------------------------------------------------------------------------------------------------------------
sub GetVersionInformation
{
	return ( (
				MEMIF_VENDOR_ID 			=> '6',
				MEMIF_MODULE_ID			=> '21',

				MEMIF_AR_RELEASE_MAJOR_VERSION  	=> '4',
				MEMIF_AR_RELEASE_MINOR_VERSION  	=> '0',
				MEMIF_AR_RELEASE_REVISION_VERSION	=> '2',

				MEMIF_SW_MAJOR_VERSION  	=> '0',
				MEMIF_SW_MINOR_VERSION  	=> '1',
				MEMIF_SW_PATCH_VERSION  	=> '0',												

				MEMIF_INSTANCE_ID  		=> '0',				
	) );
}

#----------------------------------------------------------------------------------------------------------------------
# Function returns a string, containing the macros which are required for using Fee
#
# Parameters:
# none
# 
# Return:
# template string 
#----------------------------------------------------------------------------------------------------------------------	
sub GetFeeMacros
{
	return (
" 
#define MemIf_Read(DeviceIndex,BlockNumber,BlockOffset,DataBufferPtr,Length)   Fee_Read(BlockNumber,BlockOffset,DataBufferPtr,Length)
#define MemIf_Write(DeviceIndex,BlockNumber,DataBufferPtr)                     Fee_Write(BlockNumber,DataBufferPtr)
#define MemIf_InvalidateBlock(DeviceIndex,BlockNumber)                         Fee_InvalidateBlock(BlockNumber)
#define MemIf_GetStatus(DeviceIndex)                                           Fee_GetStatus()
#define MemIf_GetJobResult(DeviceIndex)                                        Fee_GetJobResult()
#define MemIf_Cancel(DeviceIndex)                                              Fee_Cancel()
#define MemIf_EraseImmediateBlock(DeviceIndex,BlockNumber)                     Fee_EraseImmediateBlock(BlockNumber)
#define MemIf_Rb_BlockMaintenance(DeviceIndex,BlockNumber)                     Fee_Rb_BlockMaintenance(BlockNumber)
"	
	)
}	

#----------------------------------------------------------------------------------------------------------------------
# Function returns a string, containing the macros which are required for using EA
#
# Parameters:
# none
# 
# Return:
# template string 
#----------------------------------------------------------------------------------------------------------------------	
sub GetEAMacros
{
	return (
" 
#define MemIf_Read(DeviceIndex,BlockNumber,BlockOffset,DataBufferPtr,Length)   Ea_Read(BlockNumber,BlockOffset,DataBufferPtr,Length)
#define MemIf_Write(DeviceIndex,BlockNumber,DataBufferPtr)                     Ea_Write(BlockNumber,DataBufferPtr)
#define MemIf_InvalidateBlock(DeviceIndex,BlockNumber)                         Ea_InvalidateBlock(BlockNumber)
#define MemIf_GetStatus(DeviceIndex)                                           Ea_GetStatus()
#define MemIf_GetJobResult(DeviceIndex)                                        Ea_GetJobResult()
#define MemIf_Cancel(DeviceIndex)                                              Ea_Cancel()
#define MemIf_EraseImmediateBlock(DeviceIndex,BlockNumber)                     Ea_EraseImmediateBlock(BlockNumber)
#define MemIf_Rb_BlockMaintenance(DeviceIndex,BlockNumber)                     Ea_Rb_BlockMaintenance(BlockNumber)
"	
	)
}	


#----------------------------------------------------------------------------------------------------------------------
# Function returns a string, containing the extern declarations for MemIf api's.
#
# Parameters:
# none
# 
# Return:
# template string 
#----------------------------------------------------------------------------------------------------------------------	
sub GetExternDeclarations
{
	return (
" 
extern Std_ReturnType MemIf_Read(uint8 DeviceIndex,  uint16 BlockNumber, uint16 BlockOffset, uint8* DataBufferPtr, uint16 Length);
extern Std_ReturnType MemIf_Write(uint8 DeviceIndex, uint16 BlockNumber, uint8* DataBufferPtr);                    
extern Std_ReturnType MemIf_InvalidateBlock(uint8 DeviceIndex, uint16 BlockNumber);                     
extern MemIf_StatusType MemIf_GetStatus(uint8 DeviceIndex);                                        
extern MemIf_JobResultType MemIf_GetJobResult(uint8 DeviceIndex);
extern void MemIf_Cancel(uint8 DeviceIndex);    
extern Std_ReturnType MemIf_EraseImmediateBlock(uint8 DeviceIndex, uint16 BlockNumber);    
extern Std_ReturnType MemIf_Rb_BlockMaintenance(uint8 DeviceIndex, uint16 BlockNumber);                                          
"	
	)
}	

#----------------------------------------------------------------------------------------------------------------------
# GetMemIfGeneralValues 
# Returns alls general values which is used for generating report to replace the keywords in template. 
# Parameters:
# none
# 
# Return:
# translation Hash 
#----------------------------------------------------------------------------------------------------------------------
sub GetMemIfGeneralValues
{
	return ( (
				MemIfDevErrorDetect 	  	=> 'MEMIF_DEV_ERROR_DETECT',	
				MemIfVersionInfoApi   		=> 'MEMIF_VERSION_INFO_API',
				MemIfNumberOfDevices  		=> 'MEMIF_NUMBER_OF_DEVICES',
                MemIfRbFeeUsed              => 'MEMIF_FEE_USED',
                MemIfRbNumberOfEADevices    => 'MEMIF_NUM_OF_EA_DEVICES'
				
	) );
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


