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
* $Namespace_:\Comp\Dcm$
* $Class_____:C_TPL$
* $Name______:DcmAppl_Switch_DcmExecuteReset$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "dcmappl.h"

#include "DcmDspUds_Er_Inf.h"



#include "DcmDspUds_Er_Priv.h"
#include "rba_reset.h"


 /**
 *  @ingroup DCM_TPL
 *  DcmAppl_Switch_DcmExecuteReset :-\n
 *  Notify the application that Dcm shall trigger Ecu Reset soon after this API is called.The application may
 *  do the necessary actions required before reset in this function.The API is called only if RTE is disabled.
 *
 * @param      None
 *
 * @retval     None
 *
 */

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

static VAR(uint8,DCM_VAR) DcmAppl_ResetType_u8;

FUNC(void,DCM_CODE)DcmAppl_Set_ResetType(VAR(uint8,AUTOMATIC) ResetType)
{
       DcmAppl_ResetType_u8 = ResetType;
}

FUNC(void,DCM_APPL_CODE)  DcmAppl_Switch_DcmExecuteReset(void)
 {

     switch(DcmAppl_ResetType_u8)
     {
         case 0x00:  //CB-Reset called from DSC 0x10,0x02
             rba_Reset_Request(RBA_RESET_GRP_CB_E, RBA_RESET_CBPROG_E,(uint32)0x0000);
             break;
         case 0x01:  //Hardreset called from Service 11,01. This value identifies a "hard reset" condition which simulates the power-on start-up sequence typically
             DcmAppl_ResetType_u8 = 0;
             rba_Reset_Request(RBA_RESET_GRP_SB_E, RBA_RESET_POWERON_SIMU_E,(uint32)0x0000);
             break;
         case 0x02:  //keyOffOnReset called from Service 11,02. This value identifies a condition similar to the driver turning the ignition key off and back on.
             DcmAppl_ResetType_u8 = 0;
             rba_Reset_Request(RBA_RESET_GRP_SYC_KL15RST_E, RBA_SYC_RESET_T15,(uint32)0x0000);
             break;
         case 0x60: //SB-Reset called from Service 11,60
             DcmAppl_ResetType_u8 = 0;
             rba_Reset_Request(RBA_RESET_GRP_SB_E, RBA_RESET_RB_PROG_E,(uint32)0x0000);
             break;
         default:
             break;
     }
 }

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"


