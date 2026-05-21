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
 * $Domain____:BASD$
 * $Namespace_:\Comp\Memlf$
 * $Class_____:HT$
 * $Name______:MemIf_Cfg$
 * $Variant___:AR40.4.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef MEMIF_CFG_H
#define MEMIF_CFG_H

#include "MemIf_Types.h"

#include "Fee.h"

#define MEMIF_VENDOR_ID                   6
#define MEMIF_MODULE_ID                   21
#define MEMIF_INSTANCE_ID                 0

#define MEMIF_SW_MAJOR_VERSION            0
#define MEMIF_SW_MINOR_VERSION            1
#define MEMIF_SW_PATCH_VERSION            0

#define MEMIF_AR_RELEASE_MAJOR_VERSION    4
#define MEMIF_AR_RELEASE_MINOR_VERSION    0
#define MEMIF_AR_RELEASE_REVISION_VERSION 2


/* Switch for version info api */
#define MEMIF_VERSION_INFO_API      STD_OFF

/* Switch for dev error detect */
#define MEMIF_DEV_ERROR_DETECT      STD_ON
#define MEMIF_FEE_USED      STD_ON
#define MEMIF_NUM_OF_EA_DEVICES      0
#define MEMIF_FEE_AND_EA_USED      STD_OFF
#define MEMIF_MIN_NUM_DEVICES            0
#define MEMIF_MAX_NUM_DEVICES            1


 
#define MemIf_Read(DeviceIndex,BlockNumber,BlockOffset,DataBufferPtr,Length)   Fee_Read(BlockNumber,BlockOffset,DataBufferPtr,Length)
#define MemIf_Write(DeviceIndex,BlockNumber,DataBufferPtr)                     Fee_Write(BlockNumber,DataBufferPtr)
#define MemIf_InvalidateBlock(DeviceIndex,BlockNumber)                         Fee_InvalidateBlock(BlockNumber)
#define MemIf_GetStatus(DeviceIndex)                                           Fee_GetStatus()
#define MemIf_GetJobResult(DeviceIndex)                                        Fee_GetJobResult()
#define MemIf_Cancel(DeviceIndex)                                              Fee_Cancel()
#define MemIf_EraseImmediateBlock(DeviceIndex,BlockNumber)                     Fee_EraseImmediateBlock(BlockNumber)
#define MemIf_Rb_BlockMaintenance(DeviceIndex,BlockNumber)                     Fee_Rb_BlockMaintenance(BlockNumber)


#endif /* MEMIF_CFG_H */
