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
* $Namespace_:\Comp\Dcm$
* $Class_____:C_TPL$
* $Name______:DcmAppl_Dcm_WriteMemory$
* $Variant___:AR40.5.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Wmba_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)

#include "DcmDspUds_Wmba_Priv.h"


#include "rba_dme.h"
#include "diagadapt.h"

#if (DCM_CFG_DSP_WRITEMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF)

/**
 * @ingroup DCM_TPL
 * Dcm_WriteMemory: This api implements Write to memory functionality.User Application should add the necessary code to write the data in to memory address specified by the tester.\n
 *
 *
 * @param[in]       OpStatus		:	Information on the opstatus\n
 * @param[in]       memoryid		:	Identifier of the memory block\n
 * @param[in]       memoryaddress	:	Starting address of the server memory address to be copied\n
 * @param[in]       datalength		:	Number of bytes in memory data\n
 * @param[in]       reqbuf              :	Data will be written into this buffer(points to the diagnostic buffer).\n
 *
 * @retval      DCM_WRITE_OK	: 	WRITE was successful\n
 *              DCM_WRITE_FAILED: 	WRITE was not successful\n
 *              DCM_WRITE_PENDING:	WRITE is not yet finished\n
 */
 #define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#include "sia.h"

 FUNC(Dcm_WriteMemoryRet_t,DCM_APPL_CODE) DcmAppl_Dcm_WriteMemory(VAR(Dcm_OpStatusType,  AUTOMATIC) Wmba_Opstatus,
 													VAR(uint8,  AUTOMATIC) memoryid,
 													VAR(uint32,  AUTOMATIC) memoryaddress,
 													VAR(uint32,  AUTOMATIC) datalength,
 													P2VAR (uint8,AUTOMATIC,DCM_INTERN_DATA) reqbuf)
{
    /* User Application should add the necessary code to write the data in to memory address specified by the tester */
    VAR(Dcm_WriteMemoryRet_t,AUTOMATIC) retVal = DCM_WRITE_FAILED;
    PARAM_UNUSED(memoryid);
    #if(0)
    //Attetion: with this possible calibration !
         if (Wmba_Opstatus == DCM_INITIAL)
         {
             uint8 secLevel_u8 = DiagAdapt_GetSecLevel();
             uint16 accprResult_u16 = AccPr_ChkAccPermExt(memoryaddress,datalength,ACCPR_ST_WRITE,1<<secLevel_u8);
             if (accprResult_u16==ACCPR_OK_DU16)
             {
                 uint32 dmeRetVal_u32=rba_Dme_Write(memoryaddress,rba_Dme_GetCalPage(),datalength,reqbuf,RBA_DME_USER_DIAG);
                 if (dmeRetVal_u32==RBA_DME_ST_FINISHED)
                 {
                     retVal=DCM_WRITE_OK;
                 }
                 else if (dmeRetVal_u32==RBA_DME_ST_BUSY)
                 {
                     retVal=DCM_WRITE_PENDING;
                 }
                 else
                 {
                     retVal=DCM_WRITE_FAILED;
                 }
             }
             else
             {
                 retVal=DCM_WRITE_FAILED;
             }
         }
         else
         {
             uint32 dmeRetVal_u32=rba_Dme_Write(memoryaddress,rba_Dme_GetCalPage(),datalength,reqbuf,RBA_DME_USER_DIAG);
             if (dmeRetVal_u32==RBA_DME_ST_FINISHED)
             {
                 retVal=DCM_WRITE_OK;
             }
             else if (dmeRetVal_u32==RBA_DME_ST_BUSY)
             {
                 retVal=DCM_WRITE_PENDING;
             }
             else
             {
                 retVal=DCM_WRITE_FAILED;
             }
         }

    #else
    PARAM_UNUSED(Wmba_Opstatus);
    PARAM_UNUSED(memoryaddress);
    PARAM_UNUSED(datalength);
    PARAM_UNUSED(reqbuf);
    #endif
    return(retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif
