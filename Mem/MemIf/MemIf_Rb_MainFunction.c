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
 * $Name______:MemIf_Rb_MainFunction$
 * $Variant___:AR40.5.0.0$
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
 * MemIf_Rb_MainFunction(): Calls requiered underlaying
 *                          Mainfunctions.
 *
 * The function calls the required underlaying main functions,
 * depending on which modules are configured.
 *
 * \param    none
 * \retval   none
 * \seealso
 * \usedresources
 *********************************************************************
 */
FUNC(void, MEMIF_CODE) MemIf_Rb_MainFunction(void)
{
    #if (MEMIF_FEE_USED == STD_ON)
    Fee_MainFunction();
    Fls_MainFunction();
    #endif
    #if (MEMIF_NUM_OF_EA_DEVICES > 0)
    Ea_MainFunction();
    Eep_MainFunction();
    Spi_MainFunction_Handling();
    #endif
}


#if (MEMIF_FEE_AND_EA_USED == STD_ON)
/**
 *********************************************************************
 * MemIf_Rb_BlockMaintenance(): Calls corresponding block maintenance functions.
 *
 * The function calls the required underlying block maintenance functions,
 * depending on which modules are configured.
 *
 * \param    Block number
 * \retval   E_OK:      Order was accepted
 * \retval   E_NOT_OK:  Order was not accepted.
 * \seealso
 * \usedresources
 *********************************************************************
 */ 
FUNC(Std_ReturnType, MEMIF_CODE) MemIf_Rb_BlockMaintenance(VAR(uint8, AUTOMATIC) DeviceIndex, VAR(uint16, AUTOMATIC) Blocknumber)
{
    VAR(Std_ReturnType,AUTOMATIC) xRetVal = E_NOT_OK;       /* Default return value */
    
    #if (MEMIF_DEV_ERROR_DETECT == STD_ON)
    MemIf_CheckDeviceIndex(DeviceIndex);
    #endif    
    
    if (DeviceIndex == 0)
    {
        xRetVal = Fee_Rb_BlockMaintenance(Blocknumber);
    }
    else
    {
        xRetVal = Ea_Rb_BlockMaintenance(Blocknumber);
    }
    return(xRetVal);
}
#endif
/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
