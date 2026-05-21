/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:H$
* $Name______:DcmDspUds_Dddi_Prot$
* $Variant___:AR40.10.0.0$
* $Revision__:4$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_DDDI_PROT_H
#define _DCMDSPUDS_DDDI_PROT_H



#if ((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_DYNAMICALLYDEFINEIDENTIFIER_ENABLED != DCM_CFG_OFF))

/***************************************** DDDI ******************************************+*/

#define DCM_DEFINITION_BY_ID                (0x01u) /* ISO-subfunction definition */
#define DCM_DEFINITION_BY_MEMORYADDRESS     (0x02u) /* ISO-subfunction definition */
#define DCM_DDDI_CLEAR_DYNAMIC_IDENTIFIER   (0x03u) /* ISO-subfunction definition */

/* Minimum length check for DDDI Define by Memory Address
   1 - Sub- function
   2,3 - DDDI
   4 - Address and Length Format Identifier
   5 - At least one byte of Memory Address
   6 - At least one byte of Memory Size */
#define DCM_DDDI_MEMADDR_MINLEN             (0x06u)

#define DCM_STACK_BUFFER  0u
#define DCM_RAM_BUFFER    1u



typedef struct
{
      uint32 sigPosnBit_u32;                /* Signal Position */
      uint32 sigDataSize_u32;               /* DID Data Size in bits */
}Dcm_DynamicSignalConfig_tst;


#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern CONST(Dcm_DddiMainConfig_tst, DCM_CONST) Dcm_DDDIBaseConfig_cast[];
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_INIT_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_DynamicSignalConfig_tst, DCM_VAR) Dcm_DynamicSignalConfig_cast[];
#define DCM_STOP_SEC_VAR_INIT_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern FUNC(uint16,DCM_CODE) Dcm_DddiCalculateTableSize_u16(void);
FUNC(void,DCM_CODE) Dcm_DddiResetCompleteContext(P2VAR(Dcm_DddiIdContext_tst, AUTOMATIC,DCM_INTERN_DATA) adrContext_pst);
FUNC(void,DCM_CODE) Dcm_DddiResetProcessingInfoInContext(P2VAR(Dcm_DddiIdContext_tst,AUTOMATIC,DCM_INTERN_DATA) adrPtrToContext_pst);


FUNC(Std_ReturnType,DCM_CODE) Dcm_DddiReadById_u8(P2CONST(Dcm_DddiDefId_tst,AUTOMATIC,DCM_INTERN_CONST) adrRecord_pst,
                                                  P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) adrLength_pu16,
                                                  P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) adrData_pu8);

FUNC(Std_ReturnType,DCM_CODE) Dcm_DddiRead_u8(P2CONST(Dcm_DddiMainConfig_tst,AUTOMATIC,DCM_INTERN_CONST) adrConfig_pcst,
                                            P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) adrData_pu8);

FUNC(Std_ReturnType,DCM_CODE) Dcm_DddiGetLen_u8(P2CONST(Dcm_DddiMainConfig_tst,AUTOMATIC,DCM_INTERN_CONST) adrConfig_pcst,
                                              P2VAR(uint32,AUTOMATIC,DCM_INTERN_DATA) adrLen_pu32);

FUNC(Std_ReturnType,DCM_CODE) Dcm_DddiGetCondition_u8(P2CONST(Dcm_DddiMainConfig_tst,AUTOMATIC,DCM_INTERN_CONST) adrConfig_pcst,
                                                    P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) dataNegRespCode_u8);

FUNC(Std_ReturnType,DCM_CODE) Dcm_DspGetIndexOfDDDI_u8(VAR(uint16,AUTOMATIC) dataDid_u16, P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) idxIndex_u16);

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_DDDI_MIN_LENGTH (1u)

typedef enum
  {
    DCM_DDDI_IDLE,
    DCM_DDDI_NEGRESP,
    DCM_DDDI_GETLENGTH,
    DCM_DDDI_GETSUPPORT,
    DCM_DDDI_SENDRESP
  }
Dcm_DddiServiceStatus_ten;
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_DddiServiceStatus_ten ,DCM_VAR)   Dcm_DspStDddi_en;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR (Dcm_OpStatusType, DCM_VAR) Dcm_DspDddidOpStatus_u8;	/* Variable to store the opstatus*/
#define DCM_STOP_SEC_VAR_CLEARED_8/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
typedef enum
  {
    DCM_DDDI_DEFINE_BY_ID_INIT,
    DCM_DDDI_DEFINE_BY_ID_GETINDEX,
    DCM_DDDI_DEFINE_BY_ID_GETSUPPORT,
    DCM_DDDI_DEFINE_BY_ID_GETLENGTH
  } Dcm_DddiDefineById_ten;

#define DCM_DDDI_DEFINE_BY_ID_BLOCKLENGTH (4u)
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_DddiDefineById_ten,DCM_VAR) Dcm_stAddIdRecords_en;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(uint16 ,DCM_VAR) Dcm_AddIdCurrentBlockIndex_u16;
#define DCM_STOP_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR (uint32,DCM_VAR) Dcm_AddIdCurrentLength_u32;
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_CODE) Dcm_DcmDddiAddIdRecords_u8( VAR(uint16,AUTOMATIC)nrBlocks_u16,
                                                        VAR(uint16,AUTOMATIC)nrCurrentlyDefinedRecords_u16,
                                                        P2CONST(uint8,AUTOMATIC,DCM_INTERN_CONST) adrSourceBuffer_pcu8,
                                                        P2VAR(Dcm_DddiRecord_tst,AUTOMATIC,DCM_INTERN_DATA) adrRecord_pst,
                                                        P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) dataNegRespCode_u8,
                                                        VAR (uint16,AUTOMATIC) idxIndex_u16,
                                                        VAR (Dcm_MsgLenType,AUTOMATIC) nrResponseBufferLen_u32
                                                       );
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

typedef enum
  {
    DCM_DDDI_DEFINE_BY_MEM_INIT,
    DCM_DDDI_DEFINE_BY_MEM_GETSUPPORT
  } Dcm_DddiDefineByMem_ten;
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_DddiDefineByMem_ten,DCM_VAR) Dcm_stAddMemRecords_en;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_16/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(uint16 ,DCM_VAR) Dcm_AddMemCurrentBlockIndex_u16;
#define DCM_STOP_SEC_VAR_CLEARED_16/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_CODE) Dcm_DcmDddiAddMemRecords_u8(VAR(uint16,AUTOMATIC)nrBlocks_u16,
                                                        VAR(uint16,AUTOMATIC)nrCurrentlyDefinedRecords_u16,
                                                        P2CONST(uint8,AUTOMATIC,DCM_INTERN_CONST) adrSourceBuffer_pcu8,
                                                        P2VAR(Dcm_DddiRecord_tst,AUTOMATIC,DCM_INTERN_DATA) adrRecord_pst,
                                                        P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) dataNegRespCode_u8,
                                                        VAR(uint8,AUTOMATIC)nrBytesForAddress_u8,
                                                        VAR(uint8,AUTOMATIC)nrBytesForLength_u8,
                                                        VAR (uint16,AUTOMATIC) idxIndex_u16,
                                                        VAR (Dcm_MsgLenType,AUTOMATIC) nrResponseBufferLen_u32);
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif   /* _DCMDSPUDS_DDDI_PROT_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 4     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 3     02.07.2015 CRA4KOR
*   CSCRM00577882
* 
* AR40.10.0.0; 2     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.10.0.0; 1     17.04.2015 YPR5KOR
*   CSCRM00788967
* 
* AR40.10.0.0; 0     13.02.2015 GET1COB
*   CSCRM00764131
* 
* AR40.9.0.0; 0     20.11.2014 PJR4KOR
*   CSCRM00725114
* 
* AR40.8.0.0; 0     14.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.7.0.0; 5     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 4     13.11.2013 GIN9COB
*   CSCRM00588368
* 
* AR40.7.0.0; 3     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
