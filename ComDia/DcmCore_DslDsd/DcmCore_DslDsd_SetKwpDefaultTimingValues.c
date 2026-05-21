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
* $Name______:DcmCore_DslDsd_SetKwpDefaultTimingValues$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"

#if(DCM_CFG_KWP_ENABLED != DCM_CFG_OFF)

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/**
 **************************************************************************************************
 * Dcm_SetKwpDefaultTimingValues : API to Set the default timings
 * \param           None
 *
 * \retval          None
 *
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_SetKwpDefaultTimingValues(void)
{
    VAR(uint8,AUTOMATIC) idxDefaultTmg_u8;

    /* This API is allowed only for KWP */
    /*MR12 RULE VIOLATION: The is required for implementation*/
    if(DCM_IS_KWPPROT_ACTIVE() != FALSE)
    {
		/* Get the index of the default of timing structure */
		idxDefaultTmg_u8 = Dcm_DsldProtocol_pcst[Dcm_DsldGlobal_st.idxCurrentProtocol_u8].timings_idx_u8;

	    /* To maintain consistency between P2MAX, P3MAX and P2StarMax */
	    SchM_Enter_Dcm_DsldTimer_NoNest();

		/* Set the default timings from configured default time */
		Dcm_DsldTimer_st.dataTimeoutP2max_u32 = Dcm_Dsld_default_timings_acs[idxDefaultTmg_u8].P2_max_u32;
		Dcm_DsldTimer_st.dataTimeoutP3max_u32 = Dcm_Dsld_default_timings_acs[idxDefaultTmg_u8].P3_max_u32;
		/* For KWP P2* max is equal to P3 max */
		Dcm_DsldTimer_st.dataTimeoutP2StrMax_u32 = Dcm_DsldTimer_st.dataTimeoutP3max_u32;

		/* Old P3 max is getting monitored now. Change this to new P3 max */
		DCM_TimerSetNew(Dcm_DsldGlobal_st.dataTimeoutMonitor_u32,Dcm_DsldTimer_st.dataTimeoutP3max_u32)
	    SchM_Exit_Dcm_DsldTimer_NoNest();
    }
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
* AR40.9.0.0; 0     20.11.2014 PJR4KOR
*   CSCRM00725114
* 
* AR40.8.0.0; 1     25.07.2014 GET1COB
*   CSCRM00697150
* 
* AR40.8.0.0; 0     25.03.2014 PJR4KOR
*   CSIS102288.0898.016
* 
* AR40.7.0.0; 4     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 3     23.10.2013 GIN9COB
*   CSCRM00581692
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
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
