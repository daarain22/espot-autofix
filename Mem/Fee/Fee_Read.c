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
* $Namespace_:\Comp\Fee$
* $Class_____:C$
* $Name______:Fee_Read$
* $Variant___:AR40.2.1.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FEE
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fee.h"
#include "Fee_Prv.h"

#if (FEE_DEV_ERROR_DETECT == TRUE)
#include "Det.h"
/* Version check deactivated due to incompatabality with CC-AS (AR3.1)
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != FEE_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != FEE_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
*/
#endif


#if (FEE_PRESENT == 1)
/**
 *********************************************************************
 * Fee_Read(): Service to initiate a read job
 *
 * This function places a read job to the FEE order queue.
 * If Development Error Detection is enabled, the function checks
 * the FEE module status, the user's block number and the data
 * buffer pointer additionaly.
 *
 * \param    Blocknumber:   Auto generated Fee block number which
 *                          corresponds to the respective persistent ID
 * \param    BlockOffset:   Offset within the data block
 * \param    DataBufferPtr: Pointer to data buffer
 * \param    Length:        Data length
 * \return   Function success
 * \retval   E_OK:              Order was successfully placed
 * \retval   E_NOT_OK:          Order was not placed because the
 *                              respective order queue entry is
 *                              not empty or the module has not been
 *                              initialized yet
 * \seealso
 * \usedresources
 *********************************************************************
 */
FUNC(Std_ReturnType, FEE_CODE) Fee_Read(VAR(uint16, AUTOMATIC) Blocknumber,
                                        VAR(uint16, AUTOMATIC) BlockOffset,
                                        P2VAR(uint8, AUTOMATIC, FEE_APPL_DATA) DataBufferPtr,
                                        VAR(uint16, AUTOMATIC) Length)
{
    VAR(Std_ReturnType,AUTOMATIC) xRetVal = E_NOT_OK;       /* Default return value */

    #if (FEE_DEV_ERROR_DETECT == TRUE)
    /* Check the FEE module status, the user's block number/offset/length and the data buffer pointer */
    if((Fee_DetCheckModuleSt(FEE_SID_READ) != E_OK) ||
       (Fee_DetCheckAdrPtr(FEE_SID_READ, (const uint8*)DataBufferPtr) != E_OK) ||
       (Fee_DetCheckBlkOfs(FEE_SID_READ, Blocknumber, BlockOffset) != E_OK) ||
       (Fee_DetCheckBlkLen(FEE_SID_READ, Blocknumber, BlockOffset, Length) != E_OK))
    {
        /* Return with an error */
        return (E_NOT_OK);
    }
    #else
    /* Check for dangerous user parameter values independent from the DET settings */
    if(Fee_CheckBlkLen(Blocknumber, BlockOffset, Length) != E_OK)
    {
        /* Return with an error */
        return (E_NOT_OK);
    }
    #endif

    /* Hint: The FEE module status will be set to MEMIF_BUSY / _INTERNAL inside the function Fee_HLPlaceOrder.
     *       The FEE job result will be set to MEMIF_JOB_PENDING inside the Fee_MainFunction.
     *       Contraray to the AR specification Eep - Orders can be added if NvM or internal orders are
     *       currently being processed or vice versa. Only if an order of the same user is already in the
     *       queue the function Fee_HLPlaceOrder will return with E_NOT_OK.
     *       --> No check of the FEE module status (MEMIF_IDLE || MEMIF_BUSY_INTERNAL) before placing
     *           the order */

    /* Place the order only if the module has been intialized (independent from the DET setting) */
    if(Fee_GlobModuleState_st != MEMIF_UNINIT)
    {
        xRetVal = Fee_HLPlaceOrder(Blocknumber, BlockOffset, DataBufferPtr, Length, FEE_READ_ORDER);
    }

    return (xRetVal);
}

/* FEE_PRESENT == 1 */
#endif


/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
