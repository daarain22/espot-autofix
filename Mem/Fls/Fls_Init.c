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
 * $Namespace_:\Comp\Fls$
 * $Class_____:C$
 * $Name______:Fls_Init$
 * $Variant___:AR40.3.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FLS
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fls.h"
#if (FLS_DEV_ERROR_DETECT != FALSE)
    #include "Det.h"
#endif
#include "Fls_Prv.h"


/**
 *********************************************************************
 * Fls_Init(): Init function of the FLS
 *
 * This function initializes the FLS module. It must be called
 * once before the module is used.
 *
 * \param    ConfigPtr: Pointer to flash driver configuration set
 * \return   None
 * \retval
 * \seealso
 * \usedresources
 *********************************************************************
 */
void Fls_Init (const Fls_ConfigType *ConfigPtr)
{
    Fls_Rb_stReturn_ten stReturn_en = FLS_RB_ST_ERROR_E;
    uint8 Fls_CurrentModule_u8 = 0;

    /* Set the initial status Fls */
    Fls_stMain = MEMIF_UNINIT;

    /* Only variant pre-compile is supported */
    if (ConfigPtr != NULL_PTR) {}

    /* Set default mode type */
    Fls_Mode = FLS_DEFAULT_MODE;

   	/* Init order index and backup */
	Fls_Rb_Order_Idx_u8 = 0;
	Fls_Rb_Order_Idx_Backup_u8 = 0;

    /* Execute configured init routines and enable erase/write protection if configured */
    while(Fls_CurrentModule_u8 < FLS_RB_NUM_DEVICES)
    {
        /* Execute configured init routines */
        if(Fls_ConfigTypes_cast[Fls_CurrentModule_u8].Fls_ProgDescriptor_pcst->lldreginit_pfn != NULL_PTR)
        {
            /* Execute HW dependent controller registers if configured */
            stReturn_en = Fls_ConfigTypes_cast[Fls_CurrentModule_u8].Fls_ProgDescriptor_pcst->lldreginit_pfn();
        }

        #if(FLS_DEV_ERROR_DETECT != FALSE)
        /* Check whether the FLS is currently available */
        Fls_Rb_DetCheckBusy(FLS_SID_INIT, Fls_CurrentModule_u8);
        /* FLS_DEV_ERROR_DETECT != FALSE */
        #endif

        /* Check next entry */
        Fls_CurrentModule_u8++;
    }

    /* Reset loop counter */
    Fls_CurrentModule_u8 = 0;

    /* Reset all queue entries */
    while(Fls_CurrentModule_u8 < FLS_RB_QUEUE_SIZE)
    {
        /* Reset fls internal job processing variables */
        Fls_Rb_ResetInternalOrder(Fls_CurrentModule_u8);

        /* Check next entry */
        Fls_CurrentModule_u8++;
    }

    /* Reset job result */
    Fls_JobResult = MEMIF_JOB_OK;

	/* Reset Cancel request status */
	Fls_Rb_stCancel_u8 = FLS_RB_ST_CANCEL_NOT_REQUESTED;

	/* Reset suspend status */
	Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_IDLE_E;

	/* Reset device index for high prio order after suspend */
	Fls_Rb_DevIdxHighPrio_u8 = 0xFF;

    if (stReturn_en == FLS_RB_ST_OK_E)
    {
    	/* Set Fls init state */
        Fls_stMain = MEMIF_IDLE;
    }
}

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
