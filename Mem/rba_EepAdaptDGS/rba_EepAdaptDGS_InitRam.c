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
 * Initializes a block or an element of a block in EEPRAM.
 *
 * This function initializes a block or an element of al block with initialization values in EEPRAM.
 * Initialization values can be first-initialization values, replace values or default values.
 * Which values should be used, can be given by the interface.
 * There is no order queue provided. Eep_InitRam updates the block checksum (if the block is
 * configured to have a checksum in EEPRAM).
 * The configuration tool generates defines with logical names for following parameters:
 * blkIdx_u16, offset_u16 and numBytes_u16.
 * The defines exists for all blocks and all elements inside the blocks.
 * Call this function only by using a generated define.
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
 *
 * \return  Eep_InitRam returns an enumerator with following possible values:
 * \retval  EEP_INITRAM_I_SUCCEEDED       Initialization of data finishes without errors
 * \retval  EEP_INITRAM_E_WRG_PARAM       The given parameter list of Eep_InitRam is wrong
 *                                        The following cases produce this return value:
 *                                        - A block index (xBlkIdx_u16) is given which does not
 *                                          exist
 *                                        - The block offset (xOfs_u16) is bigger than the length
 *                                          of the block
 *                                        - The number of data bytes of the block (numBytes_u16)
 *                                          is bigger than the length of the block or it is 0
 *                                        - No valid enumerator is applied in parameter xType_e
 *                                        - The initialization should be made with first init
 *                                          values, but no first init values are available for
 *                                          this block
 *                                        - The initialization should be made with replace values,
 *                                          but no replace values are available for this block
 * \retval  EEP_INITRAM_E_BLK_NOT_IN_RAM  Block is not mirrored in EEPRAM
 * \retval  EEP_INITRAM_E_SWOFF_ACTIVE    The PostDrive or PreDrive state is active and EEPRAM will
 *                                        be saved automatically to a memory media. While this is
 *                                        carried out no writing operation is allowed to EEPRAM.
 *                                        Data can only be read from EEPRAM.
 *
 * \seealso Eep_ReadRam
 * \seealso Eep_WriteRam
 * \usedresources SrvB_MemCopy
 * \usedresources Cpu_CalcCRC
 ***************************************************************************************************
 */
uint8 Eep_InitRam(uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16, Eep_InitValues_t xType_e)
{
    uint8* xInitVal_pu8 = NULL_PTR; /* Pointer to init values */
    uint8 stRetVal_e = EEP_INITRAM_E_WRG_PARAM;   /* Return value of the function */
    uint32 addrInitVal_u32;
    /* Check parameters */
    /* Convert the type of initialization into a pointer to the init values */
    if(EEP_GET_EEPRAM_ADDR(xBlkIdx_u16) != NULL_PTR)
	{
        switch(xType_e)
        {
            case EEP_INIT_FIRSTINIT_VALUES:
            {
                if (EEP_GET_FIRSTINITVALUES_ADDR(xBlkIdx_u16) != NULL_PTR)
				{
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

            stRetVal_e = Eep_WriteRam(xBlkIdx_u16, xOfs_u16, numBytes_u16, (void*)xInitVal_pu8);
        }
    }
	else
	{
        stRetVal_e = EEP_INITRAM_E_BLK_NOT_IN_RAM;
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
