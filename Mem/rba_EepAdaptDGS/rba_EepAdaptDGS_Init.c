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


#if (EEP_ADAPTER_USED == 1)
#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
/**
 ***************************************************************************************************
 * Places an order to initialize a block or an element of a block in memory media.
 *
 * This function initialized a block or an element of al block with initialization values.
 * Initialization values can be first-initialization values, replace values or default values.
 * Which values should be used, can be given by the interface.
 * EEP provides an order queue (FIFO) for read, write and initialization accesses to a memory media.
 * The order queue is necessary, because such orders need time for their processing. An
 * initialization order must be placed by calling the function Eep_Init only one time. The return
 * value of Eep_Init gives infor-mation about success or failure of placing this order. To check
 * order processing state the order status information must be interpreted. The user must wait until
 * the processing of the writing order is finished.
 * Data in EEPRAM will be updated too. (But only if the considered block is mirrored in EEPRAM.)
 * This function distinguishes two mistake cases. On the one hand a mistake can appear with the
 * acceptance of an order, on the other hand the execution of the order can fail. Mistakes by the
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
 * \param   xType_e         With which values the block should be initialized.
 *                          For this the following defines are provided:
 *                          EEP_INIT_FIRSTINIT_VALUES
 *                          EEP_INIT_REPLACE_VALUES
 *                          EEP_INIT_DEFAULT_VALUES
 * \param   stOrder_pu8     Pointer to order status information.
 *                          This parameter is used to get status feedback from the order queue. Do
 *                          not use the same order status parameter several times, please wait until
 *                          an accepted order is processed successfully or aborted with a warning
 *                          or error.
 *
 * \return  Possible return values from the function Eep_Init
 * \retval  EEP_INIT_I_ACCEPTED         Order is accepted and will be processed.
 * \retval  EEP_INIT_W_FIFO_FULL        Order-FIFO is full, calling process has to wait until there
 *                                      is free capacity.
 * \retval  EEP_INIT_E_WRG_PARAM        The given parameter list of Eep_Init is wrong.
 *                                      The following cases produce this return value:
 *                                      - A block index (xBlkIdx_u16) is given which does not exist
 *                                      - The block offset (xOfs_u16) is bigger than the length of
 *                                        the block
 *                                      - The number of data bytes of the block (numBytes_u16) is
 *                                        bigger than the length of the block or it is 0
 *                                      - No valid define is applied in parameter xType_u8
 *                                      - The initialization should be made with first init values,
 *                                        but no first init values are available for this block.
 *                                      - The initialization should be made with replace values,
 *                                        but no replace values are available for this block.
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
 * \seealso         Eep_Write
 ***************************************************************************************************
 */
uint8 Eep_Init(uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16, Eep_InitValues_t xType_e, uint8* stOrder_pu8)
{
    uint8* xInitVal_pu8 = NULL_PTR; /* Pointer to init values */
    uint8 stRetVal_e = EEP_INIT_E_WRG_PARAM;   /* Return value of the function */
    uint32 addrInitVal_u32;
    /* Convert the type of initialization into a pointer to the init values */
    switch(xType_e)
    {
        case EEP_INIT_FIRSTINIT_VALUES:
        {
            /* check if Firstinitvalues are available for this block */
            if (EEP_GET_FIRSTINITVALUES_ADDR(xBlkIdx_u16) != NULL_PTR)
			{
                /* set pointer to initialization data to the firstinitlist. */
               	/* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
                addrInitVal_u32 = (uint32)EEP_GET_FIRSTINITVALUES_ADDR(xBlkIdx_u16);
               	/* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
                xInitVal_pu8 = (uint8*)(addrInitVal_u32 + xOfs_u16);
            }
			break;
        }
        case EEP_INIT_REPLACE_VALUES:
        {
            if (EEP_GET_REPLACEMENTVALUES_ADDR(xBlkIdx_u16) != NULL_PTR)
			{
               	/* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
                addrInitVal_u32 = (uint32)EEP_GET_REPLACEMENTVALUES_ADDR(xBlkIdx_u16);
               	/* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
                xInitVal_pu8 = (uint8*)(addrInitVal_u32 + xOfs_u16);
            }
			break;
        }
        case EEP_INIT_DEFAULT_VALUES:
        {
           	/* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
            addrInitVal_u32 = (uint32)Eep_DefaultValues_cau8;
           	/* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
            xInitVal_pu8 = (uint8*)(addrInitVal_u32 + xOfs_u16);
			break;
        }
        default:
        {
            break;
        }
    }

    if (xInitVal_pu8 != NULL_PTR)
	{
        stRetVal_e = Eep_Write(xBlkIdx_u16, xOfs_u16, numBytes_u16, (void*)xInitVal_pu8, stOrder_pu8);
    }

    return (uint8)stRetVal_e;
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
