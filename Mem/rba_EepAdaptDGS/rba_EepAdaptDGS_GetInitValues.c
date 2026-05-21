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
/** ********************************************************************************************************************
 * Function to get initialization values (first initialization or replacement values).
 *
 * With this function user can get initialization values (first initialization or replacement
 * values) which are defined in configuration process.
 * There is no queue provided. If initialization values are available they will be supplied
 * immediately. This function can deliver values from a complete block or an element of a block.
 * This function has no effect to data in EEPRAM or a memory media, only requested initialization
 * values are copied to given user buffer.
 *
 * \param   xBlkIdx_u16     Index of the block
 * \param   xOfs_u16        Offset between the first byte of the block and the first byte of the
 *                          data element
 * \param   numBytes_u16    Number of data bytes
 * \param   xType_e         Indicates which values should be read.
 *                          For this the following enumerator variables are provided:
 *                          EEP_GET_FIRSTINIT_VALUES
 *                          EEP_GET_REPLACE_VALUES
 * \param   xBuf_p          Pointer to buffer for read initialization data. Size of buffer must be
 *                          sufficient to hold all read data bytes.
 *
 * \return  Possible return values from the function Eep_Init
 * \retval  EEP_GETINIT_I_SUCCEEDED     Reading initialization data finishes without errors
 * \retval  EEP_GETINIT_E_WRG_PARAM     The given parameter list of Eep_GetInitValues is wrong.
 *                                      The following cases produce this return value:
 *                                      - A block index (xBlkIdx_u16) is given which does not exist
 *                                      - The block offset (xOfs_u16) is bigger than the length of
 *                                        the block
 *                                      - The number of data bytes of the block (numBytes_u16) is
 *                                        bigger than the length of the block or it is 0
 *                                      - No valid enumerator is applied in parameter xType_e.
 *                                      - The pointer to starting address of the buffer (xBuf_p) is
 *                                        a null-pointer.
 *                                      - First initialization values should be read but no first
 *                                        initialization values are defined.
 *                                      - Replace values should be read but no replace values are
 *                                        defined.
 ******************************************************************************************************************** */
uint8 Eep_GetInitValues(uint16 xBlkIdx_u16,  uint16 xOfs_u16, uint16 numBytes_u16, Eep_GetInitValues_t xType_e,
                        void* xBuf_p)
{
    uint8 stRetVal_e = EEP_GETINIT_E_WRG_PARAM;   /* Return value of the function */
    const uint8* InitVal_ptr = NULL_PTR;
    uint8* Destptr_pu8 = (uint8*)xBuf_p;
    uint16 i;
    /* Set pointer to initialization data */
    if (xType_e == EEP_GET_FIRSTINIT_VALUES)
	{
        if (EEP_GET_FIRSTINITVALUES_ADDR(xBlkIdx_u16) != NULL_PTR)
		{
            InitVal_ptr = EEP_GET_FIRSTINITVALUES_ADDR(xBlkIdx_u16);
            stRetVal_e  = EEP_GETINIT_I_SUCCEEDED;
        }
    }
	else
	{
        if (EEP_GET_REPLACEMENTVALUES_ADDR(xBlkIdx_u16) != NULL_PTR)
		{
            InitVal_ptr = EEP_GET_REPLACEMENTVALUES_ADDR(xBlkIdx_u16);
            stRetVal_e  = EEP_GETINIT_I_SUCCEEDED;
        }
    }

    if (stRetVal_e == EEP_GETINIT_I_SUCCEEDED)
	{
        /* Transfer initialization values to user buffer */
        for (i=0;i<numBytes_u16;i++)
		{
            Destptr_pu8[i] = InitVal_ptr[xOfs_u16+i];
        }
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
