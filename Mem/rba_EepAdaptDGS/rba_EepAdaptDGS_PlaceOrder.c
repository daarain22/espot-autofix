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
#include "WdgIf.h"
#include "rba_SyC.h"

#if (EEP_ADAPTER_USED == 1)
#define RBA_EEPADAPTDGS_START_SEC_LABEL_ONLY
#include "rba_EepAdaptDGS_MemMap.h"
    /* MISRA RULE 8.8 VIOLATION: Variable is a linker label */
    extern uint32 __ASW_STACK0_START[];
    /* MISRA RULE 8.8 VIOLATION: Variable is a linker label */
    extern uint32 __ASW_STACK0_END[];
    /* MISRA RULE 8.8 VIOLATION: Variable is a linker label */
    extern uint32 __ASW_STACK1_START[];
    /* MISRA RULE 8.8 VIOLATION: Variable is a linker label */
    extern uint32 __ASW_STACK1_END[];
    /* MISRA RULE 8.8 VIOLATION: Variable is a linker label */
    extern uint32 __ASW_STACK2_START[];
    /* MISRA RULE 8.8 VIOLATION: Variable is a linker label */
    extern uint32 __ASW_STACK2_END[];
#define RBA_EEPADAPTDGS_STOP_SEC_LABEL_ONLY
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"
    /* Fifo for read/write orders. After any kind of reset the queue-handling is stopped and all entries
     * should be erase. */
    Eep_OrderStruct_t Eep_OrderFifo_a[EEP_FIFO_SIZE];
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
/**
 ***************************************************************************************************
 * Searchfor a free entry in the EEP order queue and place an order.
 *
 * EEP provides an order queue (FIFO) for read, write and initialization accesses to a memory media.
 * The order queue is necessary, because such orders need time for their processing. This function
 * searchs for a free entry in the EEP order queue and places an order, if an free place war found.
 *
 * \param   xBlkIdx_u16     Index of the block
 * \param   xOfs_u16        Offset between the first byte of the block and the first byte of the
 *                          data element
 * \param   numBytes_u16    Number of data bytes
 * \param   xBuf_p          Pointer to starting address of a write or Read buffer
 * \param   stOrder_pu8     Pointer to order status information
 *                          This parameter is used to get status feedback from the order queue.
 *                          Do not use the same order status parameter several times, please wait
 *                          until an accepted order is processed successfully or aborted with a
 *                          warning or error.
 * \param   xMode_e         Mode of the order. Following values are possible:
 *                          - EEP_MODE_READ
 *                          - EEP_MODE_WRITE
 * \return  Returns a enumerator value (depending to the given mode) to show, if an order is
 *          accepted or fifo is full
 * \retval  EEP_READ_I_ACCEPTED
 * \retval  EEP_READ_W_FIFO_FULL
 * \retval  EEP_READ_E_WRG_PARAM
 * \retval  EEP_WRITE_I_ACCEPTED
 * \retval  EEP_WRITE_W_FIFO_FULL
 * \retval  EEP_WRITE_E_WRG_PARAM
 * \retval  EEP_INIT_I_ACCEPTED
 * \retval  EEP_INIT_W_FIFO_FULL
 * \retval  EEP_INIT_E_WRG_PARAM
 * \usedresources   Cpu_DisableInt
 * \usedresources   Cpu_EnableInt
 ***************************************************************************************************
 */
uint8 Eep_PlaceOrder(uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16,
                                   void* xBuf_p, uint8* stOrder_pu8, Eep_Mode_t xMode_e)
{
    Eep_OrderStruct_t*  xOrderPtr_p;    /* Pointer to order fifo struct */
    uint8               ctFifoPos_u8;   /* Index to order fifo */
    uint8               checkPollingMode_u8 = 0;
    uint8               stRetVal_e = EEP_MB_FIFO_FULL;     /* Return value of the function */

    /* Start value of index of order fifo */
    ctFifoPos_u8 = 0xFF;

    /* Search for free fifo entry */
    /* check if parameters are inside valid range. Normaly this check is not necessary but with the experience of EDC16
     * and Mx17 we can not be sure that the interfaces are used correctly. Additional the Orderstatus should be checked
     * against addresses on the stack! */
    /* MISRA RULE 12.1 VIOLATION: Linker labels used for check of stack */
    if ((xBlkIdx_u16 < EEP_NUM_MX17_BLOCKS) &&    /* Blockindex is in a valid range */
        (((xOfs_u16+numBytes_u16)<=Eep_BlkProp_cas[xBlkIdx_u16].xBlkLen_u16) ||
         (((xOfs_u16+numBytes_u16)<=Eep_BlkProp_cas[xBlkIdx_u16].xBlkLen_u16+4) &&  (Eep_stMain == EEP_INI_INTERNAL))) &&
        #if ((defined RBA_MEMLAY_STACK_CPU0) && (RBA_MEMLAY_STACK_CPU0 > 0))
        ((xBuf_p < (void*)__ASW_STACK0_START) || (xBuf_p > (void*)__ASW_STACK0_END) || (Eep_stMain == EEP_INI_INTERNAL)) &&
       	/* MISRA RULE 11.4 VIOLATION: Type cast neccessary and without a problem */
        ((stOrder_pu8 < (uint8*)__ASW_STACK0_START) || (stOrder_pu8 > (uint8*)__ASW_STACK0_END) || (Eep_stMain == EEP_INI_INTERNAL)) &&
        #endif
        #if ((defined RBA_MEMLAY_STACK_CPU1) && (RBA_MEMLAY_STACK_CPU1 > 0))
        ((xBuf_p < (void*)__ASW_STACK1_START) || (xBuf_p > (void*)__ASW_STACK1_END) || (Eep_stMain == EEP_INI_INTERNAL)) &&
       	/* MISRA RULE 11.4 VIOLATION: Type cast neccessary and without a problem */
        ((stOrder_pu8 < (uint8*)__ASW_STACK1_START) || (stOrder_pu8 > (uint8*)__ASW_STACK1_END) || (Eep_stMain == EEP_INI_INTERNAL)) &&
        #endif
        #if ((defined RBA_MEMLAY_STACK_CPU2) && (RBA_MEMLAY_STACK_CPU2 > 0))
        ((xBuf_p < (void*)__ASW_STACK2_START) || (xBuf_p > (void*)__ASW_STACK2_END) || (Eep_stMain == EEP_INI_INTERNAL)) &&
       	/* MISRA RULE 11.4 VIOLATION: Type cast neccessary and without a problem */
        ((stOrder_pu8 < (uint8*)__ASW_STACK2_START) || (stOrder_pu8 > (uint8*)__ASW_STACK2_END) || (Eep_stMain == EEP_INI_INTERNAL)) &&
        #endif
         ((xBuf_p != NULL_PTR) || ((xBuf_p == NULL_PTR) && (xMode_e == EEP_MODE_INVALIDATE))) &&
         (stOrder_pu8 != NULL_PTR)
		)
    {
        /* Usage of locks of Fee, makes integration easier */
        SchM_Enter_Fee();

        if (Eep_OrderFifo_a[Eep_GlobVars_s.Eep_OrdFifoPlacePos_u8].stUsage_u8 == EEP_ENTRY_NOTUSED)
        {
            /* A free fifo entry was found, mark this entry now as used */
            Eep_OrderFifo_a[Eep_GlobVars_s.Eep_OrdFifoPlacePos_u8].stUsage_u8 = EEP_ENTRY_USED;

            /* Save the order fifo position to be able to place the actual order later */
            ctFifoPos_u8 = Eep_GlobVars_s.Eep_OrdFifoPlacePos_u8;

            /* Adress the next order fifo entry */
            Eep_GlobVars_s.Eep_OrdFifoPlacePos_u8++;
            Eep_GlobVars_s.Eep_OrdFifoPlacePos_u8 &= EEP_FIFO_IDX_MSK;
        }
        /* Usage of locks of Fee, makes integration easier */
        SchM_Exit_Fee();

        /* Place an order if a free fifo entry was found */
        if (ctFifoPos_u8 < EEP_FIFO_SIZE)
        {
            *stOrder_pu8 = EEP_ORDSTAT_I_PENDING;

            xOrderPtr_p = &Eep_OrderFifo_a[ctFifoPos_u8];

            xOrderPtr_p -> xBlkIdx_u16   = xBlkIdx_u16;
            xOrderPtr_p -> xOfs_u16      = xOfs_u16;
            xOrderPtr_p -> numBytes_u16  = numBytes_u16;
            xOrderPtr_p -> adDataBuf_pu8 = (uint8*)xBuf_p;
            xOrderPtr_p -> stOrder_pu8   = stOrder_pu8;
            xOrderPtr_p -> stMode_u8     = xMode_e;
            RBA_BSWSRV_SET_SEQUENCE_POINT();
            xOrderPtr_p -> stUsage_u8    = EEP_ENTRY_PLACED;
            /* Return that order is accepted, use independend return value define */
            stRetVal_e = EEP_MB_ACCEPTED;

            /* check if polling mode is active. In this case the OrderFifoProc has to be called manually */
            if ((Eep_stMain < EEP_NORMAL_RUN) || (Eep_stMain > EEP_PREDRV_RUN))
            {
                checkPollingMode_u8 = 1;
            }

            /* in case of initialization of shutdown it is necessary to call Eep_OrderFifoProc manually */
            while (checkPollingMode_u8 > 0)
            {
                Eep_OrderFifoProc();
				/* Call Fee/Fls */
				Fee_MainFunction();
				Fls_MainFunction();

				if (Eep_stMain == EEP_SHUTDWN_RUN)
		        {
	                WdgIf_Rb_WatchDogHandle();

	                // Check for wakeup events
	                rba_SyC_ShutdownServices_CheckWakeup();
		        }

				/* Check status of Eep order and status of MemIf (Fee + Fls) */
                if ((xOrderPtr_p -> stUsage_u8 == EEP_ENTRY_NOTUSED) && (MEMIF_BUSY != MemIf_Rb_GetStatus()))
                {
                    /* if queue is empty again, local polling mode coule be finished */
                    checkPollingMode_u8 = 0;
                }
            }
        }
        else
        {
            /* Fifo is full, no order can be placed, use independend return value define */
            stRetVal_e = EEP_MB_FIFO_FULL;
        }
    }
	else
	{
        /* wrong parameter given to place order. This should never happen. If you see this line while debugging, please
         * contact directly the repsonsible for the function using Eep. (therefore see Stack) */
        stRetVal_e = EEP_MB_WRG_PARAM;
    }

    return stRetVal_e;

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
