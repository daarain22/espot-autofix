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
 * Places an order to read a block or an element of a block from a memory media to a buffer which
 * is provided by the user.
 *
 * EEP provides an order queue (FIFO) for read, write and initialization accesses to a memory media.
 * The order queue is necessary, because such orders need time for their processing. A read order
 * must be placed by calling the function Eep_Read only one time. The return value of Eep_Read gives
 * information about success or failure of placing this order. To check the order processing state
 * the order status information must be interpreted. The user must wait until the processing of the
 * reading order is finished. Only after that the read data are valid.
 * This function distinguishes two mistake cases. On the one hand a mistake can appear with the
 * acceptance of an order, or on the other hand the execution of the order can fail. Mistakes by the
 * acceptance of an order are informed in the return value of the function and mistakes by the
 * execution are informed in the status information.
 * The configuration tool generates defines with logical names for following parameters:
 * blkIdx_u16, offset_u16 and numBytes_u16.
 * The defines exists for all blocks and all elements inside the blocks. Call this function only by
 * using a generated define.
 *
 * \param   xBlkIdx_u16     Index of the block
 * \param   xOfs_u16        Offset between the first byte of the block and the first byte of the
 *                          data element
 * \param   numBytes_u16    Number of data bytes
 * \param   xRdBuf_p        Pointer to starting address of a read buffer. Size of read buffer must
 *                          be sufficient to hold all read data bytes.
 * \param   stOrder_pu8     Pointer to order status information.
 *                          This parameter is used to get status feedbacks from the order queue.
 *                          Do not use the same order status parameter several times, please wait
 *                          until an accepted order is processed successfully or aborted with a
 *                          warning or error.
 *
 * \return  Possible return values from the function Eep_Read
 * \retval  EEP_READ_I_ACCEPTED         Order is accepted and will be processed as quickly as
 *                                      possible.
 * \retval  EEP_READ_W_FIFO_FULL        Order-FIFO is full, calling process has to wait until there
 *                                      is free capacity. The order will not be processed.
 * \retval  EEP_READ_E_WRG_PARAM        A given parameter list of Eep_Read is wrong.
 *                                      The following cases produce this return value:
 *                                      - A block index (xBlkIdx_u16) is given which does not exist
 *                                      - The block offset (xOfs_u16) is bigger than the length of
 *                                        the block
 *                                      - The number of data bytes of the block (numBytes_u16) is
 *                                        bigger than the length of the block or it is 0
 *                                      - The pointer to starting address of the read buffer
 *                                        (xRdBuf_p) is a null-pointer
 *                                      - The pointer to order status information (stOrder_pu8) is
 *                                        a null pointer
 *
 * \return  Possible order status unformation (Parameter stOrder_pu8)
 * \retval  EEP_ORDSTAT_I_PENDING       Order is accepted but not processed.
 * \retval  EEP_ORDSTAT_I_SUCCEEDED     Order is processed successfully.
 * \retval  EEP_ORDSTAT_W_REPL_VALUES   There is a failure in reading data (checksum error),
 *                                      replacement values are given. If no replacement values are
 *                                      defined default values will be given.
 * \retval  EEP_ORDSTAT_W_HIST_VALUES   There is a failure in reading data (checksum error),
 *                                      history values are given. (Only in emulation)
 * \retval  EEP_ORDSTAT_W_INVLD_VALUES  There is a failure in reading data (checksum error),
 *                                      inconsistent data will be given if no replacement values
 *                                      are defined.
 * \retvla  EEP_ORDSTAT_E_ABORTED       A internal error occurs, the order is aborted.
 *
 * \seealso         Eep_Write
 * \seealso         Eep_Init
 ***************************************************************************************************
 */
uint8  Eep_Read (uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16, void* xRdBuf_p, uint8* stOrder_pu8)
{
    return (Eep_PlaceOrder(xBlkIdx_u16, xOfs_u16, numBytes_u16, xRdBuf_p, stOrder_pu8, EEP_MODE_READ));
}

/**
 ***************************************************************************************************
 * Reads a block or an element of a block from EEPRAM to a buffer which is provided by the user.
 *
 * The function Eep_ReadRam reads data from EEPRAM to the buffer immediately. There is no order
 * queue provided. Eep_ReadRam checks the block checksum (if the block is configured to have a
 * checksum in EEPRAM).
 * The user must wait until reading data is finished. Only after that the read data are valid.
 * The function checks several mistake cases which cause a corresponding return value
 * The configuration tool generates defines with logical names for following parameters:
 * blkIdx_u16, offset_u16 and numBytes_u16.
 * The defines exists for all blocks and all elements inside the blocks.
 * Call this function only by using a generated define.
 *
 * \param   xBlkIdx_u16     Index of the block
 * \param   xOfs_u16        Offset between the first byte of the block and the first byte of the
 *                          data element
 * \param   numBytes_u16    Number of data bytes
 * \param   xRdBuf_p        Pointer to starting address of a read buffer.
 *                          Size of read buffer must be sufficient to hold all read data bytes.
 *
 * \return  Eep_ReadRam returns an enumerator with following possible values:
 * \retval  EEP_READRAM_I_SUCCEEDED       Reading data finishes without errors
 * \retval  EEP_READRAM_E_WRG_PARAM       The given parameter list of Eep_ReadRam is wrong
 *                                        The following cases produce this return value:
 *                                        - A block index (xBlkIdx_u16) is given which does not
 *                                          exist
 *                                        - The block offset (xOfs_u16) is bigger than the length
 *                                          of the block
 *                                        - The number of data bytes of the block (numBytes_u16)
 *                                          is bigger than the length of the block or it is 0
 *                                        - The pointer to starting address of the read buffer
 *                                          (xRdBuf_p) is a null-pointer
 * \retval  EEP_READRAM_E_WRG_CHKSUM      Checksum of the block is wrong
 * \retval  EEP_READRAM_E_BLK_NOT_IN_RAM  Block is not mirrored in EEPRAM
 *
 * \seealso Eep_WriteRam
 * \seealso Eep_InitRam
 * \usedresources SrvB_MemCopy
 * \usedresources SrvB_MemFill
 * \usedresources Cpu_CalcCRC
 ***************************************************************************************************
 */
uint8 Eep_ReadRam(uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16, void* xRdBuf_p)
{
    uint16 i;
    uint8* ptrRam_pu8;
	const  uint8* ptrReplace_pu8;
    uint8* ptrTarget_pu8;
    uint32 RamCs_u32;
    uint8  xRetVal_u8 = EEP_READRAM_I_SUCCEEDED;
	uint32 adCS_u32;

    ptrTarget_pu8 = (uint8*)xRdBuf_p;

    /* check if the block is configured for Eepram */
    if(EEP_GET_EEPRAM_ADDR(xBlkIdx_u16) != NULL_PTR)
	{
        /* check if the block has a checksum in Ram */
        ptrRam_pu8 = EEP_GET_EEPRAM_ADDR(xBlkIdx_u16);

        if (EEP_GET_CHECKSUM_IN_RAM(xBlkIdx_u16) != 0)
		{

            /* Usage of locks of Fee, makes integration easier */
            SchM_Enter_Fee();

            /* if this is a blcokwrite request, there is no need to verify the blockchecksum
             * before copying the data
             */

            /* in case of an element write it is necessary to verify the blockchecksum before
             * copying the data. */
            /* copy checksum to 32bit variable */
          	/* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
            adCS_u32 = (uint32)&EEP_GET_RAM_CRC(xBlkIdx_u16);
          	/* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
            RamCs_u32 = *((uint32*)adCS_u32);


            if (RamCs_u32 == EEP_CRC_COPY_FINISHED)
			{
                /* checksum is correct --> Update block */
                for (i=0;i<numBytes_u16;i++)
				{
                    ptrTarget_pu8[i] = ptrRam_pu8[i+xOfs_u16];
                }
            }
			else
			{
				/* "checksum" of data in RAM is invalid */

				/* check if the block has replacement values configured */
				ptrReplace_pu8 = EEP_GET_REPLACEMENTVALUES_ADDR(xBlkIdx_u16);

				if (ptrReplace_pu8 != NULL_PTR){
					/* replacement values available --> copy replacement values to used buffer */
					for (i=0;i<numBytes_u16;i++)
					{
						ptrTarget_pu8[i] = ptrReplace_pu8[i+xOfs_u16];
					}
				}else{
					/* no replacement values available --> provide inconsistent data */
	                for (i=0;i<numBytes_u16;i++)
					{
						ptrTarget_pu8[i] = ptrRam_pu8[i+xOfs_u16];
					}
				}
                xRetVal_u8 = EEP_READRAM_E_WRG_CHKSUM;
            }

            /* Usage of locks of Fee, makes integration easier */
            SchM_Exit_Fee();

        }
		else
		{
            /* block has no checksum in RAM -> copy values directly in the RAM */
            for (i=0;i<numBytes_u16;i++)
			{
                ptrTarget_pu8[i] = ptrRam_pu8[i+xOfs_u16];
            }
        }
    }
	else
	{
        xRetVal_u8 = EEP_READRAM_E_BLK_NOT_IN_RAM;
    }

    return (xRetVal_u8);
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
