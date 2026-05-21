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
 * $Name______:Fls_Rb_BlankCheck$
 * $Variant___:AR40.2.1.0$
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
#include "SchM_Fls.h"
#if (FLS_DEV_ERROR_DETECT != FALSE)
    #include "Det.h"
#endif
#include "Fls_Prv.h"


#if (FLS_RB_BLANK_CHECK_API != FALSE)
/**
 *********************************************************************
 * Fls_Rb_BlankCheck(): Check for erase pattern
 *
 * Check for the erase pattern within the given address area.
 *
 * \param    TargetAddress : Start address of address area to be checked
 * \param    DestAddressPtr: Only needed for External Qspi Flash,
 *                           NULL_PTR passed for other devices
 * \param    Length        : Number of bytes to be checked
 * \return   Result of the erase pattern search
 * \retval   E_OK    :  Order was accepted
 * \retval   E_NOT_OK:  Order was not accepted
 *
 * \seealso
 * \usedresources
 *********************************************************************
 */
Std_ReturnType Fls_Rb_BlankCheck(Fls_AddressType TargetAddress,
                                         uint8* DestAddressPtr,
                                         Fls_LengthType Length)
{
    uint8   Fls_DeviceIdx_u8;                                       /* Device index */
    uint8   Fls_QueueIndex_u8;                                      /* Queue index */

    /* Get respective device */
    Fls_DeviceIdx_u8 = Fls_Rb_GetDeviceIndex(TargetAddress, Length);

    #if(FLS_DEV_ERROR_DETECT != FALSE)
    /* Check user parameters and fls readiness */
    if((Fls_Rb_DetCheckAdrRange(FLS_SID_READ, Fls_DeviceIdx_u8) != E_OK) ||
       (Fls_Rb_DetCheckLength(FLS_SID_READ, Fls_DeviceIdx_u8) != E_OK) ||
       (Fls_Rb_DetCheckBusy(FLS_SID_READ, Fls_DeviceIdx_u8) != E_OK) ||
       (Fls_Rb_DetCheckInit(FLS_SID_READ) != E_OK))
    {
        return (E_NOT_OK);
    }
    #else
    /* Check at least for invalid user parameters to avoid critical array accesses */
    if((Fls_DeviceIdx_u8 == FLS_RB_ST_ADDR_ERR_E) || (Fls_DeviceIdx_u8 == FLS_RB_ST_LENGTH_ERR_E))
    {
        return (E_NOT_OK);
    }
    /* FLS_DEV_ERROR_DETECT == STD_ON */
    #endif

    /* Set queue index to the default value */
    Fls_QueueIndex_u8 = Fls_DeviceIdx_u8;

	/* Disable interrupts */
    SchM_Enter_Fls();

    /* Check the queue availability immediately with interrupts being locked */
    if((Fls_Rb_Order_st[Fls_DeviceIdx_u8].OrderType_en == FLS_RB_NO_ORDER_E) &&
	   (Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_IDLE_E))
    {
        /* Set main status to busy independent from other users */
        Fls_stMain = MEMIF_BUSY;
    }
	#if (FLS_CANCEL_API != FALSE)
    /* Check for an active cancel request and whether the order isn't finished yet */
    else if((Fls_Rb_stCancel_u8 == FLS_RB_ST_CANCEL_REQUESTED) &&
            (Fls_Rb_Order_st[Fls_DeviceIdx_u8].OrderType_en != FLS_RB_NO_ORDER_E))
    {
        /* Provide separate cancel queue position */
        Fls_QueueIndex_u8 = FLS_RB_CANCEL_IDX;
    }
	/* FLS_CANCEL_API */
	#endif
	#if (FLS_RB_SUSPEND_API != FALSE)
	/* Check for the suspend to be finished and for an empty queue entry */
    else if((Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_ACC_AND_EXEC_ORDERS_E) &&
            (Fls_Rb_Order_st[FLS_RB_SUSPEND_IDX].OrderType_en == FLS_RB_NO_ORDER_E) &&
            (Fls_DeviceIdx_u8 == Fls_Rb_DevIdxHighPrio_u8))
	{
		/* Set queue index to special suspend position */
		Fls_QueueIndex_u8 = FLS_RB_SUSPEND_IDX;

		/* Set main status to busy independent from other users */
        Fls_stMain = MEMIF_BUSY;
	}
	/* FLS_RB_SUSPEND_API */
	#endif
    else
    {
        /* Enable interrupts */
        SchM_Exit_Fls();

        return (E_NOT_OK);
    }

	/* Only one user is allowed to use the Fls_JobResult functionality. All other users have to use callbacks instead */
	if(Fls_ConfigTypes_cast[Fls_DeviceIdx_u8].Fls_ProgDescriptor_pcst->
	                                                Fls_JobEndNotification_pfn == NULL_PTR)
	{
		/* Set Fls job result */
		Fls_JobResult = MEMIF_JOB_PENDING;
	}

    /* Save user parameters */
    Fls_Rb_Order_st[Fls_QueueIndex_u8].adStart_uo           = TargetAddress;
    Fls_Rb_Order_st[Fls_QueueIndex_u8].Buffer_un.Read_pu8   = DestAddressPtr;
    Fls_Rb_Order_st[Fls_QueueIndex_u8].numBytes_uo          = Length;
    Fls_Rb_Order_st[Fls_QueueIndex_u8].idxDevice_u8         = Fls_DeviceIdx_u8;

    /* Check the amount of bytes to be read in one cycle call of the Fls main function */
    if(Fls_Mode == MEMIF_MODE_SLOW)
    {
        /* Set slow mode configuration */
        Fls_NumBytesMaxRead_u32 = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_QueueIndex_u8].idxDevice_u8].
									Fls_ConfDescriptor_pcst->Fls_ReadNormalMode_u32;
    }
    else
    {
        /* Set fast mode configuration */
        Fls_NumBytesMaxRead_u32 = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_QueueIndex_u8].idxDevice_u8].
									Fls_ConfDescriptor_pcst->Fls_ReadFastMode_u32;
    }

	/* Activate current order */
	Fls_Rb_Order_st[Fls_QueueIndex_u8].OrderType_en = FLS_RB_BLANK_CHECK_ORDER_E;

	/* Enable interrupts */
    SchM_Exit_Fls();

    return(E_OK);
}


/**
 *********************************************************************
 * Fls_Rb_CheckErasedValue(): Check for erase pattern
 *
 * This function compares the user data with a configured erase
 * pattern. Contrary to the standard read interface this function
 * calls the blankcheck LLD interface which can react on the
 * different uC specific All-0/All-1 behaviour (ECC).
 *
 * \param    NumBytes               : Number of bytes to check
 * \return   Result of the erase pattern search
 * \retval   FLS_RB_ST_OK_E         : User address area only contains
 *                                    the erase pattern
 *           FLS_RB_ST_ERROR_E      : An error occurred while checking or
 *                                    the user address area contains values
 *                                    different ot the erase pattern
 * \seealso
 * \usedresources
 *********************************************************************
 */
Fls_Rb_stReturn_ten Fls_Rb_CheckErasedValue(Fls_LengthType NumBytes_uo)
{
    Fls_Rb_stReturn_ten stRet_en;                                /* Return type */

    /* Call LLD in order to check for the erase pattern within the address area */
    /* Attention: LLD function is not allowed to change Fls_Rb_Order_st type values */
    stRet_en = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].
				    Fls_ProgDescriptor_pcst->blankcheck_pfn(NumBytes_uo);

    /* Decrement number of bytes that have to be read during the next function call */
    Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo -=
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo;

    /* Increment start address */
    Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo +=
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo;

    /* Increment read address */
    Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Read_pu8 +=
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo;

    return stRet_en;
}

/* FLS_RB_BLANK_CHECK_API */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
