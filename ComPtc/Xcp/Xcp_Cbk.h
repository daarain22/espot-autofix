/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Xcp$
* $Class_____:H$
* $Name______:Xcp_Cbk$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _XCP_CBK_H
#define _XCP_CBK_H

/***************************************************************************************************
* Includes
***************************************************************************************************/
#include "Xcp.h"


/***************************************************************************************************
* Defines/Macros
***************************************************************************************************/


/***************************************************************************************************
* Type definitions
***************************************************************************************************/


/***************************************************************************************************
* Variables
***************************************************************************************************/


/***************************************************************************************************
* Function prototypes
***************************************************************************************************/
#define XCP_START_SEC_CALLOUT_CODE
#include "Xcp_MemMap.h"

/* Checksum functions */
#if (XCP_CHECKSUM_TYPE == XCP_CHECKSUM_TYPE_USER_DEFINED)
extern Xcp_ErrorCode XcpAppl_BuildChecksumTrigger(Xcp_AdrPtrConst AddrPtr, uint32 BlockSize, uint8 ProtocolLayerId);
extern Xcp_ErrorCode XcpAppl_BuildChecksumMainFunction(uint32* ChecksumPtr, uint8* ChecksumType, uint8 ProtocolLayerId);
#endif

/* Page switching functions */
#if ((XCP_CALIBRATION_CAL == STD_ON) && (XCP_PAGE_SWITCHING_PAG == STD_ON))
extern Xcp_ErrorCode XcpAppl_SetCalPage(uint8 Mode, uint8 SegNum, uint8 PageNum, uint8 ProtocolLayerId);
extern Xcp_ErrorCode XcpAppl_GetCalPage(uint8 Mode, uint8 SegNum, uint8* PageNum, uint8 ProtocolLayerId);
extern Xcp_ErrorCode XcpAppl_CopyCalPage(uint8 SegNumSrc, uint8 PageNumSrc, uint8 SegNumDst, uint8 PageNumDst, uint8 ProtocolLayerId);
  #if (XCP_COMMANDS_GET_PAG_INFO == STD_ON)
extern Xcp_ErrorCode XcpAppl_GetPagProcessorInfo(uint8* MaxSegment, uint8 ProtocolLayerId);
extern Xcp_ErrorCode XcpAppl_GetSegmentInfo(const uint8* XcpCmdPtr, uint8* XcpResPtr, uint8 ProtocolLayerId);
extern Xcp_ErrorCode XcpAppl_GetPageInfo(uint8 SegmentNumber, uint8 PageNumber, uint8* PageProperties, uint8* InitSegment, uint8 ProtocolLayerId);
  #endif
#endif

/* Command received function */
#if (XCP_CMD_RECEIVED_NOTIFICATION == STD_ON)
extern void          XcpAppl_CmdReceived(const uint8* XcpCmd, uint8 Length, uint8 ProtocolLayerId);
#endif

/* Connection to transport layer function */
#if (XCP_CONNECT_TRANSPORT_LAYER_CALLOUT == STD_ON)
extern Std_ReturnType  XcpAppl_ConnectTransportLayer(uint8 XcpTransportLayerId);
#endif

/* GetId function */
#if (XCP_GET_ID_SLAVE == STD_ON)
extern uint32 XcpAppl_GetIdSlave(uint8 IdType, Xcp_AdrPtr* Address, uint8 ProtocolLayerId);
#endif

/* Initialization function to initialize and cancel pending request */
#if ( (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM) \
   || ((XCP_CALIBRATION_CAL == STD_ON) && (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)) )
extern Std_ReturnType XcpAppl_Init(uint8 XcpInitStatus, uint8 ProtocolLayerId);
#endif

/* Memory access protection functions */
#if (XCP_MEMORY_READ_PROTECTION == STD_ON)
  #if (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM)
extern Xcp_ErrorCode XcpAppl_ChecksumProtection(Xcp_AdrPtrConst Address, uint32 Length);
  #endif
extern Xcp_ErrorCode XcpAppl_MemReadProtection(Xcp_AdrPtrConst Address, uint8 Length);
#endif
#if (XCP_MEMORY_WRITE_PROTECTION == STD_ON)
extern Xcp_ErrorCode XcpAppl_MemWriteProtection(Xcp_AdrPtrConst Address, uint8 Length);
#endif

/* Memory access functions */
#if (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)
extern Xcp_ErrorCode XcpAppl_MemRead(Xcp_AdrPtr AddrPtrDst, Xcp_AdrPtrConst AddrPtrSrc, uint8 Length, uint8 ProtocolLayerId);
  #if (XCP_CALIBRATION_CAL == STD_ON)
extern Xcp_ErrorCode XcpAppl_MemWrite(Xcp_AdrPtr AddrPtrDst, Xcp_AdrPtrConst AddrPtrSrc, uint8 Length, uint8 ProtocolLayerId);
extern Xcp_ErrorCode XcpAppl_MemWriteMainFunction(uint8 ProtocolLayerId);
  #endif
#endif

/* Seed and Key functions */
#if (XCP_SEED_AND_KEY == STD_ON)
extern uint8         XcpAppl_GetSeed(Xcp_AdrPtr* SeedAdrPtr, uint8 ResourceType, uint8 ProtocolLayerId);
extern Xcp_ErrorCode XcpAppl_Unlock(Xcp_AdrPtrConst KeyPtr, uint8 KeyPartLength, uint8 RemainingKeyLength, uint8* UnlockedResource, uint8 ProtocolLayerId);
#endif

/* Timestamp function */
#if (XCP_TIMESTAMP == STD_ON)
extern uint32 XcpAppl_GetTimestamp(void);
#endif

/* User defined Command function*/
#if (XCP_COMMAND_USER_CMD == STD_ON)
extern Xcp_ErrorCode XcpAppl_UserCmd(const uint8* XcpCmdPtr, uint8 CmdLength, uint8* XcpResPtr, uint8* ResLength, uint8 ProtocolLayerId);
#endif

#define XCP_STOP_SEC_CALLOUT_CODE
#include "Xcp_MemMap.h"


#endif   /* #ifndef _XCP_CBK_H */

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     14.07.2015 BSH4KOR
*   CSCRM00785144;CSCRM00845976;CSCRM00882544;CSCRM00883951;CSCRM00894500;CSCRM0
*   0909142;CSCRM00909836;CSCRM00909837;CSCRM00934565;CSCRM00935701;CSCRM0094456
*   6;CSCRM00785145;CSCRM00882622;CSCRM00883961;CSCRM00902504;CSCRM00902506;CSCR
*   M00902509;CSCRM00934305;CSCRM00949599
* 
* AR40.17.2.0; 0     12.06.2015 BSH4KOR
*   CSCRM00868961;CSCRM00868964;CSCRM00877970;CSCRM00813985;CSCRM00880810;CSCRM0
*   0813998;CSCRM00877803;CSCRM00877437;CSCRM00877155
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874878;CSCRM00847320;CSCRM00798071;CSCRM00845865;CSCRM00792375;CSCRM0
*   0868191;CSCRM00836960;CSCRM00847319
* 
* AR40.17.0.0; 0     03.04.2015 BSH4KOR
*   CSCRM00642435;CSCRM00656399;CSCRM00774556;CSCRM00787368;CSCRM00790704;CSCRM0
*   0791627;CSCRM00791628;CSCRM00792217;CSCRM00792218;CSCRM00792220;CSCRM0079222
*   1;CSCRM00792315;CSCRM00792316;CSCRM00792325;CSCRM00;92326;CSCRM00792327;CSCR
*   M00792381;CSCRM00792541;CSCRM00792542;CSCRM00792586;CSCRM00796541;CSCRM00796
*   542;CSCRM00798129;CSCRM00811572;CSCRM00826907;CSCRM00828094;CSCRM00774569;CS
*   CRM00797886;CSCRM00813329;CSCRM00835835
* 
* AR40.15.2.0; 0     01.12.2014 BSH4KOR
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:Xcp_Cbk$
**********************************************************************************************************************
</BASDKey>*/
