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
 * $Name______:Fls_GetJobResult$
 * $Variant___:AR40.2.1.0$
 * $Revision__:0$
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
#if (FLS_DEV_ERROR_DETECT != FALSE)
    #include "Det.h"
#endif
#include "Fls_Prv.h"


#if (FLS_GET_JOB_RESULT_API != FALSE)
/**
 *********************************************************************
 * Fls_GetJobResult(): Return the latest job result
 *
 * The function returns the result of the last job synchronously.
 *
 * \param   None
 * \return  Current job result
 * \retval  MEMIF_JOB_FAILED    : Current order failed
 * \retval  MEMIF_JOB_OK        : Current order was finished successfully
 * \seealso
 * \usedresources
 *********************************************************************
 */
MemIf_JobResultType Fls_GetJobResult(void)
{
    #if(FLS_DEV_ERROR_DETECT != FALSE)
    if(Fls_Rb_DetCheckInit(FLS_SID_GETJOBRESULT) != E_OK)
    {
        return (MEMIF_JOB_FAILED);
    }
    /* FLS_DEV_ERROR_DETECT == STD_ON */
    #endif

    return (Fls_JobResult);
}

/* FLS_GET_JOB_RESULT_API */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
