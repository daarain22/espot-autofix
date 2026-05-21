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
* $Name______:DcmCore_DslDsd_SetServiceTable$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_SetActiveServiceTable : API used to set the new service table from the application
 *
 *
 * \param           Sid_tableid_u8: new Sid table to going to set
 *
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */

FUNC(Std_ReturnType,DCM_CODE) Dcm_SetActiveServiceTable(VAR(uint8,AUTOMATIC) Sid_tableid_u8)
{
    VAR(Std_ReturnType,AUTOMATIC) dataReturnValue_u8;

    /* check Sid table id is in valid range */
    if(DCM_CFG_NUM_SID_TABLE > Sid_tableid_u8 )
    {
        /* if the session active is non-default session then go to default session */
        if( Dcm_DsldGlobal_st.idxActiveSession_u8 != DCM_DEFAULT_SESSION_IDX )
        {
			/* Call SchM_Switch function */
#if (DCM_CFG_DSP_DIAGNOSTICSESSIONCONTROL_ENABLED!=DCM_CFG_OFF)
    #if ((DCM_CFG_RTESUPPORT_ENABLED != DCM_CFG_OFF)&& (DCM_CFG_RTE_VERSION_USED!= DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
			(void)SchM_Switch_Dcm_DcmDiagnosticSessionControl(RTE_MODE_DcmDiagnosticSessionControl_DEFAULT_SESSION);
	#endif
        	/* Call the DcmAppl API to inform application regarding session change */
			(void)DcmAppl_Switch_DcmDiagnosticSessionControl(Dcm_DsldSessionTable_pcu8[DCM_DEFAULT_SESSION_IDX]);
#endif

            /* set the default session and default timing */
            Dcm_SetSesCtrlType(Dcm_DsldSessionTable_pcu8[DCM_DEFAULT_SESSION_IDX]);

        }
        /* set the new sid table id which is given by Application */
        Dcm_DsldGlobal_st.datActiveSrvtable_u8 = Sid_tableid_u8;

        /* get the active service table pointer from Sid table*/
        Dcm_DsldSrvTable_pcst = Dcm_Dsld_Conf_cs.sid_table_pcs[Sid_tableid_u8].ptr_service_table_pcs;

        DCM_DSLD_COOPSCHEDULER_SHIFTINI(Sid_tableid_u8)
        /* call the service initializations of new table */
        Dcm_DsldCallServiceIni(Sid_tableid_u8);

        /* setting of table is successful */
        dataReturnValue_u8 = E_OK;

    }
    else
    {
        /* Report development error "DCM_E_SERVICE_TABLE_OUTOFBOUNDS " to DET module if the DET module is enabled */
        DCM_DET_ERROR(DCM_SETSRVTABLE_ID , DCM_E_SERVICE_TABLE_OUTOFBOUNDS )
        /* setting of table is unsuccessful */
        dataReturnValue_u8 = E_NOT_OK;

    }
    return(dataReturnValue_u8);
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     06.07.2015 PJR4KOR
*   CSCRM00836801
* 
* AR40.9.0.0; 0     20.11.2014 PJR4KOR
*   CSCRM00725114
* 
* AR40.8.0.0; 2     25.07.2014 GET1COB
*   CSCRM00697150
* 
* AR40.8.0.0; 1     02.04.2014 GET1COB
*   CSCRM00645621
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
* AR40.6.0.0; 3     02.05.2013 GET1COB
*   CSCRM00520313:[Dcm] Call DcmAppl_Switch_xxx API always irrespective of 
*   whether RTE support is enabled/disabled
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
