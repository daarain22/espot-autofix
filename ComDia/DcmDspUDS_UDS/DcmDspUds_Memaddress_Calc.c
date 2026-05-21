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
* $Class_____:C$
* $Name______:DcmDspUds_Memaddress_Calc$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


#include "DcmDspUds_Wmba_Inf.h"
#include "DcmDspUds_Rmba_Inf.h"

#if((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_WRITEMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF))
#include "DcmDspUds_Wmba_Priv.h"
#endif
#if((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_WRITEMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF))
#include "DcmDspUds_Rmba_Priv.h"
#endif

#if ((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)&& ((DCM_CFG_DSP_READMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF)|| \
													 (DCM_CFG_DSP_WRITEMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF)))
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 *********************************************************************************************************************
 * Dcm_GetMemoryInfo : This function is used to calculate the memory address received from
 * 							the tester
 *
 * \param				: dataSize_u8: Size of the memory address or length extracted from addressAndLengthFormatIdentifier
 * 								received from the tester
 * 						  adrReqBuf_pcu8 : 		Pointer to the memoryAddress or memory length in the Dcm Request buffer
 * 						  adrMemAddrLength_pu32 :  pointer to the variable to store the memory address or memory length requested
 * 						  			    by the tester*
 *
 * \retval          None
 * \seealso
 * \usedresources
 **********************************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_GetMemoryInfo(VAR   (uint8,AUTOMATIC) dataSize_u8,
									  P2CONST (uint8,AUTOMATIC,DCM_INTERN_DATA) adrReqBuf_pcu8,
									  P2VAR (uint32,AUTOMATIC,DCM_INTERN_DATA) adrMemAddrLength_pu32)
{
	VAR(uint8,             AUTOMATIC) idxIndex_u8=0;
	VAR(uint32,             AUTOMATIC) dataMemAlFid_u32=0;
	do{
	    /*MR12 RULE VIOLATION: An expression which is the result of a ~ or << operation has been cast to a wider type. MISRA C:2012 Rule-10.8 */
		dataMemAlFid_u32 |= (uint32)(adrReqBuf_pcu8[idxIndex_u8] << ((dataSize_u8-1)*8u));/*Address Length Format Identifier --- ALFID*/
		dataSize_u8--;
		idxIndex_u8++;
	}while(dataSize_u8!=0);
	*adrMemAddrLength_pu32 = dataMemAlFid_u32; /*Store the calculated memory address in to the global variable*/

}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 2     13.11.2013 GIN9COB
*   CSCRM00588368
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.5.0.0; 2     05.12.2012 PJR4KOR
*   QAC Warning fixes
* 
* AR40.5.0.0; 1     26.10.2012 PJR4KOR
*   CSCRM00433821------->After Review updated
* 
* AR40.5.0.0; 0     16.10.2012 PJR4KOR
*   CSCRM00433821--[Dcm] Provide ReadMemoryByAddress / WriteMemoryByAddress
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
