/* BASDKey_start */
/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Deliveries\DGS_MDG1$
 * $Class_____:C$
 * $Name______:DcmAppl_Dcm_ReadMemory$
 * $Variant___:13.05.00_COMMON$
 * $Revision__:1$
 **********************************************************************************************************************
 </BASDKey>*/


#include "DcmDspUds_Rmba_Inf.h"
#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#if ((DCM_CFG_DSP_READMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_DYNAMICALLYDEFINEIDENTIFIER_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_TRANSFERDATA_ENABLED!= DCM_CFG_OFF))


#include "rba_dme.h"
#include "diagadapt.h"

/**
 * @ingroup DCM_TPL
 * DcmAppl_Dcm_ReadMemory: This api will implement Memory read functionality.User Application should add the necessary code to Read the data from the  memory address specified by the tester.\n
 *
 *
 * @param[in]      Rmba_Opstatus : Information on the opstatus\n
 * @param[in]      memoryid	 : Identifier of the memory block\n
 * @param[in]	   memoryaddress : Starting address of the server memory address from which data is to be read\n
 * @param[in]	   datalength	 : Number of bytes in memory data\n
 * @param[out]	   respbuf	 : Data to be read(points to the diagnostic buffer)\n
 *
 * @retval         DCM_READ_OK		: 	read was successful
 *                 DCM_READ_FAILED 	: 	read was not successful
 *		   DCM_READ_PENDING	:	Read is not yet finished
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#include "sia.h"
FUNC(Dcm_ReadMemoryRet_t,DCM_APPL_CODE) DcmAppl_Dcm_ReadMemory(VAR(Dcm_OpStatusType, AUTOMATIC) Rmba_Opstatus,
                                                               VAR(uint8, AUTOMATIC) memoryid,
                                                               VAR(uint32, AUTOMATIC) memoryaddress,
                                                               VAR(uint32, AUTOMATIC) datalength,
                                                               P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) respbuf)
        {
            /* User Application should add the necessary code to Read the data from the memory address specified by the tester */
            VAR(Dcm_ReadMemoryRet_t,AUTOMATIC) retVal;
            PARAM_UNUSED(memoryid);
            if (Rmba_Opstatus==DCM_INITIAL)
            {
                uint8 secLevel_u8=DiagAdapt_GetSecLevel();
                uint16 accprResult_u16=AccPr_ChkAccPermExt(memoryaddress,datalength,ACCPR_ST_READ,(uint16)1<<secLevel_u8);
                if (accprResult_u16==ACCPR_OK_DU16)
                {
                    uint32 dmeRetVal_u32=rba_Dme_Read(memoryaddress,rba_Dme_GetCalPage(),datalength,respbuf,RBA_DME_USER_DIAG);
                    if (dmeRetVal_u32==RBA_DME_ST_FINISHED)
                    {
                        retVal=DCM_READ_OK;
                    }
                    else if (dmeRetVal_u32==RBA_DME_ST_BUSY)
                    {
                        retVal=DCM_READ_PENDING;
                    }
                    else
                    {
                        retVal=DCM_READ_FAILED;
                    }
                }
                else
                {
                    retVal=DCM_READ_FAILED;
                }
            }
            else
            {
                uint32 dmeRetVal_u32=rba_Dme_Read(memoryaddress,rba_Dme_GetCalPage(),datalength,respbuf,RBA_DME_USER_DIAG);
                if (dmeRetVal_u32==RBA_DME_ST_FINISHED)
                {
                    retVal=DCM_READ_OK;
                }
                else if (dmeRetVal_u32==RBA_DME_ST_BUSY)
                {
                    retVal=DCM_READ_PENDING;
                }
                else
                {
                    retVal=DCM_READ_FAILED;
                }
            }
            return(retVal);
        }
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif
