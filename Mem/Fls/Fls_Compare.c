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
 * $Name______:Fls_Compare$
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


#if (FLS_COMPARE_API != FALSE)
/**
 *********************************************************************
 * Fls_Compare(): Compares the given data buffers
 *
 *  This functions compares the content of the given data buffers
 *  and returns the result.
 *
 * \param   SourceAddress       : First data buffer address
 * \param   TargetAddressPtr    : Pointer to second data buffer
 * \param   Length              : Number of bytes to be compared
 * \return
 * \retval  E_OK                : Order was accepted
 * \retval  E_NOT_OK            : User parameters are incorrect or
 *                                Fls is currently busy
 * \seealso
 * \usedresources
 *********************************************************************
 */
Std_ReturnType Fls_Compare(Fls_AddressType SourceAddress,
                           const uint8* TargetAddressPtr,
                           Fls_LengthType Length)
{
    uint8   Fls_DeviceIdx_u8;                                       /* Device index */
    uint8   Fls_QueueIndex_u8;                                      /* Queue index */

    /* MISRA RULE 11.3 VIOLATION: Cast doesn't lead to coercion of right hand    *
     * value, necessary to avoid compiler warning for loss of const disqualifier */
    uint32 xTargetAddress_u32 = (uint32)TargetAddressPtr;

	/* Get respective device */
    Fls_DeviceIdx_u8 = Fls_Rb_GetDeviceIndex(SourceAddress, Length);

	/* Check for DET errors if FLS_DEV_ERROR_DETECT == STD_ON */
    #if(FLS_DEV_ERROR_DETECT != FALSE)
    /* Check user parameters and fls readiness */
    if((Fls_Rb_DetCheckAdrRange(FLS_SID_COMPARE, Fls_DeviceIdx_u8) != E_OK) ||
       (Fls_Rb_DetCheckLength(FLS_SID_COMPARE, Fls_DeviceIdx_u8) != E_OK)   ||
       (Fls_Rb_DetCheckInit(FLS_SID_COMPARE) != E_OK)                       ||
       (Fls_Rb_DetCheckBusy(FLS_SID_COMPARE, Fls_DeviceIdx_u8) != E_OK)     ||
       (Fls_Rb_DetCheckAdrPtr(FLS_SID_COMPARE, TargetAddressPtr) != E_OK))
    {
        return(E_NOT_OK);
    }
    #else
    /* Check at least for invalid user parameters to avoid critical array accesses */
    if((Fls_DeviceIdx_u8 == FLS_RB_ST_ADDR_ERR_E) || (Fls_DeviceIdx_u8 == FLS_RB_ST_LENGTH_ERR_E))
    {
        return (E_NOT_OK);
    }

    /* Check for user passed buffer not to be NULL */
    if(TargetAddressPtr == (uint8*)NULL_PTR)
    {
        return (E_NOT_OK);
    }
    /* FLS_DEV_ERROR_DETECT != FALSE */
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

    /* Save user parameters and reset necessary order structure elements */
    Fls_Rb_Order_st[Fls_QueueIndex_u8].adStart_uo              = SourceAddress;
    /* MISRA RULE 11.3 VIOLATION: Cast doesn't lead to coercion of right hand    *
     * value, necessary to avoid compiler warning for loss of const disqualifier */
    Fls_Rb_Order_st[Fls_QueueIndex_u8].Buffer_un.Read_pu8      = (uint8*)(xTargetAddress_u32);
    Fls_Rb_Order_st[Fls_QueueIndex_u8].numBytes_uo             = Length;
    Fls_Rb_Order_st[Fls_QueueIndex_u8].idxDevice_u8            = Fls_DeviceIdx_u8;

	/* Check the amount of bytes to be read one cycle call of the Fls main function */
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

    /* Initiate compare job */
    Fls_Rb_Order_st[Fls_QueueIndex_u8].OrderType_en = FLS_RB_COMPARE_ORDER_E;

    /* Enable interrupts */
    SchM_Exit_Fls();

    return (E_OK);
}


/**
 *********************************************************************
 * Fls_Rb_CompareData(): Compare certain flash areas
 *
 * This function compares flash areas and returns the result of
 * this comparison.
 *
 * \param    NumBytes               : Number of bytes to check
 * \return   Result of the erase pattern search
 * \retval   FLS_RB_ST_OK_E         : User address area only contains
 *                                    the erase pattern
 *           FLS_RB_ST_ERROR_E      : Compare failed
 * \seealso
 * \usedresources
 *********************************************************************
 */
Fls_Rb_stReturn_ten Fls_Rb_CompareData(Fls_LengthType NumBytes_uo)
{
    Fls_Rb_stReturn_ten stRet_en;                 /* Return type */

    /* Call LLD in order to compare complete address area */
    /* Attention: LLD function is not allowed to change Fls_Rb_Order_st type values */
    stRet_en = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].
					Fls_ProgDescriptor_pcst->compare_pfn(NumBytes_uo);

    /* Decrement number of bytes that have to be read during the next function call */
    Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo -= NumBytes_uo;

    /* Increment start address */
    Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo += NumBytes_uo;

    /* Increment read address */
    Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Read_pu8 += NumBytes_uo;

    return stRet_en;
}

/* FLS_COMPARE_API */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
