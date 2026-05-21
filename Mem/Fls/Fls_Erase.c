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
 * $Name______:Fls_Erase$
 * $Variant___:AR40.5.0.0$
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


/**
 *********************************************************************
 * Fls_Erase(): Erase one or more complete flash sectors
 *
 * This function erases one or more complete flash sectors
 * depending on the user parameters. The job processing is done
 * within the module's main state and is called cyclically by the
 * system's background. The result of the function indicates
 * whether the order is accepted or not.
 *
 * \param    TargetAddress: Target address
 * \param    Length:        Number of bytes to erase
 * \return   Order acceptance status
 * \retval   E_OK:      Order was accepted
 * \retval   E_NOT_OK:  Order was not accepted
 * \seealso
 * \usedresources
 *********************************************************************
 */
Std_ReturnType Fls_Erase(Fls_AddressType TargetAddress, Fls_LengthType Length)
{
    uint8   Fls_DeviceIdx_u8;                                       /* Device index */
    uint8   Fls_QueueIndex_u8;                                      /* Queue index */

    Fls_Rb_LogSectInfoRet_tst LogicalSecInfo_st;                    /* Logical sector info structure */
    uint32  xAdrStart_u32 = TargetAddress;
    uint32  xNumTempBytes_u32 = Length;

    LogicalSecInfo_st.dSecSize_uo = 0x00;


	/* Get respective module */
    Fls_DeviceIdx_u8 = Fls_Rb_GetDeviceIndex(TargetAddress, Length);

    #if(FLS_DEV_ERROR_DETECT != FALSE)
    /* Check user parameters */
    if((Fls_Rb_DetCheckAdrRange(FLS_SID_ERASE, Fls_DeviceIdx_u8) != E_OK) ||
       (Fls_Rb_DetCheckLength(FLS_SID_ERASE, Fls_DeviceIdx_u8) != E_OK) ||
       (Fls_Rb_DetCheckSector(FLS_SID_ERASE, Fls_DeviceIdx_u8, TargetAddress, Length) != E_OK) ||
       (Fls_Rb_DetCheckInit(FLS_SID_ERASE) != E_OK) ||
       (Fls_Rb_DetCheckBusy(FLS_SID_ERASE, Fls_DeviceIdx_u8) != E_OK))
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

    /* Check if the given size ends at a sector boundary */
    while(xNumTempBytes_u32 > 0)
    {
        LogicalSecInfo_st = Fls_Rb_GetLogSectorInfo(Fls_DeviceIdx_u8, xAdrStart_u32, FLS_RB_GET_LOG_SEC_SIZE_INFO);

        if(xNumTempBytes_u32 >= LogicalSecInfo_st.dSecSize_uo)
        {
            xNumTempBytes_u32 -= LogicalSecInfo_st.dSecSize_uo;
            xAdrStart_u32 += LogicalSecInfo_st.dSecSize_uo;
        }
        else
        {
            return (E_NOT_OK);
        }
    }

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
    Fls_Rb_Order_st[Fls_QueueIndex_u8].adStart_uo      = TargetAddress;
    Fls_Rb_Order_st[Fls_QueueIndex_u8].numBytes_uo     = Length;
    Fls_Rb_Order_st[Fls_QueueIndex_u8].idxDevice_u8    = Fls_DeviceIdx_u8;

    /* Initiate erase job */
    Fls_Rb_Order_st[Fls_QueueIndex_u8].OrderType_en = FLS_RB_ERASE_ORDER_E;

    /* Enable interrupts */
    SchM_Exit_Fls();

    return (E_OK);
}


/**
 *********************************************************************
 * Fls_EraseSectors(): Erase logical sectors
 *
 * This functions erases logical sectors of a configured flash
 * device. Since the order parameters are prepared formerly,
 * no function parameters are necessary. The user length
 * will be rounded up to the next full sector boundary since
 * only complete flash sectors can be erased.
 *
 * \param   none
 * \return  Status of erase function
 * \retval  FLS_RB_ST_OK_E      : Erasing successfully finished
 * \retval  FLS_RB_ST_ERROR_E   : Error occurred
 * \retval  FLS_RB_ST_ERASING_E : Erase in progress
 * \seealso
 * \usedresources
 *********************************************************************
 */
Fls_Rb_stReturn_ten Fls_Rb_EraseSectors(void)
{
    Fls_Rb_stReturn_ten                    stRet_en = FLS_RB_ST_ERASING_E;
    static Fls_Rb_stLldCurrDoneRet_tst     stLLDRet_st;
    Fls_AddressType                        adStartNext_uo;
    stLLDRet_st.stRet_en = FLS_RB_ST_ERASING_E;

    /* Call the low level erase function in order to erase at least one single logical sector */
    /* The LLD can decide how many logical sectors can be erased at once */
    stLLDRet_st = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].
				Fls_ProgDescriptor_pcst->erase_pfn();

    /* Check whether the LLD is done */
    if(stLLDRet_st.stRet_en == FLS_RB_ST_OK_E)
    {
        /* At least one logical sector was erased, calculate start address of next one */
        adStartNext_uo = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo + stLLDRet_st.DoneBytes_uo;

        /* Check if new start address is still within one sector of the corresponding bank */
        if(adStartNext_uo < (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo +
							 Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo))
        {
            /* Increment start address by the sector size */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo = adStartNext_uo;

			/* Decrement number of bytes to erase */
			Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo -= stLLDRet_st.DoneBytes_uo;

            /* Reset return value in order to be called again */
            stRet_en = FLS_RB_ST_ERASING_E;
        }
        else
        {
            /* Reset return value in order to be called again */
            stRet_en = FLS_RB_ST_OK_E;
        }
    }
    else
    {
		/* Check for errors */
        if(stLLDRet_st.stRet_en != FLS_RB_ST_ERASING_E)
        {
            /* Set the return value */
            stRet_en = FLS_RB_ST_ERROR_E;
        }
    }

    return stRet_en;
}

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
