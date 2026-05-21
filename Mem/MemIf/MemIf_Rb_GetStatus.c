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
 * $Namespace_:\Comp\Memlf$
 * $Class_____:C$
 * $Name______:MemIf_Rb_GetStatus$
 * $Variant___:AR40.4.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#include "MemIf.h"

#if (MEMIF_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != MEMIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != MEMIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

/**
 *********************************************************************
 * MemIf_Rb_GetStatus(): Return module status of MemIf
 *
 * The function returns the status of underlaying
 * FEE and of EA module, depending if Fee and EA are
 * configured.
 *
 * \param
 * MEMIF_UNINIT        :  MemIf (Fee/EA) is uninitialized
 * MEMIF_IDLE          :  MemIf (Fee/EA) is currently idle
 * MEMIF_BUSY          :  Memif (Fee/EA) is currently busy in executing order
 * MEMIF_BUSY_INTERNAL :  Memif (Fee/EA) is currently busy with an internal
 *                        management operation.
 * \retval
 * Status of MemIf and underlaying main functions.
 * \seealso
 * \usedresources
 *********************************************************************
 */
FUNC(MemIf_StatusType, MEMIF_CODE) MemIf_Rb_GetStatus(void)
{
    MemIf_StatusType status;
    MemIf_StatusType xRetVal = MEMIF_IDLE;

    #if (MEMIF_FEE_USED == STD_ON)
    status = Fee_GetStatus();
    if ((status == MEMIF_BUSY) || (status == MEMIF_BUSY_INTERNAL))
    {
        xRetVal = MEMIF_BUSY;
    }
    #endif
    #if (MEMIF_NUM_OF_EA_DEVICES > 0)
    status = Ea_GetStatus();
    if ((status == MEMIF_BUSY) || (status == MEMIF_BUSY_INTERNAL))
    {
        xRetVal = MEMIF_BUSY;
    }
    #endif
    return (xRetVal);
}


/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
