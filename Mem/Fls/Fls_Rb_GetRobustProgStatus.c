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
 * $Namespace_:\Comp\Fls$
 * $Class_____:C$
 * $Name______:Fls_Rb_GetRobustProgStatus$
 * $Variant___:AR40.4.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FLS
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fls.h"
#include "Fls_Prv.h"


#if (FLS_RB_ROBUST_PROG_STATUS_API != FALSE)
/**
 *********************************************************************
 * Fls_Rb_GetRobustProgStatus(): Returns the status according to the
 *                               robust programming algorithm
 *
 * \param    xStartAddress: User pointer for the word-line
 *                          start address
 * \param    DataBuffer:    User pointer for the word-line content
 *                          buffer
 * \param    numBytes:      User pointer for the number of bytes
 *                          within the word-line content buffer
 * \return   Error status
 * \retval   E_OK:          Word-line buffer is equal to the
 *                          flash content
 * \retval   E_NOT_OK:      Word-line buffer is not equal to the
 *                          flash content
 * \seealso
 * \usedresources
 *********************************************************************
 */
Std_ReturnType Fls_Rb_GetRobustProgStatus(Fls_AddressType* xStartAddress,
                                          uint8** DataBuffer,
                                          Fls_LengthType* numBytes)
{
    if (Fls_Rb_WordLineError_b != FALSE)
    {
        /* Set the user variable */
        if (xStartAddress != NULL_PTR)
        {
            *xStartAddress = Fls_Rb_WordLineAddress_u32;
        }

        /* Set the user pointer to the internal buffer */
        if (DataBuffer != NULL_PTR)
        {
            /* MISRA RULE 11.4 VIOLATION: Cast necessary to set the byte pointer from the user */
            *DataBuffer = (uint8*)Fls_Rb_RobustProgBuffer_u32;
        }

        /* Set the user variable */
        if (numBytes != NULL_PTR)
        {
            *numBytes = Fls_Rb_ValidBytes_u32;
        }

        return E_NOT_OK;
    }

    return E_OK;
}
/* FLS_RB_ROBUST_PROG_STATUS_API */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
