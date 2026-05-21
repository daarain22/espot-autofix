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
 * $Name______:Fls$
 * $Variant___:AR40.6.0.0$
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


/*
 *********************************************************************
 * Global Variables
 *********************************************************************
 */
/* MISRA RULE 8.5 VIOLATION: This is no function declaration but a variable only with an external linkage*/
MemIf_StatusType Fls_stMain;                    /* Fls main status */
/* MISRA RULE 8.5 VIOLATION: This is no function declaration but a variable only with an external linkage*/
MemIf_JobResultType Fls_JobResult;              /* Result of Fls jobs */
/* MISRA RULE 8.5 VIOLATION: This is no function declaration but a variable only with an external linkage*/
Fls_Rb_Order_tst Fls_Rb_Order_st[FLS_RB_QUEUE_SIZE];   /* Order structure of Fls */
/* MISRA RULE 8.5 VIOLATION: This is no function declaration but a variable only with an external linkage*/
uint32 Fls_dMisalignProgBuffer_u32[(FLS_RB_PAGE_SIZE_MAX + 3) / 4];
/* MISRA RULE 8.5 VIOLATION: This is no function declaration but a variable only with an external linkage*/
uint8 Fls_Rb_Order_Idx_u8;						/* Index of currently active order */
uint8 Fls_Rb_Order_Idx_Backup_u8;				/* Backup of the order index */
/* MISRA RULE 8.5 VIOLATION: This is no function declaration but a variable only with an external linkage*/
uint8 Fls_Rb_stCancel_u8;						/* Status of cancel request */
/* MISRA RULE 8.5 VIOLATION: This is no function declaration but a variable only with an external linkage*/
Fls_Rb_stSuspend_ten Fls_Rb_stSuspend_en;		/* Status of suspend request */
/* MISRA RULE 8.5 VIOLATION: This is no function declaration but a variable only with an external linkage*/
/* MISRA RULE 8.5 VIOLATION: This is no function declaration but a variable only with an external linkage*/
MemIf_ModeType Fls_Mode;                        /* Global Fls mode */
/* MISRA RULE 8.5 VIOLATION: This is no function declaration but a variable only with an external linkage*/
uint32 Fls_NumBytesMaxRead_u32;                 /* Maximum number of bytes to read */
/* MISRA RULE 8.5 VIOLATION: This is no function declaration but a variable only with an external linkage*/
uint32 Fls_NumBytesMaxWrite_u32;                /* Maximum number of bytes to write */
/* MISRA RULE 8.5 VIOLATION: This is no function declaration but a variable only with an external linkage*/
uint8 Fls_Rb_DevIdxHighPrio_u8;                 /* Device index for high prio order after suspend */

#if (FLS_RB_ROBUST_PROG_STATUS_API != FALSE)
boolean Fls_Rb_WordLineError_b;                 /* Word-line error flag */
uint32 Fls_Rb_WordLineAddress_u32;              /* Start address of a word-line */
uint32 Fls_Rb_RobustProgBuffer_u32[RBA_FLS_WORDLINE_SIZE / 4];
                                                /* Buffer to hold the previous programed data of a world-line */
uint32 Fls_Rb_ValidBytes_u32;                   /* Number of valid bytes within a word-line */
#endif


/**
 *********************************************************************
 * Fls_MainFunction(): Main function of the FLS
 *
 * This function performs the processing of the flash read, write
 * erase and compare (also blank check) jobs.
 * When a job has been initiated, the FLS module s environment
 * shall call this function cyclically until the job is finished.
 *
 *
 * \param    none
 * \return
 * \retval   none
 * \seealso
 * \usedresources
 *********************************************************************
 */
void Fls_MainFunction(void)
{
    Fls_Rb_stReturn_ten stRet_en = FLS_RB_ST_OK_E;      /* Fls Lld function return type */
	uint32 xNumBytesToRead_u32;					        /* Local variable to store already read bytes */

	#if(FLS_DEV_ERROR_DETECT != FALSE)
    if(Fls_stMain == MEMIF_UNINIT)
    {
        /* Report error to DET */
        Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_INIT, FLS_E_UNINIT);
    }
    /* FLS_DEV_ERROR_DETECT */
    #endif

    /* Check for open orders */
    switch(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].OrderType_en)
    {
        /* Process write order */
        case FLS_RB_WRITE_ORDER_E:
        {
            /* Check whether at least one page of data is available */
            if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo > 0)
            {
                /* Loop while page write access isn't finished */
                /* Call the lld interface for write based on number of bytes to be written in             *
                 * one main fn call. The max number of bytes written are limited to Fls_WriteFastMode_u32 *
                 * when Fls_Mode is configured to MEMIF_MODE_FAST and Fls_WriteNormalMode_u32             *
                 * when Fls_Mode is MEMIF_MODE_SLOW so as the order does not use too much time            */
                do
                {
                    /* Program pages */
                    stRet_en = Fls_Rb_WritePages();
                }
				while((stRet_en != FLS_RB_ST_ERROR_E) &&
				      ((stRet_en == FLS_RB_ST_OK_E) && (Fls_Rb_stCancel_u8 != FLS_RB_ST_CANCEL_REQUESTED)) &&
                      (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo < Fls_NumBytesMaxWrite_u32)    &&
                      (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo > 0) &&
					  (Fls_Rb_stSuspend_en != FLS_RB_ST_SUSPEND_DONE_E));

				/* Reset the number of pages done when Max bytes are already written in one call of Lld */
				if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo >= Fls_NumBytesMaxWrite_u32)
				{
				    Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo = 0;
				}
            }
            else
            {
                /* Check whether only misaligned bytes are left to be programmed */
                if(((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesMisAlign_uo > 0) ||
                    (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo == 0)) &&
                    (Fls_Rb_stSuspend_en != FLS_RB_ST_SUSPEND_DONE_E))
                {
                    /* Loop while page write access isn't finished */
                    do
                    {
                        /* Write misaligned bytes */
                        stRet_en = Fls_Rb_WriteMisalignedData();
                    }while((stRet_en == FLS_RB_ST_PROGRAMMING_E) &&
                           (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo < Fls_NumBytesMaxWrite_u32));
                }
            }

			/* Check for a suspended HW */
			if((Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_DONE_E) &&
			   ((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesMisAlign_uo != 0) ||
			    (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo != 0)))
			{
				/* Ready to accept new orders by the user */
			    Fls_Rb_Job_ActSuspEntry();
			}
			else
			{
			    /* Check for an active cancel request */
                if((Fls_Rb_stCancel_u8 == FLS_RB_ST_CANCEL_REQUESTED) &&
                   (stRet_en != FLS_RB_ST_PROGRAMMING_E))
                {
                    /* Cancel the ongoing read job */
                    Fls_Rb_Job_Cancel();
                }
                /* Check programming and order status */
                else if((stRet_en == FLS_RB_ST_OK_E) &&
                        (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesMisAlign_uo == 0) &&
                        (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo == 0))
                {
                   if(Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_DONE_E)
				   {
						Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_NOT_NECESSARY_E;
				   }

				   /* Finish successful job and reset state machine */
                   Fls_Rb_Job_Status(stRet_en);
                }
                /* Check for errors */
                else if(stRet_en == FLS_RB_ST_ERROR_E)
                {
                    if(Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_DONE_E)
                    {
                        Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_NOT_NECESSARY_E;
                    }

					/* Report error to DEM if configured and supported */
                    /* Finish failed job and reset state machine */
                    Fls_Rb_Job_Status(stRet_en);
                }
                else
                {
                    /* No code goes here; for MISRA compliance */
                }
			}
        }
        break;

        /* Process erase order */
        case FLS_RB_ERASE_ORDER_E:
        {
            /* Execute erase function */
            stRet_en = Fls_Rb_EraseSectors();

            /* Check for a suspended HW */
			if(Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_DONE_E)
			{
				/* Ready to accept new orders by the user */
			    Fls_Rb_Job_ActSuspEntry();
			}
			/* Check for cancel request */
			/* Although cancellation of Erase orders is not possible in principle, in certain controllers    *
			 * with very small sector sizes, it is possible to cancel an erase order requested over certain  *
			 * logical sector as soon as finishing the already started erase order over an physical sector   */
			else if((Fls_Rb_stCancel_u8 == FLS_RB_ST_CANCEL_REQUESTED) &&
			        (stRet_en != FLS_RB_ST_ERASING_E))
			{
			    Fls_Rb_stCancel_u8 = FLS_RB_ST_CANCEL_NOT_REQUESTED;
			}
			/* Check erase status */
            else if((stRet_en == FLS_RB_ST_OK_E) || (stRet_en == FLS_RB_ST_ERROR_E))
            {
                /* Finish successful job and reset state machine */
                Fls_Rb_Job_Status(stRet_en);
            }
            else
            {
                /* No code goes here; for MISRA compliance */
            }
        }
        break;

        /* Process Read/Compare/Blankcheck orders */
        case FLS_RB_READ_ORDER_E:
        #if (FLS_COMPARE_API != FALSE)
        case FLS_RB_COMPARE_ORDER_E:
        #endif
        #if (FLS_RB_BLANK_CHECK_API != FALSE)
        case FLS_RB_BLANK_CHECK_ORDER_E:
        #endif
        {
            /* Check the number of bytes that have to be compared */
            if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo >= Fls_NumBytesMaxRead_u32)
            {
                xNumBytesToRead_u32 = Fls_NumBytesMaxRead_u32;
            }
            else
            {
                xNumBytesToRead_u32 = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo;
            }

            /* ==================================================================================  *
             * ####################### If READ operation is requested ############################ *
             * Call the lld interface for read based on number of bytes to be read in one          *
             * main fn call. The max number of bytes read are limited to Fls_ReadFastMode_u32      *
             * when Fls_Mode is configured to MEMIF_MODE_FAST and Fls_ReadNormalMode_u32           *
             * when Fls_Mode is MEMIF_MODE_SLOW so as the order does not use too much time         *
             * For Ext QSPI flash, the lld returning busy status should be checked for read order  *
             * ==================================================================================  */
            if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].OrderType_en == FLS_RB_READ_ORDER_E)
            {
                do
                {
                    /* Execute read function */
                    stRet_en = Fls_Rb_ReadData(xNumBytesToRead_u32);
                    xNumBytesToRead_u32 -= Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo;
                } while((stRet_en != FLS_RB_ST_ERROR_E) && (xNumBytesToRead_u32 > 0));
            }

            /* ======================================================================================== *
             * ######################### If COMPARE operation is requested ############################ *
             * Call the lld interface for compare based on number of bytes to be compare in             *
             * one main fn call. The max number of bytes compared are limited to Fls_ReadFastMode_u32   *
             * when Fls_Mode is configured to MEMIF_MODE_FAST and Fls_ReadNormalMode_u32                *
             *  when Fls_Mode is MEMIF_MODE_SLOW so as the order does not use too much time             *
             * ======================================================================================== */
            #if(FLS_COMPARE_API != FALSE)
            if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].OrderType_en == FLS_RB_COMPARE_ORDER_E)
            {
                do
                {
                    /* Execute compare function */
                    stRet_en = Fls_Rb_CompareData(xNumBytesToRead_u32);
                    xNumBytesToRead_u32 -= Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo;
                } while((stRet_en != FLS_RB_ST_ERROR_E) && (xNumBytesToRead_u32 > 0));
            }
            #endif

            /* ====================================================================================== *
             * ###################### If BLANK CHECK operation is requested ######################### *
             * Call the lld interface for blank check based on number of bytes to be read in one main *
             * fn call. The max number of bytes blank checked are limited to Fls_ReadFastMode_u32     *
             * when Fls_Mode is configured to MEMIF_MODE_FAST and Fls_ReadNormalMode_u32              *
             * when Fls_Mode is MEMIF_MODE_SLOW so as the order does not use too much time            *
             * ====================================================================================== */
            #if (FLS_RB_BLANK_CHECK_API != FALSE)
            if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].OrderType_en == FLS_RB_BLANK_CHECK_ORDER_E)
            {
                do
                {
                    /* Execute blank check */
                    stRet_en = Fls_Rb_CheckErasedValue(xNumBytesToRead_u32);
                    xNumBytesToRead_u32 -= Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo;
                } while((stRet_en != FLS_RB_ST_ERROR_E) && (xNumBytesToRead_u32 > 0));
            }
            #endif

			/* Check for a suspension request */
			if((Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_DONE_E) &&
			   (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo != 0))
			{
			    /* Ready to accept new orders by the user */
                Fls_Rb_Job_ActSuspEntry();
			}
			/* Check for an active cancel request */
			else if(Fls_Rb_stCancel_u8 == FLS_RB_ST_CANCEL_REQUESTED)
			{
				/* Cancel the ongoing read job */
				Fls_Rb_Job_Cancel();
			}
			/* Check erase status and bytes that are left for reading */
			else if((stRet_en == FLS_RB_ST_OK_E) &&
					(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo == 0))
			{
				/* Suspension is not necessary anymore, requested bytes are already processed */
			    if(Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_DONE_E)
                {
                    Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_NOT_NECESSARY_E;
                }

				/* Finish successful job and reset state machine */
			    Fls_Rb_Job_Status(stRet_en);
			}
			/* Check for errors */
			else if(stRet_en == FLS_RB_ST_ERROR_E)
			{
				/* Suspension is not necessary anymore, requested bytes are already processed */
			    if(Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_DONE_E)
                {
                    Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_NOT_NECESSARY_E;
                }

				/* Report error to DEM if configured and supported */
				/* Finish failed job and reset state machine */
			    Fls_Rb_Job_Status(stRet_en);
			}
			else
			{
			    /* No code goes here; for MISRA compliance */
			}
        }
        break;

        case FLS_RB_NO_ORDER_E:
        {
            /* Do nothing, wait for orders */
            ;
        }
        break;

        /* Default state */
        default:
        {
            /* Reset fls internal job processing variables */
            Fls_Rb_ResetInternalOrder(Fls_Rb_Order_Idx_u8);

			/* Init order index */
			Fls_Rb_Order_Idx_u8 = 0;
        }
        break;
    }

	/* Activate next job if necessary */
	Fls_Rb_Upd_Order_Idx();
}


/**
 *********************************************************************
 * Fls_Rb_Job_Status(): Finish ongoing FLS job with a status return to user
 *
 * This function calls the respective 'JobEndNotification' /
 * 'JobErrorNotification' routines, if configured and
 * resets FLS internal status variables including the order
 * structure parameters.
 *
 * \param	StatusRet_uo : Job status returned by respective LLD order
 * \return
 * \retval	none
 * \seealso
 * \usedresources
 *********************************************************************
 */
void Fls_Rb_Job_Status(Fls_Rb_stReturn_ten StatusRet_uo)
{
	uint8   Cnt_u8 = 0;
	boolean stModule_b = FALSE;

    /* Check for an asynchronous cancel request */
	if(Fls_Rb_stCancel_u8 != FLS_RB_ST_CANCEL_REQUESTED)
	{
	    /* Disable interrupts */
        SchM_Enter_Fls();

	    /* Check all order entries */
	    do
	    {
	        if((Fls_Rb_Order_st[Cnt_u8].OrderType_en != FLS_RB_NO_ORDER_E) &&
               (Cnt_u8 != Fls_Rb_Order_Idx_u8))
            {
	            /* Another queue entry was found */
	            stModule_b = TRUE;
            }

	        /* Increment loop counter */
	        Cnt_u8++;
	    }while((Cnt_u8 < FLS_RB_QUEUE_SIZE) && (stModule_b == FALSE));

	    /* Only reset the main state if no other order is placed */
		if(stModule_b == FALSE)
		{
		    /* Reset fls main state (in case of a cancellation it is already set to idle) */
		    Fls_stMain = MEMIF_IDLE;
		}

		/* Enable interrupts */
        SchM_Exit_Fls();

		/* Evaluate the job status returned by the respective low level driver and invoke the
		 * corresponding JOB_END / JOB_ERROR notification if configured, else set the job result */
        if(StatusRet_uo == FLS_RB_ST_OK_E)
		{
            /* Call job end notification, if configured */
            if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_ProgDescriptor_pcst->
                                                                    Fls_JobEndNotification_pfn != NULL_PTR)
            {
                Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_ProgDescriptor_pcst->
                                                                    Fls_JobEndNotification_pfn();
            }
            else
            {
                /* Set FlsJobResult */
                if(Fls_JobResult == MEMIF_JOB_PENDING)
                {
                    /* Set the FlsJobResult with job result of current job */
                    Fls_JobResult = MEMIF_JOB_OK;
                }
            }
		}
		else
		{
		    /* Call job error notification, if configured */
            if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_ProgDescriptor_pcst->
                                                                    Fls_JobErrorNotification_pfn != NULL_PTR)
            {
                Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_ProgDescriptor_pcst->
                                                                    Fls_JobErrorNotification_pfn();
            }
            /* FLS200:
             * The function Fls_MainFunction shall set the job result to MEMIF_BLOCK_INCONSISTENT
             * if the compared data from a flash compare job are not equal.
             */
            else if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].OrderType_en == FLS_RB_COMPARE_ORDER_E)
            {
                /* Set the FlsJobResult with job result of current job */
                Fls_JobResult = MEMIF_BLOCK_INCONSISTENT;
            }
            else
            {
                /* Set the FlsJobResult with job result of current job */
                Fls_JobResult = MEMIF_JOB_FAILED;
            }
		}

        /* Reset fls internal job processing variables */
        Fls_Rb_ResetInternalOrder(Fls_Rb_Order_Idx_u8);
	}

	#if (FLS_RB_SUSPEND_API != FALSE)
	/* The operation to suspend was finished before a suspend was necessary */
	if(Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_NOT_NECESSARY_E)
    {
	    /* Activate the suspend order entry in order to work with highest prio */
	    Fls_Rb_Job_ActSuspEntry();
    }
	/* FLS_RB_SUSPEND_API */
	#endif
}

/**
 *********************************************************************
 * Fls_Rb_Job_Cancel(): Cancel an ongoing job
 *
 * This function resets the internal Fls status variables and prepares the driver
 * to continue with another job.
 *
 * \param	none
 * \return
 * \retval	none
 * \seealso
 * \usedresources
 *********************************************************************
 */
void Fls_Rb_Job_Cancel(void)
{
    #if (FLS_CANCEL_API != FALSE)
	/* Reset fls internal job processing variables */
    Fls_Rb_ResetInternalOrder(Fls_Rb_Order_Idx_u8);

    /* Reset cancel request */
	Fls_Rb_stCancel_u8 = FLS_RB_ST_CANCEL_NOT_REQUESTED;

	/* FLS_CANCEL_API */
	#endif
}

/**
 *********************************************************************
 * Fls_Rb_Job_ActSuspEntry(): Finish the suspend operation
 *
 * This function finishes the internal suspend variables
 * after the HW has already been suspended.
 * The user can now send a new order (Fls_stMain
 * is idle).
 *
 *
 * \param	none
 * \return
 * \retval	none
 * \seealso
 * \usedresources
 *********************************************************************
 */
void Fls_Rb_Job_ActSuspEntry(void)
{
    #if (FLS_RB_SUSPEND_API != FALSE)
	/* Save the formerly active order index */
	Fls_Rb_Order_Idx_Backup_u8 = Fls_Rb_Order_Idx_u8;

	/* Reset order index to special queue entry in order to proceed with a new order as soon as possible */
	Fls_Rb_Order_Idx_u8 = FLS_RB_SUSPEND_IDX;

	/* Set suspend status in order to be able to accept orders */
	Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_ACC_AND_EXEC_ORDERS_E;

	/* FLS_SUSPEND_API */
	#endif
}


/**
 *********************************************************************
 * Fls_Rb_Upd_Order_Idx(): Activate next job in the order queue
 *
 * This function activates the next job of the order queue by incrementing
 * the respective index.
 *
 * \param	none
 * \return
 * \retval	none
 * \seealso
 * \usedresources
 *********************************************************************
 */
void Fls_Rb_Upd_Order_Idx(void)
{
#if(FLS_RB_QUEUE_SIZE > 1)
	uint8 Order_Idx_LoopStart_u8;
	boolean Order_Found_b = FALSE;

    /* Check whether the current entry of the order queue is done or not and if */
    /* no suspend or resume action is currently running */
	if((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].OrderType_en == FLS_RB_NO_ORDER_E) &&
	   (Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_IDLE_E))
	{
	    /* Disable interrupts */
        SchM_Enter_Fls();

	    /* Save the start index for the next loop */
	    Order_Idx_LoopStart_u8 = Fls_Rb_Order_Idx_u8;

	    /* Search for the next free entry */
	    do
	    {
	        /* Entries to compare: Number of configured devices + Cancel entry (if configured) */
            if(Fls_Rb_Order_Idx_u8 < (FLS_RB_QUEUE_SIZE-1))
            {
                /* Activate next order */
                Fls_Rb_Order_Idx_u8++;
            }
            else
            {
                /* Activate next order by resetting the order queue index */
                Fls_Rb_Order_Idx_u8 = 0;
            }

            /* Check if the current entry is also empty */
	        if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].OrderType_en != FLS_RB_NO_ORDER_E)
	        {
	            /* Exit the loop */
	            Order_Found_b = TRUE;
	        }
	    }while((Order_Found_b == FALSE) &&
	           (Fls_Rb_Order_Idx_u8 != Order_Idx_LoopStart_u8));

	    /* Enable interrupts */
	    SchM_Exit_Fls();
	}
#endif
}


/**
 *********************************************************************
 * Fls_Rb_ResetInternalOrder(): Reset the internal order structure
 *
 * Reset the variables for internal orders on the given Order
 * index.
 *
 * \param    OrderIdx_u8:   Index of the order in the order structure
 * \return
 * \retval   none
 * \seealso
 * \usedresources
 *********************************************************************
 */
void Fls_Rb_ResetInternalOrder(uint8 OrderIdx_u8)
{
    Fls_Rb_Order_st[OrderIdx_u8].adStart_uo              = 0;
    Fls_Rb_Order_st[OrderIdx_u8].numBytes_uo             = 0;
    Fls_Rb_Order_st[OrderIdx_u8].Buffer_un.Read_pu8      = NULL_PTR;
    Fls_Rb_Order_st[OrderIdx_u8].idxDevice_u8            = 0;
    Fls_Rb_Order_st[OrderIdx_u8].numBytesMisAlign_uo     = 0;
    Fls_Rb_Order_st[OrderIdx_u8].stPolling_b             = FALSE;
    Fls_Rb_Order_st[OrderIdx_u8].numBytesDone_uo         = 0;
    Fls_Rb_Order_st[OrderIdx_u8].OrderType_en            = FLS_RB_NO_ORDER_E;
}


/**
 *********************************************************************
 * Fls_Rb_GetDeviceIndex(): Get an index in flash device table
 *
 * Search for index of flash module in flash device table which fits
 * to requested address range.
 *
 * \param    StartAddress:  Physical source address of requested
 *                          address area
 * \param    Length:        Number of bytes of requested address area
 * \return
 * \retval   0-253             :  Index of flash module
 * \retval   FLS_ST_ADDR_ERR   :  Given user address range does not
 *                                fit to any of the flash modules.
 * \retval   FLS_ST_LENGTH_ERR :  Given user length does not match to
 *                                any of the flash modules.
 * \seealso
 * \usedresources
 *********************************************************************
 */
uint8 Fls_Rb_GetDeviceIndex(Fls_AddressType StartAddress_uo, Fls_LengthType Length_uo)
{
    uint8 i_u8                  = 0;
    boolean  Fls_ModuleFound_b  = FALSE;
    uint8 Fls_RetVal            = (uint8)FLS_RB_ST_ADDR_ERR_E;

    /* Loop through configured modules */
    do
    {
        /* Check start and end addresses */
        if((StartAddress_uo >=
            Fls_ConfigTypes_cast[i_u8].Fls_SectorDescriptor_pcst[0].Fls_SectorStartAddress_u32) &&
           (StartAddress_uo <
            (Fls_ConfigTypes_cast[i_u8].Fls_SectorDescriptor_pcst[0].Fls_SectorStartAddress_u32 +
             Fls_ConfigTypes_cast[i_u8].Fls_TotalSize_u32)))
        {
            if((Length_uo <= Fls_ConfigTypes_cast[i_u8].Fls_TotalSize_u32) &&
               (Length_uo > 0) &&
               ((Length_uo + StartAddress_uo) <=
                (Fls_ConfigTypes_cast[i_u8].Fls_SectorDescriptor_pcst[0].Fls_SectorStartAddress_u32 +
                 Fls_ConfigTypes_cast[i_u8].Fls_TotalSize_u32)))
            {
                /* Parameters fit to one configured module */
                Fls_ModuleFound_b = TRUE;

                /* Set return value */
                Fls_RetVal = i_u8;
            }
            else
            {
                /* Set return value */
                Fls_RetVal = (uint8)FLS_RB_ST_LENGTH_ERR_E;

                /* Check next entry */
                i_u8++;
            }
        }
        else
        {
            /* Check next entry */
            i_u8++;
        }
    }
    while((i_u8 < FLS_RB_NUM_DEVICES) && (Fls_ModuleFound_b == FALSE));

    return Fls_RetVal;
}


/**
 *********************************************************************
 * Fls_Rb_GetLogSectorInfo(): Get logical sector information for a
 * sector whose start address and index is requested.
 *
 * This common function returns with either the sector number or
 * logical sector size information based on Fls_ActionType_uo value
 *
 * Get Logical sector size:
 * Determines the size of a logical sector (erasable unit)
 * by the given address within one flash bank or partition.
 *
 * Get Logical sector number
 * Determines the sector number of a logical sector from the start address
 *
 * \param    Fls_ModuleIdx_u8   : Index of flash module
 * \param    StartAddress_uo    : User address
 * \param    Fls_ActionType_uo  : This can have two following values
 *           FLS_RB_GET_LOG_SEC_SIZE_INFO - Get logical sector size
 *           FLS_RB_GET_LOG_SEC_NUM_INFO  - Get logical sector number
 *           FLS_RB_GET_LOG_SEC_INFO - Get logical sec num and size
 * \return
 * \retval   NumSectorTmp_uo: sector number of logical sector requested
 * \retval   dSecSize_uo    : secotor size of logical sector requested
 *
 * \seealso
 * \usedresources
 *********************************************************************
 */
Fls_Rb_LogSectInfoRet_tst Fls_Rb_GetLogSectorInfo(uint8 Fls_ModuleIdx_u8, Fls_AddressType StartAddress_uo, uint8 Fls_ActionType_uo)
{
    Fls_Rb_LogSectInfoRet_tst LogicalSecInfo_st;
    uint32 ctIndex_u32                   = 0;
    Fls_AddressType adSectorStartTmp_u32 = StartAddress_uo;
    uint16 ctSector_u16     = 0;
    uint8 ctnumLogSector_u8 = 0;

    LogicalSecInfo_st.NumSectorTmp_uo    = 0xFF;
    LogicalSecInfo_st.dSecSize_uo        = 0;

    /* Loop through configured flash types (NULL indicates end of list)  */
    do
    {
        /* Check whether the user address is within the corresponding range of the sector list */
        if((adSectorStartTmp_u32 >= Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32]
                                                                           .Fls_SectorStartAddress_u32) &&
           (adSectorStartTmp_u32 < (Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32]
                                                                           .Fls_SectorStartAddress_u32 +
                                   (Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32]
                                                                            .Fls_NumberOfSectors_u16 *
                                    Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32]
                                                                            .Fls_SectorSize_u32))))
        {
            /*
             * If Fls_ActionType_uo contains FLS_RB_GET_LOG_SEC_SIZE_INFO obtain the logical
             * sector size information and update in the return structure LogicalSecInfo_st.
             * */
            if((Fls_ActionType_uo & FLS_RB_GET_LOG_SEC_SIZE_INFO) != 0)
            {
                /* Current logical sector was found, set corresponding sector size */
                LogicalSecInfo_st.dSecSize_uo = Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32]
                                                                                       .Fls_SectorSize_u32;
            }

            if((Fls_ActionType_uo & FLS_RB_GET_LOG_SEC_NUM_INFO) != 0)
            {
                /*
                 * The below code is only relevant of JDP and MPC devices (Freescale family)
                 * If Fls_ActionType_uo contains FLS_RB_GET_LOG_SEC_NUM_INFO obtain the logical
                 * sector number information and update in the return structure LogicalSecInfo_st.                 *
                 * */
                #if (defined(RBA_FLSJDP_FLASH) || defined(RBA_FLSMPC_FLASH))
                /* Loop through the collection of same sized flash areas per sector descriptor  */
                for(ctnumLogSector_u8 = 0; (ctnumLogSector_u8 < Fls_ConfigTypes_cast[Fls_ModuleIdx_u8]
                                                                .Fls_SectorDescriptor_pcst[ctIndex_u32].Fls_NumberOfSectors_u16);
                                                                                                            ctnumLogSector_u8++)
                {
                    if(adSectorStartTmp_u32 >= (Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32]
                                                                                       .Fls_SectorStartAddress_u32 +
                           (ctnumLogSector_u8 * Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32]
                                                                                       .Fls_SectorSize_u32)))
                    {
                        /* Calculate the corresponding sector number along with the offset coming from user configuration */
                        LogicalSecInfo_st.NumSectorTmp_uo = (uint16)(ctSector_u16 + ctnumLogSector_u8 +
                                                    Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_Rb_SectorNumOffset_u8);
                    }
                }
                #else
                /* Work around for the unused variables to avoid compiler warnings.
                 * Following variables only necessary for sector number calculation
                 * */
                if((ctSector_u16) || (ctnumLogSector_u8))
                {

                }
                #endif
            }
        }
        else
        {
            /*
             * The below code is only relevant of JDP and MPC devices (Freescale family)
             * If Fls_ActionType_uo contains FLS_RB_GET_LOG_SEC_NUM_INFO obtain the logical
             * sector number information and update in the return structure LogicalSecInfo_st.                 *
             * */
            if((Fls_ActionType_uo & FLS_RB_GET_LOG_SEC_NUM_INFO) != 0)
            {
                #if (defined(RBA_FLSJDP_FLASH) || defined(RBA_FLSMPC_FLASH))
                /* Increment the current sector counter */
                ctSector_u16 = (uint16)(ctSector_u16 + (Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32]
                                                                                                .Fls_NumberOfSectors_u16));
                #endif
            }

            /* Increment sector counter */
            ctIndex_u32++;
        }
    }
    while((Fls_ConfigTypes_cast[Fls_ModuleIdx_u8].Fls_SectorDescriptor_pcst[ctIndex_u32].Fls_NumberOfSectors_u16 != (uint16)0) &&
          (((LogicalSecInfo_st.dSecSize_uo == 0ul)) && ((LogicalSecInfo_st.NumSectorTmp_uo == 0xFFul))));

 	/* For MPC Leopard :
	 * If low address space is choosen then the calculation of sector *
	 * number is done by normal Fls_Rb_GetLogSectorInfo function      *
	 * If mid or high address space is choosen then the calculation   *
	 * is handled by calling Fls_Rb_RecalcSectorNumber function       */

	 /* For SPC56XX70XL :
	 * If low address space is choosen then the calculation of sector *
	 * number is done by normal Fls_Rb_GetLogSectorInfo function      *
	 * If mid or high address space is choosen then the calculation   *
	 * is handled by calling Fls_Rb_RecalcSectorNumber function       */
	 
	/* For MPC Komodo :
	 * If first 8 sectors belonging to CFM0 module in low address     *
	 * space is choosen then the calculation of sector number is done *
	 * by normal Fls_Rb_GetLogSectorInfo function.                     *
	 * If other sectos are choosen then the calculation is handled by *
	 * calling Fls_Rb_RecalcSectorNumber function                     */

	#if(defined(RBA_FLSMPC_LPD_FLASH) || defined(RBA_FLSMPC_KMD_FLASH)|| defined(RBA_FLSSPC_70XX_FLASH))
	/* Recalculating the sector number for Leopard and Komodo devices */
	/* This is required for locking and selecting the sectors for flash operations */
	#ifdef RBA_FLSMPC_LPD_FLASH
	if((adSectorStartTmp_u32 >= RBA_FLS_MID_ADDR_SEC0_START) && (adSectorStartTmp_u32 <= RBA_FLS_HIGH_ADDR_END))
	#elif defined(RBA_FLSSPC_70XX_FLASH)
	if((adSectorStartTmp_u32 >= RBA_FLS_MID_ADDR_SEC0_START) && (adSectorStartTmp_u32 < RBA_FLS_HIGH_ADDR_END))
	#else /* RBA_FLSMPC_KMD_FLASH */
	if((adSectorStartTmp_u32 >= RBA_FLS_LOW_ADDR_SEC8_START) && (adSectorStartTmp_u32 <= RBA_FLS_HIGH_ADDR_END))
	#endif
	{
		LogicalSecInfo_st.NumSectorTmp_uo = Fls_Rb_RecalcSectorNumber(adSectorStartTmp_u32,LogicalSecInfo_st.NumSectorTmp_uo);
	}
	/* RBA_FLSMPC_LPD_FLASH || RBA_FLSMPC_KMD_FLASH */
	#endif

    /* return the logical sector info   */
    return(LogicalSecInfo_st);
}


#if(defined(RBA_FLSMPC_LPD_FLASH) || defined(RBA_FLSMPC_KMD_FLASH) || defined(RBA_FLSSPC_70XX_FLASH))
/**
 *********************************************************************
 * Fls_Rb_RecalcSectorNumber(): Recalculate the sector number.
 * Determines the Sector number from the start address for MPC devices
 *
 * \param    StartAddress_uo : Start address for whose Sector number need to be found
 * \retval   xNumSector_u16   : The number of the Sector
 * \seealso
 * \usedresources
 *********************************************************************
 */
uint16 Fls_Rb_RecalcSectorNumber(Fls_AddressType StartAddress_uo,uint16 numSector_u16)
 {

	uint16 xNumSector_u16 = 0xFF;           /* Init the sector number */

	#ifdef RBA_FLSMPC_LPD_FLASH
	/* To identify the switch over happening between different address spaces */
	if(((StartAddress_uo >= RBA_FLS_MID_ADDR_SEC0_START)  && (StartAddress_uo < RBA_FLS_MID_ADDR_SEC1_START))  ||
	   ((StartAddress_uo >= RBA_FLS_HIGH_ADDR_SEC0_START) && (StartAddress_uo < RBA_FLS_HIGH_ADDR_SEC1_START)))
	{
		xNumSector_u16 = (uint16)0;
	}
	else if(((StartAddress_uo >= RBA_FLS_MID_ADDR_SEC1_START)  && (StartAddress_uo < RBA_FLS_HIGH_ADDR_SEC0_START)) ||
			((StartAddress_uo >= RBA_FLS_HIGH_ADDR_SEC1_START) && (StartAddress_uo < RBA_FLS_HIGH_ADDR_END)))
	{
		xNumSector_u16 = (uint16)1;
	}
	else
	{
		/* No code goes here; for MISRA compliance */
	}
	#endif
	
	#ifdef RBA_FLSSPC_70XX_FLASH
	/* To identify the switch over happening between different address spaces */
	if(((StartAddress_uo >= RBA_FLS_MID_ADDR_SEC0_START)  && (StartAddress_uo < RBA_FLS_MID_ADDR_SEC1_START))  ||
	   ((StartAddress_uo >= RBA_FLS_HIGH_ADDR_SEC0_START) && (StartAddress_uo < RBA_FLS_HIGH_ADDR_SEC1_START)))
	{
		xNumSector_u16 = (uint16)0;
	}
	else if(((StartAddress_uo >= RBA_FLS_MID_ADDR_SEC1_START)  && (StartAddress_uo < RBA_FLS_HIGH_ADDR_SEC0_START)) ||
			((StartAddress_uo >= RBA_FLS_HIGH_ADDR_SEC1_START) && (StartAddress_uo < RBA_FLS_HIGH_ADDR_SEC2_START)))
	{
		xNumSector_u16 = (uint16)1;
	}
	else if((StartAddress_uo >= RBA_FLS_HIGH_ADDR_SEC2_START)  && (StartAddress_uo < RBA_FLS_HIGH_ADDR_SEC3_START)) 
			
	{
		xNumSector_u16 = (uint16)2;
	}
	else if((StartAddress_uo >= RBA_FLS_HIGH_ADDR_SEC3_START)  && (StartAddress_uo < RBA_FLS_HIGH_ADDR_SEC4_START))
	{
		xNumSector_u16 = (uint16)3;
	}
	else if((StartAddress_uo >= RBA_FLS_HIGH_ADDR_SEC4_START)  && (StartAddress_uo < RBA_FLS_HIGH_ADDR_SEC5_START))
	{
		xNumSector_u16 = (uint16)4;
	}
	else if((StartAddress_uo >= RBA_FLS_HIGH_ADDR_SEC5_START)  && (StartAddress_uo < RBA_FLS_HIGH_ADDR_END))
	{
		xNumSector_u16 = (uint16)5;
	}
	else
	{
		/* No code goes here; for MISRA compliance */
	}
	#endif

	#ifdef RBA_FLSMPC_KMD_FLASH
	if(((StartAddress_uo) >= RBA_FLS_LOW_ADDR_SEC8_START) && ((StartAddress_uo) < RBA_FLS_MID_ADDR_SEC0_START))
	{
		/* 8th sector in low address space corresponds to different code flash module (CFM1)       *
		 * Hence sector number recalculation is required, as the sector number should start from 0 */
		xNumSector_u16 = (uint16)(numSector_u16 - 8);
	}
	else if(((StartAddress_uo) >= RBA_FLS_MID_ADDR_SEC0_START) && ((StartAddress_uo) < RBA_FLS_HIGH_ADDR_SEC0_START))
	{
		/* 16th sector is located in mid address space                                             *
		 * Hence sector number recalculation is required, as the sector number should start from 0 */
		xNumSector_u16 = (uint16)(numSector_u16 - 16);
	}
	else if(((StartAddress_uo) >= RBA_FLS_HIGH_ADDR_SEC0_START) && ((StartAddress_uo) < RBA_FLS_HIGH_ADDR_END))
	{
		/* 18th sector is located in high address space                                            *
		 * Hence sector number recalculation is required, as the sector number should start from 0 */
		xNumSector_u16 = (uint16)(numSector_u16 - 18);
	}
	else
	{
		/* No code goes here; for MISRA compliance */
	}
	#endif

	/* return recalulated sector number */
    return (xNumSector_u16);

 }
 #endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
