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
* $Name______:DcmCore_DslDsd_GetSesCtrlType$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_GetSesCtrlType : API to get the active session id
 * \param           SesCtrlType
 *
 *
 * \retval          active session id
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC( Std_ReturnType, DCM_CODE) Dcm_GetSesCtrlType(CONSTP2VAR(Dcm_SesCtrlType, AUTOMATIC, DCM_APPL_DATA)  SesCtrlType)
{

    /*MR12 RULE VIOLATION: The is required for implementation*/
    if(Dcm_DsldSessionflag_b == TRUE)
    {

    *SesCtrlType = Dcm_DsldSessionTable_pcu8[Dcm_DsldGlobal_st.PreviousSessionIndex];

    }
    else
    {

    *SesCtrlType = Dcm_DsldSessionTable_pcu8[ Dcm_DsldGlobal_st.idxActiveSession_u8];

    }
    return(E_OK);
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 0     17.04.2015 YPR5KOR
*   CSCRM00764132
* 
* AR40.8.0.0; 1     25.07.2014 GET1COB
*   CSCRM00697150
* 
* AR40.8.0.0; 0     25.03.2014 PJR4KOR
*   CSIS102288.0898.016
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 2     23.10.2013 GIN9COB
*   CSCRM00581692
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
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
