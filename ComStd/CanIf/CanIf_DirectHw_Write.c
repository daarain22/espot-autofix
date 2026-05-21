/* FC_FileVariationPoint_START */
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
* $Namespace_:\Comp\CanIf$
* $Class_____:C$
* $Name______:CanIf_DirectHw_Write$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanIf_Priv.h"

/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */
/*******************************************************************************************************************************************************************/
/* Function name    : CanIf_DirectHw_Write                                                                       
   Syntax           : FUNC(Std_ReturnType, CANIF_CODE) CanIf_DirectHw_Write (P2VAR(uint32, AUTOMATIC, CANIF_APPL_DATA) p_tx_data_buff_u32,
                                                                             VAR(uint32, AUTOMATIC) data_len_u32,
                                                                             P2VAR(rba_CanDirectHWInfo_o, AUTOMATIC, CANIF_APPL_DATA) hw_info_po)   
 Description      : This service initiates a request for direct HW write for CAN L-PDU specified by the CanTxPduId    
 Parameter        : p_tx_data_buff_u32, data_len_u32, hw_info_pco   
 Return value     : E_OK / E_NOT_OK                                 

 Notes:
 - This is not an AUTOSAR function.
 - This function must be AS FAST AS POSSIBLE.
 - The only check perofmed is to avoid sending data while CAN Drv not confirmed "running"  (Device mode == STARTED)
   More background info:
    XCP is the only user of this. Not checking if CAN iF is "online" is acceptable because:
    - XCP is used only in diagnose environment (not in "drive software"
    - there are scenarios where the XCP diag data is actually expected as fast as possible, 
    thus may actually be desirable to send before BSWM goes online
********************************************************************************************************************************************************************/
#if (CANIF_DIRECT_HW_WRITE == STD_ON)


#define CANIF_START_SEC_CODE_FAST 
#include "CanIf_MemMap.h"

FUNC(Std_ReturnType, CANIF_CODE) CanIf_DirectHw_Write (P2VAR(uint32, AUTOMATIC, CANIF_APPL_DATA) p_tx_data_buff_u32,
    VAR(uint32, AUTOMATIC) data_len_u32,
    P2VAR(rba_CanDirectHWInfo_o, AUTOMATIC, CANIF_APPL_DATA) hw_info_po)
{
    VAR(uint8,AUTOMATIC) Controller;
    VAR (CanIf_ControllerModeType, AUTOMATIC) DeviceMode_Temp;
    VAR (Std_ReturnType, AUTOMATIC ) Status;

   /*Make a local copy of Device Mode. Try to get the CAN Drv controller state*/
    #if(CANIF_VARIANT_INFO == 1)
    Controller = CanIf_TxPduConfig_0[hw_info_po->swPduHandle].ControllerRefId;
    DeviceMode_Temp = CanIf_ControllerState_0[Controller].DeviceMode;
    #else
    Controller = CanIf_ConfigSetPtr->TxPduConfig[hw_info_po->swPduHandle].ControllerRefId;
    DeviceMode_Temp = CanIf_ConfigSetPtr->CtrlStatePtr[Controller].DeviceMode;
    #endif

  if (CANIF_CS_STARTED == DeviceMode_Temp) 
    {
    Status = rba_Can_DirectHw_Write (p_tx_data_buff_u32, data_len_u32, hw_info_po);
    }
  else 
  {
    Status = E_NOT_OK;
  }
   
    return Status;
}
#define CANIF_STOP_SEC_CODE_FAST
#include "CanIf_MemMap.h"

#endif

/* FC_FileVariationPoint_END */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00784039;CSCRM00892934;CSCRM00893937;CSCRM00894635;CSCRM00934603;CSCRM0
*   0832240;CSCRM00882025;CSCRM00882331;CSCRM00902183;CSCRM00910861;CSCRM0093820
*   1;CSCRM00947770
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00893279;CSCRM00835761;CSCRM00878627;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00699825;CSCRM00850625;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     01.04.2015 BSH4KOR
*   CSCRM00823532;CSCRM00782054;CSCRM00774551;CSCRM00797886;CSCRM00835835
* 
* AR40.16.2.0; 0     12.03.2015 BSH4KOR
*   CSCRM00788996	[ComStd][CanIf] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
*   CSCRM00778731	[CanIf] Add validation check for PduLength
* 
* AR40.16.0.0; 1     13.01.2015 BSH4KOR
*   CSCRM00766604	[ComStd4.0_CanIf_CanSm]: Fix all the BCT errors & warnings in 
*   Problems Log for ComSrv modules
*   CSCRM00752788	[ComStd][CanIf] provide XCP direct HW write access
*   CSCRM00752781	[ComStd][CanIf 4.0] - PDU for XCP shall have no DLC check --> 
*   Validator
*   CSCRM00763480	[ComStd][CanIf] Update doors specifications for Aspice 
*   compliant
*   CSCRM00762010	[ComStd][CanIf]: "null evaluation" error for optional enum 
*   values in AEEE-Pro tool
*   CSCRM00723839	[ComStd][CanIf] change DEM errors to DET according to AR4.0.3
*   CSCRM00752772	[CanStack] <UL>_CanIfRxIndication PduInfoType->SduDataPtr 
*   shall be aligned to 4 byte
*   CSCRM00763684	[ComStd][CanIf] Direct Hardware Access for a faster XCP 
*   Transmit
*   CSCRM00766092	[CanIf 4.0]Stack overflow of BCT happens during code 
*   generation when the CanId range exceeds the value of 1052
*   CSCRM00763718	[CanIf & Xcp] CanIf_Xcp_Aspects.ext file shall be updated.
*   CSCRM00759939	[CUBAS_CanIf]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
*   CSCRM00637819	[ComStd][CanIf] validation error missing for CanIds
*   CSCRM00759288	[ComStd][CanIf]: Data output declaration in BAMF
*   CSCRM00769009	[Comstack/CanIf] BASIC CAN-FD reception doesn't work
*   CSCRM00752755	[ComStd][CanIf] INPUT_VALIDATION fails for not generated Id's
*   CSCRM00766065	[CanIf 4.0] rba_ArxmlGen_validate throws error when 
*   calibration is supported
*   CSCRM00723808	[ComStd]NISSAN XHk2: VC: CAN bus off detection
* 
* AR40.16.0.0; 0     13.01.2015 BSH4KOR
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
