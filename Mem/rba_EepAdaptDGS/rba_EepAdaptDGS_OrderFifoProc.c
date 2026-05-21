/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#include "Eep.h"
#include "rba_EepAdaptDGS_Prv.h"
#include "Fee.h"
#include "SchM_Fee.h"

#if (EEP_ADAPTER_USED == 1)
#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
/**
 ***************************************************************************************************
 * Order fifo proc.
 *
 * Depending on the order type handles different orders from queue.
 *
 * \return  None
 * \retval  None

 * \usedresources
 * \usedresources
 ***************************************************************************************************
 */
void Eep_OrderFifoProc(void)
{
    Eep_OrderStruct_t* xOrdptr_p;   /* Poiter to current order fifo entry */

    uint16 xBlkIdx_u16;
    Eep_Mode_t xMode_e;
    uint8 OrderState_u8;
    /* Set pointer to current order fifo entry */
    xOrdptr_p = &Eep_OrderFifo_a[Eep_GlobVars_s.Eep_OrdFifoWorkPos_u8];

    xBlkIdx_u16 = xOrdptr_p->xBlkIdx_u16;
    xMode_e = (Eep_Mode_t)xOrdptr_p->stMode_u8;

    /* Check if an order is placed */
    if (xOrdptr_p->stUsage_u8 == EEP_ENTRY_PLACED)
    {
        /* Call read or write function of layer PDL depending to the mode of the order */
        switch (xMode_e)
        {
            case EEP_MODE_INVALIDATE:
            {
                OrderState_u8 = Eep_InvOrder(xOrdptr_p);
            }
            break;

            case EEP_MODE_WRITE:
            {
                if (xBlkIdx_u16 != EEP_ENVRAM_BLK_IDX)
				{
                    OrderState_u8 = Eep_WrOrder(xOrdptr_p);
                }
				else
				{
                    OrderState_u8 = Eep_WrOrderForEnvram(xOrdptr_p);
                }
            }
            break;


            case EEP_MODE_READ:
            {
                OrderState_u8 = Eep_RdOrder(xOrdptr_p);
            }
            break;

            default:
            {
                /* Internal error */
                OrderState_u8 = EEP_ORDSTAT_E_ABORTED;
            }
            break;
        }

        /* If the processing of an an order is finished, the next entry of the order queue will   */
        /* be addressed. (An order is processed finally when the the order don't have the pending */
        /* state.) */
        if (OrderState_u8 != EEP_ORDSTAT_I_PENDING)
        {
            /* Usage of locks of Fee, makes integration easier */
            SchM_Enter_Fee();

            /* Mask the order queue entry as not used entry */
            xOrdptr_p -> stUsage_u8 = EEP_ENTRY_NOTUSED;

            /* Address the next entry of the order queue. */
            Eep_GlobVars_s.Eep_OrdFifoWorkPos_u8++;
            Eep_GlobVars_s.Eep_OrdFifoWorkPos_u8 &= EEP_FIFO_IDX_MSK;

            /* Usage of locks of Fee, makes integration easier */
            SchM_Exit_Fee();

            /* Call diagnosis callback if configured */
            /* Call is after order is finished completely, but before user was informed by order status */
            if (Eep_DiagClbck_pfct != NULL_PTR)
            {
                /* Cast xMode_e to uint8 because type Eep_Mode_t is private an cannot be used for prototype in callback */
                (*Eep_DiagClbck_pfct)(xBlkIdx_u16, (uint8)xMode_e, OrderState_u8);
            }
        }

        /* inform upper layer about the order status */
        *(xOrdptr_p -> stOrder_pu8) = OrderState_u8;
    }
}

/**
 ***************************************************************************************************
 * Proccessing of an read order
 *
 * This function will execute a read order. Data are transfered from memory media to user buffer.
 *
 * \param   xOrdptr_p   Pointer to current entry in order buffer
 * \return  Order status information
 * \retval  EEP_ORDSTAT_I_PENDING       Order is accepted but not processed.
 * \retval  EEP_ORDSTAT_I_SUCCEEDED     Order is processed successfully.
 * \retval  EEP_ORDSTAT_W_REPL_VALUES   There is a failure in reading data (checksum error),
 *                                      replacement values are given.
 * \retval  EEP_ORDSTAT_W_HIST_VALUES   There is a failure in reading data (checksum error),
 *                                      history values are given. (Only in emulation)
 * \retval  EEP_ORDSTAT_E_ABORTED       A internal error occurs, the order is aborted.
 ***************************************************************************************************
 */
uint8 Eep_RdOrder(Eep_OrderStruct_t const *xOrdptr_p)
{
    uint8 xFuncRetVal_u8 = EEP_ORDSTAT_I_PENDING;    /* Return value of this function */

    uint16 Blocknumber;
    uint16 Length;
    uint16 Offset;
    uint8* Data_ptr;
    const uint8* RepData_ptr;
    uint16 i;
    switch (Eep_GlobVars_s.Eep_stRdOrder_e)
    {
        case EEP_RD_INIT:
        {
            /* an initialization state for read is not necessary. To save time, break is commented. */
        } /* break; */

        case EEP_RD_BLOCK:
        {
            Blocknumber = xOrdptr_p->xBlkIdx_u16;
            Length      = xOrdptr_p->numBytes_u16;
            Offset      = xOrdptr_p->xOfs_u16;
            Data_ptr    = xOrdptr_p->adDataBuf_pu8;

            Eep_GlobVars_s.Eep_stRdOrder_e = EEP_RD_WAIT_READ;

            if ( Fee_Read(EEP_GET_BLKID_FOR_FEE(Blocknumber), Offset, (uint8*)&Data_ptr[0], Length) != E_OK)
            {
                if (Fee_GetStatus() == MEMIF_IDLE)
				{
                    /** Memstate is MEMIF_IDLE, nevertheless the order was not accepted --> Error!
                     *  Otherwise try again next time */
                    xFuncRetVal_u8 = EEP_ORDSTAT_E_ABORTED;
                }
				else
				{
                    /* Fee is still busy, try again next time */
                    Eep_GlobVars_s.Eep_stRdOrder_e = EEP_RD_BLOCK;
                }
            }
            else
            {
                /* Statemachine still in the wait state. Otherwise the callback function for access in ini- or shutdown
                 * will not work proper!
                 * Eep_GlobVars_s.Eep_stRdOrder_e = EEP_RD_WAIT_READ; */
            }
			break;
        }

        case EEP_RD_WAIT_READ:
        {
            /* If reading of the block is possible, the function EepAdapt_JobFinished is called by Fee.
             * Switching from EEP_RD_WAIT_READ --> EEP_RD_FINISHED.
             *
             * If reading of the block is not possible, the function EepAdapt_JobError is called by Fee.
             * Switched from EEP_RD_WAIT_READ --> EEP_RD_ERROR.
             * */
			 break;
        }

        case EEP_RD_FINISHED:
        {
            /* copy read data from eep buffer to application buffer is not necessary, because application buffer
             * was directly parsed to fee as user buffer! Because the Fee handels the blockchecksum, no verification
             * is necessary! */
            xFuncRetVal_u8 = EEP_ORDSTAT_I_SUCCEEDED;
			break;
        }

        case EEP_RD_ERROR:
        default:
        {
            Blocknumber = (xOrdptr_p->xBlkIdx_u16);
            Length      = xOrdptr_p->numBytes_u16;
            Offset      = xOrdptr_p->xOfs_u16;
            RepData_ptr = EEP_GET_REPLACEMENTVALUES_ADDR(Blocknumber);
            Data_ptr    = xOrdptr_p->adDataBuf_pu8;

            /* if the block has replacement values, they should be copied to usedbuffer */
            if (EEP_GET_REPLACEMENTVALUES_ADDR(Blocknumber) != NULL_PTR)
			{
                for (i=0 ; i<Length ; i++)
				{
                    Data_ptr[i] = RepData_ptr[Offset+i];
                }
                xFuncRetVal_u8 = EEP_ORDSTAT_W_REPL_VALUES;
            }
			else
			{
                xFuncRetVal_u8 = EEP_ORDSTAT_E_ABORTED;
            }
			break;
        }
    }

    /* If current order is not pending reset state machine */
    if (xFuncRetVal_u8 != EEP_ORDSTAT_I_PENDING)
    {
        /* reset statemashine if state is not pending anymore */
        Eep_GlobVars_s.Eep_stRdOrder_e = EEP_RD_INIT;
        if (xFuncRetVal_u8 != EEP_ORDSTAT_I_SUCCEEDED)
		{
            /* copy blocknumber from order to local variable */
            Blocknumber = xOrdptr_p->xBlkIdx_u16 ;
            EEP_UPDATE_BLK_STATE(Blocknumber, EEP_STAT_RD_ERROR_MSK);
        }
    }
    return(xFuncRetVal_u8);
}

/**
 ***************************************************************************************************
 * Proccessing of an write order
 *
 * This function will execute a write order. Data is transfered from user buffer to memory media.
 *
 * \param   xOrdptr_p   Pointer to current entry in order buffer
 * \return  Order status information
 * \retval  EEP_ORDSTAT_I_PENDING       Order is accepted but not processed.
 * \retval  EEP_ORDSTAT_I_SUCCEEDED     Order is processed successfully.
 * \retval  EEP_ORDSTAT_E_ABORTED       A internal error occurs, the order is aborted.
 ***************************************************************************************************
 */
uint8 Eep_WrOrder(Eep_OrderStruct_t const *xOrdptr_p)
{
    uint8 xFuncRetVal_u8 = EEP_ORDSTAT_I_PENDING;    /* Return value of this function */

    uint16 xOfs_u16     = 0;
    uint16 numBytes_u16 = 0;
    uint16 Blocknumber = 0;
    uint16 Length = 0;
    uint16 i;
    uint8* ptrBlkBuf_pu8;
    uint8* ptrData_pu8;
    const uint8* ptrRepVal_cpu8;
    switch (Eep_GlobVars_s.Eep_stWrOrder_e)
    {
        case EEP_WR_INIT:
        {
            xOfs_u16     = xOrdptr_p->xOfs_u16;
            numBytes_u16 = xOrdptr_p->numBytes_u16;
            Blocknumber  = xOrdptr_p->xBlkIdx_u16;

            /* Reset eep block buffer */
            for (i=0;i<((EEP_SIZE_BIGGEST_BLOCK+4)/4);i++)
            {
                Eep_BlkBuf_au32[i] = 0x0;
            }

            if ( (xOfs_u16 == 0) && (numBytes_u16 == EEP_GET_BLK_LENGTH(Blocknumber)))
			{
                /* this is a block write order --> no read before write is necessary */
                Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_WRITE_BLOCK;

                /* copy userdata to internal buffer, before executing write */
                numBytes_u16 = xOrdptr_p->numBytes_u16;         /* copy number of byte from order to local variable */
	            /* MISRA RULE 11.4 VIOLATION: Type cast neccessary and without a problem */
                ptrBlkBuf_pu8 = (uint8*)Eep_BlkBuf_au32;        /* pointer to the eep internal buffer */
                ptrData_pu8 = xOrdptr_p->adDataBuf_pu8;         /* pointer to the user data */

				/* No Eep_20ms_Proc necessary */
				for (i=0;i<numBytes_u16;i++)
				{
                    /* update global buffer */
                    ptrBlkBuf_pu8[i] = ptrData_pu8[i];
                }
            }
			else
			{
                /* this is an element write order --> read back in the eep internal buffer is necessary */
                Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_RD_BLOCK_BEFORE_WRITE;
            }
			break;
        }

        case EEP_WR_RD_BLOCK_BEFORE_WRITE:
        {
            Blocknumber = xOrdptr_p->xBlkIdx_u16 ;
            Length      = EEP_GET_BLK_LENGTH(Blocknumber);
            Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_RD_WAIT_READ;
	        /* MISRA RULE 11.4 VIOLATION: Type cast neccessary and without a problem */
            if ( Fee_Read(EEP_GET_BLKID_FOR_FEE(Blocknumber), 0, (uint8*)&Eep_BlkBuf_au32[0], Length) != E_OK)
			{
                if (Fee_GetStatus() == MEMIF_IDLE)
				{
                    /** Memstate is MEMIF_IDLE, nevertheless the order was not accepted --> Error!
                     *  Otherwise try again next time */
                    xFuncRetVal_u8 = EEP_ORDSTAT_E_ABORTED;
                }
				else
				{
                    /* Fee is still busy, try again next time */
                    Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_RD_BLOCK_BEFORE_WRITE;
                }
            }
			else
			{
                /* Statemashine still in the wait state. Otherwise the callback function for access in ini- or shutdown
                 * will not work proper!
                 * Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_RD_WAIT_READ; */

            }
			break;
        }

        case EEP_WR_RD_WAIT_READ:
        {
            /* If reading of the block is possible, the function EepAdapt_JobFinished is called by Fee.
             * Switching from EEP_WR_RD_WAIT_READ --> EEP_WR_RD_FINISHED.
             *
             * If reading of the block is not possible, the function EepAdapt_JobError is called by Fee.
             * Switched from EEP_WR_RD_WAIT_READ --> EEP_WR_PREP_ERROR_HEALING.
             * */
			 break;
        }

        case EEP_WR_RD_FINISHED:
        {
            /* reading of the current block was possible! Now it is necessary to update the Eep internal block
             * buffer with the new data and then start a write order. Because the checksum handling is done in
             * Fee, no additional verification is necessary in the adapter. */
            Blocknumber = xOrdptr_p->xBlkIdx_u16 ;          /* copy blocknumber from order to local variable */
            xOfs_u16     = xOrdptr_p->xOfs_u16;             /* copy offset from order to local variable */
            numBytes_u16 = xOrdptr_p->numBytes_u16;         /* copy number of byte from order to local variable */

			/* MISRA RULE 11.4 VIOLATION: Type cast neccessary and without a problem */
			ptrBlkBuf_pu8 = (uint8*)Eep_BlkBuf_au32;        /* pointer to the eep internal buffer */
            ptrData_pu8 = xOrdptr_p->adDataBuf_pu8;         /* pointer to the user data */
            for (i=0;i<numBytes_u16;i++)
			{
                /* update global buffer */
                ptrBlkBuf_pu8[xOfs_u16+i] = ptrData_pu8[i];
            }

            /* this is normaly not necessary, only because Fee_Write should be called only once */
            Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_WRITE_BLOCK;
			break;
        }

        case EEP_WR_PREP_ERROR_HEALING:

        {
            /* in case of error healing, the eep internal buffer should be initialized with replacement values
             * and the the new data will be copied over these values. */
            Blocknumber = xOrdptr_p->xBlkIdx_u16 ;          /* copy blocknumber from order to local variable */
            xOfs_u16     = xOrdptr_p->xOfs_u16;             /* copy offset from order to local variable */
            numBytes_u16 = xOrdptr_p->numBytes_u16;         /* copy number of byte from order to local variable */

   	        /* MISRA RULE 11.4 VIOLATION: Type cast neccessary and without a problem */
			ptrBlkBuf_pu8 = (uint8*)Eep_BlkBuf_au32;        /* pointer to the eep internal buffer */
            ptrData_pu8   = xOrdptr_p->adDataBuf_pu8;         /* pointer to the user data */
            Length      = EEP_GET_BLK_LENGTH(Blocknumber);

			if (EEP_GET_REPLACEMENTVALUES_ADDR(Blocknumber) != NULL_PTR)
			{
                ptrRepVal_cpu8 = (const uint8*) EEP_GET_REPLACEMENTVALUES_ADDR(Blocknumber);
                /* replacement values are available */
                for (i=0;i<Length;i++)
				{
                    ptrBlkBuf_pu8[i] = ptrRepVal_cpu8[i];
                }

                /* copy userdata in the eep buffer, over the replacement values */
                for (i=0;i<numBytes_u16;i++)
				{
                    ptrBlkBuf_pu8[i+xOfs_u16] = ptrData_pu8[i];
                }

                /* this is normaly not necessary, only because Fee_Write should be called only once */
                Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_WRITE_BLOCK;

            }
			else
			{
                /* reading is not possible and replacement values are not available */
                Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_ERROR;
            }
			break;
        }

        case EEP_WR_WRITE_BLOCK:
        {
            Blocknumber = xOrdptr_p->xBlkIdx_u16 ;          /* copy blocknumber from order to local variable */

            Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_WAIT_WRITE;

            /* copy block content hash (necessary for migration) behind the data in the block buffer. This is the
             * only place were Fee_Write is called inside the adapter, except ENVRAM handling. For Envram the content
             * hash is always the same and so a buffer update could be ignored. For Envram data is not copied in the
             * internal blockbuffer and so it is not possible to add an additional hash value! */
            Eep_CopyContentHash2BlkBuffer(Blocknumber);

   	        /* MISRA RULE 11.4 VIOLATION: Type cast neccessary and without a problem */
			if ( Fee_Write(EEP_GET_BLKID_FOR_FEE(Blocknumber), (uint8*)&Eep_BlkBuf_au32[0]) != E_OK)
			{
                if (Fee_GetStatus() == MEMIF_IDLE)
				{
                    /** Memstate is MEMIF_IDLE, nevertheless the order was not accepted --> Error!
                     *  Otherwise try again next time */
                    xFuncRetVal_u8 = EEP_ORDSTAT_E_ABORTED;
                }
				else
				{
                    /* Fee is still busy, try again next time */
                    Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_WRITE_BLOCK;
                }
            }
			else
			{
                /* Statemashine still in the wait state. Otherwise the callback function for access in ini- or shutdown
                 * will not work proper!
                 * Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_WAIT_WRITE; */
            }
			break;
        }

        case EEP_WR_WAIT_WRITE:
        {
            /* If reading of the block is possible, the function EepAdapt_JobFinished is called by Fee.
             * Switching from EEP_WR_WAIT_WRITE --> EEP_WR_FINISHED.
             *
             * If reading of the block is not possible, the function EepAdapt_JobError is called by Fee.
             * Switched from EEP_WR_WAIT_WRITE --> EEP_WR_ERROR.
             * */
			 break;
        }

        case EEP_WR_FINISHED:
        {
            /* writing was successfull --> Update blockstatus via return value and finish this
             * write request */
            xFuncRetVal_u8 = EEP_ORDSTAT_I_SUCCEEDED;
			break;
        }

        case EEP_WR_ERROR:
        default:
        {
            xFuncRetVal_u8 = EEP_ORDSTAT_E_ABORTED;
			break;
        }
    }

    /* If current order is not pending reset state machine */
    if (xFuncRetVal_u8 != EEP_ORDSTAT_I_PENDING)
    {
        /* reset statemashine if state is not pending anymore */
        Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_INIT;
        if (xFuncRetVal_u8 != EEP_ORDSTAT_I_SUCCEEDED)
		{
            /* copy blocknumber from order to local variable */
            Blocknumber = xOrdptr_p->xBlkIdx_u16 ;
            EEP_UPDATE_BLK_STATE(Blocknumber, (uint16)EEP_STAT_WR_ERROR_MSK);
        }
    }
    return(xFuncRetVal_u8);
}

/**
 ***************************************************************************************************
 * Proccessing of an Envram write order
 *
 * This function will execute a write order. Data is transfered from user buffer to memory media.
 *
 * \param   xOrdptr_p   Pointer to current entry in order buffer
 * \return  Order status information
 * \retval  EEP_ORDSTAT_I_PENDING       Order is accepted but not processed.
 * \retval  EEP_ORDSTAT_I_SUCCEEDED     Order is processed successfully.
 * \retval  EEP_ORDSTAT_E_ABORTED       A internal error occurs, the order is aborted.
 ***************************************************************************************************
 */
uint8 Eep_WrOrderForEnvram(Eep_OrderStruct_t const *xOrdptr_p)
{
    uint16 Blocknumber;
    uint8 xFuncRetVal_u8 = EEP_ORDSTAT_I_PENDING;    /* Return value of this function */
    uint8* ptrData_pu8;
    switch (Eep_GlobVars_s.Eep_stWrOrder_e)
    {
        case EEP_WR_INIT:
        case EEP_WR_RD_BLOCK_BEFORE_WRITE:
        case EEP_WR_RD_WAIT_READ:
        case EEP_WR_RD_FINISHED:
        case EEP_WR_PREP_ERROR_HEALING:
        case EEP_WR_WRITE_BLOCK:
        {
            Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_WAIT_WRITE;
            Blocknumber = xOrdptr_p->xBlkIdx_u16 ;          /* copy blocknumber from order to local variable */
            ptrData_pu8 = xOrdptr_p->adDataBuf_pu8;
            if ( Fee_Write(EEP_GET_BLKID_FOR_FEE(Blocknumber), (uint8*)&ptrData_pu8[0]) != E_OK)
			{
                if (Fee_GetStatus() == MEMIF_IDLE)
				{
                    /** Memstate is MEMIF_IDLE, nevertheless the order was not accepted --> Error!
                     *  Otherwise try again next time */
                    xFuncRetVal_u8 = EEP_ORDSTAT_E_ABORTED;
                }
				else
				{
                    /* Fee is still busy, try again next time */
                    Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_INIT;
                }
            }
			else
			{
                /* Statemashine still in the wait state. Otherwise the callback function for access in ini- or shutdown
                 * will not work proper!
                 * Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_WAIT_WRITE; */
            }
			break;
        }

        case EEP_WR_WAIT_WRITE:
        {
            /* If reading of the block is possible, the function EepAdapt_JobFinished is called by Fee.
             * Switching from EEP_WR_WAIT_WRITE --> EEP_WR_FINISHED.
             *
             * If reading of the block is not possible, the function EepAdapt_JobError is called by Fee.
             * Switched from EEP_WR_WAIT_WRITE --> EEP_WR_ERROR.
             * */
			 break;
        }

        case EEP_WR_FINISHED:
        {
            /* writing was successfull --> Update blockstatus via return value and finish this
             * write request */
            xFuncRetVal_u8 = EEP_ORDSTAT_I_SUCCEEDED;
			break;
        }

        case EEP_WR_ERROR:
        default:
        {
            xFuncRetVal_u8 = EEP_ORDSTAT_E_ABORTED;
			break;
        }
    }

    /* If current order is not pending reset state machine */
    if (xFuncRetVal_u8 != EEP_ORDSTAT_I_PENDING)
    {
        /* reset statemashine if state is not pending anymore */
        Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_INIT;
        if (xFuncRetVal_u8 != EEP_ORDSTAT_I_SUCCEEDED)
		{
            /* copy blocknumber from order to local variable */
            Blocknumber = xOrdptr_p->xBlkIdx_u16 ;
            EEP_UPDATE_BLK_STATE(Blocknumber, (uint16)EEP_STAT_WR_ERROR_MSK);
        }
    }
    return(xFuncRetVal_u8);
}

/**
 ***************************************************************************************************
 * Proccessing of an Envram write order
 *
 * This function will execute a write order. Data is transfered from user buffer to memory media.
 *
 * \param   xOrdptr_p   Pointer to current entry in order buffer
 * \return  Order status information
 * \retval  EEP_ORDSTAT_I_PENDING       Order is accepted but not processed.
 * \retval  EEP_ORDSTAT_I_SUCCEEDED     Order is processed successfully.
 * \retval  EEP_ORDSTAT_E_ABORTED       A internal error occurs, the order is aborted.
 ***************************************************************************************************
 */
uint8 Eep_InvOrder(Eep_OrderStruct_t const *xOrdptr_p)
{
    uint16 Blocknumber;
    uint8 xFuncRetVal_u8 = EEP_ORDSTAT_I_PENDING;    /* Return value of this function */
    switch (Eep_GlobVars_s.Eep_stInvOrder_e)
    {
        case EEP_INV_INIT:
        {
            Blocknumber = xOrdptr_p->xBlkIdx_u16;
            Eep_GlobVars_s.Eep_stInvOrder_e = EEP_INV_WAIT;
            if (Fee_InvalidateBlock(EEP_GET_BLKID_FOR_FEE(Blocknumber)) != E_OK)
			{
                if (Fee_GetStatus() == MEMIF_IDLE)
				{
                    /** Memstate is MEMIF_IDLE, nevertheless the order was not accepted --> Error!
                     *  Otherwise try again next time */
                    xFuncRetVal_u8 = EEP_ORDSTAT_E_ABORTED;
                }
				else
				{
                    /* Fee is still busy, try again next time */
                    Eep_GlobVars_s.Eep_stInvOrder_e = EEP_INV_INIT;
                }
            }
			else
			{
                /* Statemashine still in the wait state. Otherwise the callback function for access in ini- or shutdown
                 * will not work proper!
                 * Eep_GlobVars_s.Eep_stInvOrder_e = EEP_INV_WAIT; */
            }
			break;
        }

        case EEP_INV_WAIT:
        {
            /* If invalidating of the block is possible, the function EepAdapt_JobFinished is called by Fee.
             * Switching from EEP_INV_WAIT --> EEP_INV_FINISHED.
             *
             * If invalidating of the block is not possible, the function EepAdapt_JobError is called by Fee.
             * Switched from EEP_INV_WAIT --> EEP_INV_ERROR.
             * */
			 break;
        }

        case EEP_INV_FINISHED:
        {
            /* writing was successfull --> Update blockstatus via return value and finish this
             * write request */
            xFuncRetVal_u8 = EEP_ORDSTAT_I_SUCCEEDED;
			break;
        }

        case EEP_INV_ERROR:
        default:
        {
            xFuncRetVal_u8 = EEP_ORDSTAT_E_ABORTED;
			break;
        }
    }

    /* If current order is not pending reset state machine */
    if (xFuncRetVal_u8 != EEP_ORDSTAT_I_PENDING)
    {
        /* reset statemashine if state is not pending anymore */
        Eep_GlobVars_s.Eep_stInvOrder_e = EEP_INV_INIT;
        if (xFuncRetVal_u8 != EEP_ORDSTAT_I_SUCCEEDED)
		{
            /* copy blocknumber from order to local variable */
            Blocknumber = xOrdptr_p->xBlkIdx_u16 ;
            EEP_UPDATE_BLK_STATE(Blocknumber, (uint16)EEP_STAT_WR_ERROR_MSK);
        }
    }
    return(xFuncRetVal_u8);
}
#define RBA_EEPADAPTDGS_STOP_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
