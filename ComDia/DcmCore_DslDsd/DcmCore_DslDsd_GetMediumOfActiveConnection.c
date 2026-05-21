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
* $Name______:DcmCore_DslDsd_GetMediumOfActiveConnection$
* $Variant___:AR40.10.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"

#if (DCM_CFG_DIAGADAPT_SUPPORT_ENABLED != DCM_CFG_OFF)

/**
 **************************************************************************************************
 * Dcm_GetMediumOfActiveConnection: API to get Medium information(ie.Can,Flexray..etc) available in the ComMChannel the active connection.
 *                                  This is explicitly provided only for DiagAdapt.This should be invoked only by Diagadapt only when new protocol request is received from Tester.
 *
 * \param[out]          ActiveMediumId  : Variable Passed by the Diagadapt to get active Medium information of ComMChannel for the active connection.
 *
 *
 * \retval              E_OK.
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC(Std_ReturnType,DCM_CODE) Dcm_GetMediumOfActiveConnection(CONSTP2VAR(Dcm_DslDsd_MediumType_ten, AUTOMATIC, DCM_APPL_DATA) ActiveMediumId)
{

    VAR(Std_ReturnType,AUTOMATIC) dataReturnVaule_u8;

    /*Get the MediumId of the active connection*/
    *ActiveMediumId = Dcm_active_commode_e[Dcm_DsldConnTable_pcst[Dcm_DsldGlobal_st.nrActiveConn_u8].channel_idx_u8].MediumId;

    dataReturnVaule_u8 = E_OK;

    return(dataReturnVaule_u8);

}

#endif


/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.1; 0     10.08.2015 YPR5KOR
*   CSCRM00965666
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */


