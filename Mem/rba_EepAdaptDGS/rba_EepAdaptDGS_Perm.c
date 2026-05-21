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
 * Function to get information about read permission
 *
 * \param   xBlkIdx_u16     Index of the block
 * \param   xNotUsed1_u16   not used
 * \param   xNotUsed2_u16   not used
 *
 * \return  Possible return values from Eep_GetRdPerm
 * \retval  TRUE   Data can be read
 * \retval  FALSE  Data can't be read
 ***************************************************************************************************
 */
boolean Eep_GetRdPerm(uint16 xBlkIdx_u16, uint16 xNotUsed1_u16, uint16 xNotUsed2_u16)
{
    (void)xNotUsed1_u16;
    (void)xNotUsed2_u16;
    return (boolean)EEP_GET_EXT_READ_PERM(xBlkIdx_u16);
}


/**
 ***************************************************************************************************
 * Function to get information about write permission
 *
 * \param   xBlkIdx_u16     Index of the block
 * \param   xNotUsed1_u16   not used
 * \param   xNotUsed2_u16   not used
 *
 * \return  Possible return values from Eep_GetWrPerm
 * \retval  TRUE   Data can be written
 * \retval  FALSE  Data can't be written
 ***************************************************************************************************
 */
boolean Eep_GetWrPerm(uint16 xBlkIdx_u16, uint16 xNotUsed1_u16, uint16 xNotUsed2_u16)
{
    (void)xNotUsed1_u16;
    (void)xNotUsed2_u16;
    return (boolean)EEP_GET_EXT_WRITE_PERM(xBlkIdx_u16);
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
