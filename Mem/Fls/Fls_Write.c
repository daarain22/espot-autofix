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
 * $Name______:Fls_Write$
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
 * Fls_Write(): Write one or more complete flash pages
 *
 * This function programs one or more complete flash pages
 * depending on the user parameters. The job processing is done
 * within the module's main state and is called cyclically by the
 * system's background. The result of the function indicates
 * whether the order is accepted or not.
 *
 * \param    TargetAddress:     Target address
 * \param    SourceAddressPtr:  Source address pointer
 * \param    Length:            Number of bytes to program
 * \return   Order acceptance status
 * \retval   E_OK:      Order was accepted
 * \retval   E_NOT_OK:  Order was not accepted
 * \seealso
 * \usedresources
 *********************************************************************
 */
Std_ReturnType Fls_Write (Fls_AddressType TargetAddress,
                          const uint8* SourceAddressPtr,
                          Fls_LengthType Length)
{
    uint8   Fls_DeviceIdx_u8;                                       /* Device index */
    uint8   Fls_QueueIndex_u8;                                      /* Queue index */

    #if (FLS_RB_ROBUST_PROG_STATUS_API != FALSE)
    uint16  counter;
    #endif

	/* Get respective device */
    Fls_DeviceIdx_u8 = Fls_Rb_GetDeviceIndex(TargetAddress, Length);

    #if(FLS_DEV_ERROR_DETECT != FALSE)
    /* Check user parameters and fls readiness */
    if((Fls_Rb_DetCheckAdrRange(FLS_SID_WRITE, Fls_DeviceIdx_u8) != E_OK) ||
       (Fls_Rb_DetCheckLength(FLS_SID_WRITE, Fls_DeviceIdx_u8) != E_OK) ||
       (Fls_Rb_DetCheckInit(FLS_SID_WRITE) != E_OK) ||
       (Fls_Rb_DetCheckBusy(FLS_SID_WRITE, Fls_DeviceIdx_u8) != E_OK) ||
       (Fls_Rb_DetCheckAdrPtr(FLS_SID_WRITE, SourceAddressPtr) != E_OK) ||
       (Fls_Rb_DetCheckAdrAlignment(FLS_SID_WRITE, Fls_DeviceIdx_u8, TargetAddress) != E_OK))
    {
        return (E_NOT_OK);
    }
    #else
    /* Check at least for invalid user parameters to avoid critical array accesses */
    if((Fls_DeviceIdx_u8 == FLS_RB_ST_ADDR_ERR_E) || (Fls_DeviceIdx_u8 == FLS_RB_ST_LENGTH_ERR_E) ||
      ((TargetAddress %  Fls_ConfigTypes_cast[Fls_DeviceIdx_u8].Fls_SectorDescriptor_pcst->Fls_PageSize_u32) != 0))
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
    Fls_Rb_Order_st[Fls_QueueIndex_u8].adStart_uo            = TargetAddress;
    Fls_Rb_Order_st[Fls_QueueIndex_u8].Buffer_un.Write_pcu8	 = SourceAddressPtr;
    Fls_Rb_Order_st[Fls_QueueIndex_u8].numBytes_uo           = Length;
    Fls_Rb_Order_st[Fls_QueueIndex_u8].idxDevice_u8          = Fls_DeviceIdx_u8;

    /* Check for misaligned bytes */
    Fls_Rb_Order_st[Fls_QueueIndex_u8].numBytesMisAlign_uo =
											Fls_Rb_Order_st[Fls_QueueIndex_u8].numBytes_uo %
												Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_QueueIndex_u8].idxDevice_u8].
													Fls_SectorDescriptor_pcst->Fls_PageSize_u32;

    /* Decrement number of bytes to program within first page */
    Fls_Rb_Order_st[Fls_QueueIndex_u8].numBytes_uo -= Fls_Rb_Order_st[Fls_QueueIndex_u8].numBytesMisAlign_uo;


    /* Backup the current word-line for robust programming */
    #if (FLS_RB_ROBUST_PROG_STATUS_API != FALSE)
    /* Reset the word-line error bit for a new order */
    Fls_Rb_WordLineError_b = FALSE;

    /* Calculate the already programmed bytes within the current word-line */
    Fls_Rb_ValidBytes_u32 = Fls_Rb_Order_st[Fls_QueueIndex_u8].adStart_uo % RBA_FLS_WORDLINE_SIZE;

    /* Calculate the start address of the current word-line */
    Fls_Rb_WordLineAddress_u32 = Fls_Rb_Order_st[Fls_QueueIndex_u8].adStart_uo - Fls_Rb_ValidBytes_u32;

    /* Backup the content of the current word-line */
    for (counter = 0; counter < (Fls_Rb_ValidBytes_u32 / 4); counter++)
    {
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash access */
        Fls_Rb_RobustProgBuffer_u32[counter] = *(uint32*)(Fls_Rb_WordLineAddress_u32 + (counter * 4));
    }
    #endif


    /* Check the amount of bytes to be written in one cycle call of the Fls main function */
    if(Fls_Mode == MEMIF_MODE_SLOW)
    {
        /* Set slow mode configuration */
        Fls_NumBytesMaxWrite_u32 = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_QueueIndex_u8].idxDevice_u8].
										Fls_ConfDescriptor_pcst->Fls_WriteNormalMode_u32;
    }
    else
    {
        /* Set fast mode configuration */
        Fls_NumBytesMaxWrite_u32 = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_QueueIndex_u8].idxDevice_u8].
										Fls_ConfDescriptor_pcst->Fls_WriteFastMode_u32;
    }

    /* Initiate write job */
    Fls_Rb_Order_st[Fls_QueueIndex_u8].OrderType_en = FLS_RB_WRITE_ORDER_E;

    /* Enable interrupts */
    SchM_Exit_Fls();

    return (E_OK);
}


/**
 *********************************************************************
 * Fls_Rb_WritePage(): Write one page of data using aligned data
 *
 * This function has to be called cyclically until the programming
 * of pages has finished. Since the order parameters
 * are prepared formerly, no function parameters are necessary.
 *
 * \param    none
 * \return   Result of the function
 * \retval   FLS_RB_ST_OK:          Page was programmed successfully
 * \retval   FLS_RB_ST_PROGRAMMING: LLD is still programming
 * \retval   FLS_RB_ST_ERROR:       An error occurred
 * \seealso
 * \usedresources
 *********************************************************************
 */
Fls_Rb_stReturn_ten Fls_Rb_WritePages(void)
{
    Fls_Rb_stReturn_ten  stRet_en   = FLS_RB_ST_PROGRAMMING_E;      /* return type */
    static Fls_Rb_stLldCurrDoneRet_tst stLLDRet_st;                 /* Fls Lld return type */

    /* Call LLD in order to program at least one single page */
    stLLDRet_st = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].
					Fls_ProgDescriptor_pcst->program_pfn();

    /* Check return type */
    if(stLLDRet_st.stRet_en == FLS_RB_ST_OK_E)
    {
        /* Programming of various pages has finished, decrement number of bytes to program */
        Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo -=
                                    stLLDRet_st.DoneBytes_uo;

        /* Increment target address */
        Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo +=
                                    stLLDRet_st.DoneBytes_uo;

        /* Increment user data pointer */
        Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8 +=
                                    stLLDRet_st.DoneBytes_uo;

        /* Return success status */
        stRet_en = FLS_RB_ST_OK_E;
    }
    else
    {
        /* Check for errors */
        if(stLLDRet_st.stRet_en != FLS_RB_ST_PROGRAMMING_E)
        {
            /* Error handling */
            stRet_en = FLS_RB_ST_ERROR_E;
        }
    }

    return stRet_en;
}


/**
 *********************************************************************
 * Fls_Rb_WriteMisalignedData(): Write a single page using misaligned
 *                               user data
 *
 * This function has to be called cyclically until the programming
 * of one single page has finished. Since the order parameters
 * are prepared formerly, no function parameters are necessary.
 * Prepare the buffer with Misaligned data and fill rest with erase
 * pattern for the last pageOnly misaligned data is being used to be programmed.
 *
 * \param    none
 * \return   Result of the function
 * \retval   FLS_RB_ST_OK:          Page was programmed successfully
 * \retval   FLS_RB_ST_PROGRAMMING: LLD is still programming
 * \retval   FLS_RB_ST_ERROR:       An error occurred
 * \seealso
 * \usedresources
 *********************************************************************
 */
Fls_Rb_stReturn_ten Fls_Rb_WriteMisalignedData(void)
{
    Fls_Rb_stReturn_ten  stRet_en = FLS_RB_ST_PROGRAMMING_E;            /* Return type  */
    static Fls_Rb_stLldCurrDoneRet_tst    stLLDRet_st;                  /* Return type of Lld */
    uint32  cntBytes_u32;                                           	/* Byte counter */

	/* Check whether polling mode is already active or not */
    if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b == FALSE)
    {
        /* Fill up the local data buffer with the misaligned data */
        for(cntBytes_u32=0; cntBytes_u32 < Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesMisAlign_uo; cntBytes_u32++)
        {
            /* Copy misaligned data bytes */
            /* MISRA RULE 11.4 VIOLATION: Cast necessary for byte wise access */
            *(((uint8*)(&Fls_dMisalignProgBuffer_u32[0])) + cntBytes_u32) = *(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8 + cntBytes_u32);
        }

        /* Fill up the rest of the local buffer using the erase pattern */
        for(cntBytes_u32 = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesMisAlign_uo;
           (cntBytes_u32 < Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].
                                                                   Fls_SectorDescriptor_pcst->Fls_PageSize_u32);
            cntBytes_u32++)
        {
            /* Copy erase pattern */
            /* MISRA RULE 11.4 VIOLATION: Cast necessary for byte wise access */
            *(((uint8*)(&Fls_dMisalignProgBuffer_u32[0])) + cntBytes_u32) =
                (uint8)Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_ErasedValue_u32;
        }

        /* No. of misaligned bytes can be made zero since they are now filled into the local buffer */
        Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesMisAlign_uo = 0;

        /* Set the number of bytes indicating Lld to program the last page with misaligned data */
        Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo =
            Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].
                Fls_SectorDescriptor_pcst->Fls_PageSize_u32;

        /* Update the address of the misaligned Program Buffer */
        /* MISRA RULE 11.4 VIOLATION: Cast necessary for byte wise access */
        Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8 = (uint8*)&Fls_dMisalignProgBuffer_u32[0];
    }

    /* Call LLD in order to program one single page */
	stLLDRet_st = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].
			        Fls_ProgDescriptor_pcst->program_pfn();

    /* Check return type */
    if(stLLDRet_st.stRet_en == FLS_RB_ST_OK_E)
    {
        /* Reset number of bytes to be programmed  after Lld returns success */
		Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo = 0;

		/* Return success status */
        stRet_en = FLS_RB_ST_OK_E;
    }
    else
    {
        /* Check for errors */
        if(stLLDRet_st.stRet_en != FLS_RB_ST_PROGRAMMING_E)
        {
            /* Error handling */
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
