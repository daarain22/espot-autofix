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
/** ********************************************************************************************************************
 * Places an order to write a block or an element of a block to a memory media from a buffer which
 * is pro-vided by the user. This order is placed by the function Eep_PlaceOrder.
 *
 * EEP provides an order queue (FIFO) for read, write and initialization accesses to a memory media.
 * The order queue is necessary, because such orders need time for their processing. A write order
 * must be placed by calling the function Eep_Write only one time. The return value of Eep_Write
 * gives information about success or failure of placing this order. To check order processing state
 * the order status information must be interpreted. The user must wait until the processing of the
 * writing order is finished. The data in buffer should not be changed in this time.
 * Data in EEPRAM will be updated too. (But only if the considered block is mirrored in EEPRAM.)
 * This function distinguishes two mistake cases. On the one hand a mistake can appear with the
 * acceptance of an order, or on the other hand the execution of the order can fail. Mistakes by the
 * acceptance of an order are informed in the return value of the function and mistakes by the
 * execution are informed in the status information
 * The configuration tool generates defines with logical names for following parameters:
 * blkIdx_u16, offset_u16 and numBytes_u16.
 * The defines exists for all blocks and all elements inside the blocks. Call this function only by
 * using a generated define.
 *
 * \param   xBlkIdx_u16     Index of the block
 * \param   xOfs_u16        Offset between the first byte of the block and the first byte of the
 *                          data element
 * \param   numBytes_u16    Number of data bytes
 * \param   xWrBuf_p        Pointer to starting address of a write buffer
 * \param   stOrder_pu8     Pointer to order status information
 *                          This parameter is used to get status feedback from the order queue.
 *                          Do not use the same order status parameter several times, please wait
 *                          until an accepted order is processed successfully or aborted with a
 *                          warning or error.
 *
 * \return  Possible return values from the function Eep_Write
 * \retval  EEP_WRITE_I_ACCEPTED        Order is accepted and will be processed.
 * \retval  EEP_WRITE_W_FIFO_FULL       Order-FIFO is full, calling process has to wait until there
 *                                      is free capacity.
 * \retval  EEP_WRITE_E_WRG_PARAM       The given parameter list of Eep_Write is wrong.
 *                                      The following cases produce this return value:
 *                                      - A block index (xBlkIdx_u16) is given which does not exist
 *                                      - The block offset (xOfs_u16) is bigger than the length of
 *                                        the block
 *                                      - The number of data bytes of the block (numBytes_u16) is
 *                                        bigger than the length of the block or it is 0
 *                                      - The pointer to starting address of the write buffer
 *                                        (xWrBuf_p) is a null-pointer
 *                                      - The pointer to order status information (stOrder_pu8) is
 *                                        a null pointer
 *                                      - Function is called in Ini or IniEnd task
 *
 * \return  Possible order status unformation (Parameter stOrder_pu8)
 * \retval  EEP_ORDSTAT_I_PENDING       Order is accepted but not processed.
 * \retval  EEP_ORDSTAT_I_SUCCEEDED     Order is processed successfully.
 * \retval  EEP_ORDSTAT_E_ABORTED       A internal error occurs, the order is aborted.
 *
 * \seealso         Eep_Read
 * \seealso         Eep_Init
 ******************************************************************************************************************** */
uint8  Eep_Write (uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16, void* xWrBuf_p, uint8* stOrder_pu8)
{
    uint8 stReturn_u8 = EEP_WRITE_E_WRG_PARAM;

    /* Eep_stMain is set in the Fee_Adapter_Ini to EEP_NORMAL_RUN and so writing during firstinitialization or migration
     * is possible */
    if (Eep_stMain == EEP_INI_RUN)
	{
        /* A call of this function in Ini/IniEnd task is not supported.
           Return with negative response. */
        *stOrder_pu8 = EEP_ORDSTAT_E_ABORTED;
    }
    else
	{
        stReturn_u8 = Eep_PlaceOrder(xBlkIdx_u16, xOfs_u16, numBytes_u16, xWrBuf_p, stOrder_pu8, EEP_MODE_WRITE);

        /** Normaly write counters should be incremented each time a block is written. In difference to old Mx17
         *  Eep-Driver the Eep_Write interface is also used e.g. for RAM-Mirror-Saving. Because of this, not each
         *  time while Eep_Write is called, this order is from application SW. The counter has to be incremented if:
         *  - Order was accepted by Fee (stReturn_u8 != EEP_WRITE_W_FIFO_FULL)
         *  - this function call is not because of Eepram-Saving (Eep_stPostDrv != EEP_POSTDRV_SAVEBLK_PENDING)
         *  - this is not the Envram (xBlkIdx_u16 != EEP_GET_BLK_IDX(EEP_ENVRAM))
         *  - this is not the Eep environment block (xBlkIdx_u16 != EEP_GET_BLK_IDX(EEP_ENVRAMSTATE)) */
        if ((stReturn_u8 != EEP_WRITE_W_FIFO_FULL) &&
            (Eep_stPostDrv != EEP_POSTDRV_SAVEBLK_PENDING) &&
            (xBlkIdx_u16 != EEP_GET_BLK_IDX(EEP_ENVRAM)) &&
            (xBlkIdx_u16 != EEP_GET_BLK_IDX(EEP_ENVRAMSTATE)))
        {
            Eep_ctAbsCallWrFkt++;
            Eep_xBlockIndex_u16 = xBlkIdx_u16;

            /* this condition should prevent that the variable Eep_ctCallWrFkt will overflow */
            if (Eep_ctCallWrFkt < 0xFFFF)
            {
                Eep_ctCallWrFkt++;

                /* if the value is greater then the max.value, update max. value */
                if (Eep_ctCallWrFkt > Eep_ctMaxCallWrFkt)
                {
                    Eep_ctMaxCallWrFkt = Eep_ctCallWrFkt;
                }
            }
        }
        if (stReturn_u8 != EEP_WRITE_W_FIFO_FULL)
		{
            /* check if block is located also in Eepram is not necessary, this will be internally handeled by
             * Eep_WriteRam. The update should be done only if the write was accepted by Fee... */
            Eep_WriteRam(xBlkIdx_u16, xOfs_u16, numBytes_u16, xWrBuf_p);
        }
    }
    return stReturn_u8;
}
/**
 ***************************************************************************************************
 * Writes a block or an element of a block to EEPRAM from a buffer which is provided by the user.
 *
 * The function Eep_WriteRam writes data from the data buffer to EEPRAM immediately. There is no
 * order queue provided. Eep_WriteRam updates the block checksum (if the block is configured to have
 * a checksum in EEPRAM).
 * The user must wait until writing data is finished. The data in buffer should not be changed in
 * this time.
 * The function checks several mistake cases which cause a corresponding return value
 * The configuration tool generates defines with logical names for following parameters:
 * blkIdx_u16, offset_u16 and numBytes_u16.
 * The defines exists for all blocks and all elements inside the blocks.
 * Call this function only by using a generated define.
 *
 * \param   xBlkIdx_u16     Index of the block.
 * \param   xOfs_u16        Offset between the first byte of the block and the first byte of the
 *                          data element
 * \param   numBytes_u16    Number of data bytes
 * \param   xWrBuf_p        Pointer to starting address of a write buffer
 *
 * \return  Eep_WriteRam returns an enumerator with following possible values:
 * \retval  EEP_WRITERAM_I_SUCCEEDED       Writing data finishes without errors
 * \retval  EEP_WRITERAM_E_WRG_PARAM       The given parameter list of Eep_WriteRam is wrong
 *                                         The following cases produce this return value:
 *                                         - A block index (xBlkIdx_u16) is given which does not
 *                                           exist
 *                                         - The block offset (xOfs_u16) is bigger than the length
 *                                           of the block
 *                                         - The number of data bytes of the block (numBytes_u16)
 *                                           is bigger than the length of the block or it is 0
 *                                         - The pointer to starting address of the write buffer
 *                                           (xWrBuf_p) is a null-pointer
 * \retval  EEP_WRITERAM_E_BLK_NOT_IN_RAM  Block is not mirrored in EEPRAM
 * \retval  EEP_WRITERAM_E_SWOFF_ACTIVE    The PostDrive or PreDrive state is active and EEPRAM will
 *                                         be saved automatically to a memory media. While this is
 *                                         carried out no writing operation is allowed to EEPRAM.
 *                                         Data can only be read from EEPRAM.
 *
 * \seealso Eep_ReadRam
 * \seealso Eep_InitRam
 * \usedresources SrvB_MemCopy
 * \usedresources Cpu_CalcCRC
 ***************************************************************************************************
 */
uint8 Eep_WriteRam(uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16, void* xWrBuf_p)
{
    uint16 i;
    uint8* ptrRam_pu8;
    uint8* ptrSrc_pu8;
    uint8  xRetVal_u8 = EEP_WRITERAM_I_SUCCEEDED;
	uint32 adCS_u32;

    ptrSrc_pu8 = (uint8*)xWrBuf_p;

    /* Check if Post-/Predrivesaving is active. In this case an update is not possible for the block which is currently
     * stored in afterrun. */
    if ((Eep_stMain <= EEP_NORMAL_RUN) || (Eep_stMain >= EEP_FIRSTINIT_INI) || (Eep_PostdrvBlkIdx_s16 != xBlkIdx_u16))
    {
        /* check if the block is configured for Eepram */
        if(EEP_GET_EEPRAM_ADDR(xBlkIdx_u16) != NULL_PTR)
		{
            /* check if the block has a checksum in Ram */
            ptrRam_pu8 = EEP_GET_EEPRAM_ADDR(xBlkIdx_u16);

            if (EEP_GET_CHECKSUM_IN_RAM(xBlkIdx_u16) != 0)
			{
                /* Usage of locks of Fee, makes integration easier */
                SchM_Enter_Fee();

                /* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
				adCS_u32 = (uint32)&EEP_GET_RAM_CRC(xBlkIdx_u16);

                /* If this is a blockwrite request, there is no need to verify the blockchecksum
                 * before copying the data. This saves little bit runtime. */
                if ((xOfs_u16 == 0) && (numBytes_u16 == EEP_GET_BLK_LENGTH(xBlkIdx_u16)))
				{
                    /* whole block has to be written. Check if checksum is valid is not necessary for blockaccess,
                     * because all data will be updated with the new values. */

					/* this is a block write access, because all data will be copied, "checksum" will be marked as valid, copying started */
        	        /* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
					*((uint32*)adCS_u32) = (uint32)EEP_CRC_START_COPY;
                }
				else
				{
                    /* in case of an element write it is necessary to verify the blockchecksum before
                     * copying the data. */
                    /* copy checksum to 32bit variable */

					/* check if block in RAM is invalid! */
        	        /* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
                    if (*((uint32*)adCS_u32) != EEP_CRC_COPY_FINISHED)
					{
                        /* blockchecksum is invalid --> do not update RAM-Mirror and return an error code. */
                        xRetVal_u8 = EEP_WRITERAM_E_BLK_NOT_IN_RAM;
        	            /* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
						*((uint32*)adCS_u32) = EEP_CRC_INVALID;
                    }
					else
					{
						/* blockchecksum is currently valid, "checksum" will be marked as valid, copying started */
        	            /* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
						*((uint32*)adCS_u32) = EEP_CRC_START_COPY;
					}
                }

                /* copy user provided data in the RAM-Mirror */
				/* TODO: darf doch nur im case EEP_CRC_START_COPY kopiert werden ??? */
                for (i=0;i<numBytes_u16;i++)
				{
                    ptrRam_pu8[i+xOfs_u16] = ptrSrc_pu8[i];
                }

       	        /* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
				if (*((uint32*)adCS_u32) != EEP_CRC_INVALID)
				{
					/* copying finished and checksum was not invalid before --> mark block as valid */
       	            /* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
					*((uint32*)adCS_u32) = EEP_CRC_COPY_FINISHED;
				}

                /* Usage of locks of Fee, makes integration easier */
                SchM_Exit_Fee();
            }
			else
			{
                /* block has no checksum in RAM -> copy values directly in the RAM */
                for (i=0;i<numBytes_u16;i++)
				{
                    ptrRam_pu8[i+xOfs_u16] = ptrSrc_pu8[i];
                }
            }
        }
		else
		{
            xRetVal_u8 = EEP_WRITERAM_E_BLK_NOT_IN_RAM;
        }
    }
	else
	{
        xRetVal_u8 = EEP_WRITERAM_E_SWOFF_ACTIVE;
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
