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
 * $Namespace_:\Comp\BswM$
 * $Class_____:C$
 * $Name______:BswM_WdgM$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*--------------------------------------------------------------------------*/
/*- Include files                                                          -*/
/*--------------------------------------------------------------------------*/

#include "BswM.h"
#include "BswM_Prv.h"

#ifdef BSWM_WDGM_ENABLED
#if ( BSWM_WDGM_ENABLED == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/*--------------------------------------------------------------------------*/
/*- definition of global functions                                             -*/
/*--------------------------------------------------------------------------*/

/* Function called by BswM to start phase two on a slave core. */
/***********************************************************
* Function name: void BswM_WdgM_RequestPartitionReset( ApplicationType Application )
* Description: Function called by WdgM to request a partition reset.
* Parameter Application :
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_WdgM_RequestPartitionReset
(
   VAR(ApplicationType, AUTOMATIC) Application
)
{

#if ( BSWM_DEBUG == TRUE )
    /*BswM_Prv_ctrInterrupt_u8 used for counting how many times BswM is getting interrupted*/
    BswM_Prv_ctrInterrupt_u8 ++;
#endif /* ( BSWM_DEBUG == TRUE ) */

    /* Is BswM initialized ? */
    if ( FALSE == BswM_Ini_b )
    {
#if ( BSWM_DEV_ERROR_DETECT == TRUE )
		/* DET if the BSW Mode Manager is not initialized.*/
        (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_WDGMREQPRTNRST_API_ID, BSWM_E_NO_INIT );
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
    }
	else
    {
        /* Enter critical section */
        SchM_Enter_BswM( BSWM_SCHM_EXCLSV_AREA );

        /* Store passed Application id in to global variable */
        BswM_Prv_WdgMApp_u8 = Application;

        /* Check for deferred to the processing of the main function of BswM */
        if ( BSWM_IMMEDIATE != BswM_Prv_WdgMAppInfo_st.ReqProcessing_en )
        {
            /* Update deferred request flags. */
            BswM_Prv_Dfrd_WdgMApp_b = TRUE;
        }
        else
        {
            /* Process Immediate request */
            BswM_CalcRule_WdgMRequestPartitionReset(BSWM_IMMEDIATE);

#if ( BSWM_PDUGRPSWT_USED == TRUE )
            BswM_Prv_CalcPduGrpSwt();
#endif /* ( BSWM_PDUGRPSWT_USED == TRUE ) */
        }
        /* Exit critical section */
        SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );
    }

#if ( BSWM_DEBUG == TRUE )
    /* Enter critical section */
    SchM_Enter_BswM( BSWM_SCHM_EXCLSV_AREA );

    if(BswM_Prv_ctrInterrupt_u8 > 1)
    {
        /* If the BswM_Prv_ctrInterrupt_u8 counter value is more than 1 then call function BswM_Prv_InterruptHandler to write into NvM  */
        BswM_Prv_InterruptHandler(BSWM_WDGMREQPRTNRST_API_ID);
    }

    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    BswM_Prv_ctrInterrupt_u8--;
#endif /* ( BSWM_DEBUG == TRUE ) */

    return;
}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_WDGM_ENABLED == TRUE ) */
#endif /* BSWM_WDGM_ENABLED */
/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.8.0.0; 0     29.06.2015 PMR1KOR
 *   CSCRM00893001:Combined Request CSCRM00835549 + fix MISRA 2012 warnings
 * 
 * AR40.6.0.0; 0     11.06.2014 PMR1KOR
 *   CSCRM00631842:ToDo points
 * 
 * AR40.5.0.0; 2     08.01.2014 GJR1KOR
 *   After review for CSCRM00551607 - Interrupt handling in BswM
 * 
 * AR40.5.0.0; 1     15.10.2013 JYD1KOR
 *   CSCRM00582572: Bugfix for Erratas 3700, 3703, 3704 and 3707
 * 
 * AR40.5.0.0; 0     05.09.2013 SIH6KOR
 *   CSCRM00523746: Updated files to support new MemMap concept.
 * 
 * AR40.4.0.0; 4     05.07.2013 GJR1KOR
 *   Updated findings for Interrupt handling
 * 
 * AR40.4.0.0; 3     01.07.2013 GJR1KOR
 *   Updated SD findings and fixes for interrupt handling.
 * 
 * AR40.4.0.0; 2     26.06.2013 PMR1KOR
 *   CSCRM00534886: review findings
 * 
 * AR40.4.0.0; 1     25.06.2013 PMR1KOR
 *   CSCRM00534886: Interrupt lock handling
 * 
 * AR40.4.0.0; 0     27.05.2013 GJR1KOR
 *   CSCRM00486693 : Review findings of BSMM AR40.3.0.0 and additional 
 *   improvements
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
