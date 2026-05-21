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
* $Name______:DcmCore_DslDsd_SetP3MaxMonitoring$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/**
 **************************************************************************************************
 * Dcm_SetP3MaxMonitoring : Function called by service to enable the P3 monitoring
 *
 * \param           active TRUE : P3 monitoring required.
 *                         FALSE : P3 monitoring not required.
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void, DCM_CODE) Dcm_SetP3MaxMonitoring (VAR(boolean,AUTOMATIC) active)
{
    /* Assign the bit depending on the application */
    Dcm_DsldGlobal_st.flgMonitorP3timer_b = active;

#if(DCM_CFG_KWP_ENABLED != DCM_CFG_OFF)
    /*MR12 RULE VIOLATION: The is required for implementation*/
   if(((DCM_IS_KWPPROT_ACTIVE() != FALSE) && (active == FALSE)))
    {
        /* Stop the communication if application wants to stop P3 monitoring */
       /*MR12 RULE VIOLATION: The is required for implementation*/
        Dcm_DsldGlobal_st.flgCommActive_b = FALSE;
    }
#endif

}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.8.0.0; 2     25.07.2014 GET1COB
*   CSCRM00697150
* 
* AR40.8.0.0; 1     25.03.2014 PJR4KOR
*   CSIS102288.0898.016
* 
* AR40.8.0.0; 0     13.03.2014 CRA4KOR
*   CSCRM00626780
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 2     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 1     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.7.0.0; 0     21.08.2013 GET1COB
*   CSCRM00533935: [Dcm] Support Multicore Usage
*   
*   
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
