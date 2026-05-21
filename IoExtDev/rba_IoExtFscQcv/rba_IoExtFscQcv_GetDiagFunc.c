/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
</RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_IoExtFscQcv.h"
#if((defined RBA_IOEXTFSCQCV_DEF_MAXNOFSIG) && (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 0))

#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
/*
 ***************************************************************************************************
 *
 * rba_IoExtFscQcv_GetDiagFunc
 *
 * Read and clear the diagnosis word for a specific signal
 *
 * \param   sigIdx_u16 signal index
 * \param   dest_pu32 pointer to destination for tested- and fault-flags for the given signal
 *
 * \return  Std_ReturnType
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscQcv_GetDiagFunc (uint16 sigIdx_u16, uint32 * dest_pu32)
{
    uint32 stDiagTst_u32 = 0;

    /* Use pointers to minimize interrupt lock */
    boolean *stClrFlags_pb  = &(rba_IoExtFscQcv_stQcvClrFlags_ab[sigIdx_u16]);
    uint32 *stDiagTst_pu32  = &(rba_IoExtFscQcv_stQcvDiagTst_au32[sigIdx_u16]);

    if (!*stClrFlags_pb)
    {
        SchM_Enter_rba_IoExtFscQcv_GetDiagFunc();

        /* Read the diagnosis flags of the signal */
        stDiagTst_u32 = *stDiagTst_pu32;

        /* Remember that the flags of this signal shall be cleared */
        *stClrFlags_pb = TRUE;

        SchM_Exit_rba_IoExtFscQcv_GetDiagFunc();
    }
    * dest_pu32 = stDiagTst_u32;

    return (E_OK);
}

/*
 ***************************************************************************************************
 * rba_IoExtFscQcv_GetCErrFunc
 *
 * This function is returning the collected error information and deletes the errors arfter reading.
 *
 * \param           uint16      sigIdx_u16 qcv number
 * \param           uint16      dest_pu32 pointer to destination for error flags
 * \return          Std_ReturnType
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscQcv_GetCErrFunc (uint16 sigIdx_u16, uint32 * dest_pu32)
{
    uint32 temp_u32;
    Std_ReturnType return_en;

    #if (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 1)
    if (sigIdx_u16 == 0)
    {
    #endif
        /* get the diag information for SRV */
        return_en = rba_IoExtFscSrv_GetDiag(QCV0_DIAG, &temp_u32);
    #if (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 1)
    }
    else
    {
        /* get the diag information for SRV */
        return_en = rba_IoExtFscSrv_GetDiag(QCV1_DIAG, &temp_u32);
    }
    #endif

    /* suspend interrupt so that reading and clearing are uninterruptable */

    /* copy the errors and clear */
    if (return_en == E_OK)
    {
        SchM_Enter_rba_IoExtFscQcv_GetCErrFunc();
        temp_u32 |= (uint32)rba_IoExtFscQcv_status_ast[sigIdx_u16].commonErrors_u32;
        rba_IoExtFscQcv_status_ast[sigIdx_u16].commonErrors_u32 = 0;
        SchM_Exit_rba_IoExtFscQcv_GetCErrFunc();

        * dest_pu32 = temp_u32;
    }

    return (E_OK);
}

#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"

#endif
