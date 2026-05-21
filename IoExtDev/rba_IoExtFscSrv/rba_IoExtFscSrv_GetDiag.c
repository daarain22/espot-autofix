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
 ***************************************************************************************************
</RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscSrv.h"
#ifdef RBA_IOEXTFSCSRV_ACTIVE
#include "rba_IoExtFscSrv_Prv.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

/**
 *********************************************************************************************************************
 * \brief     rba_IoExtFscSrv_GetDiagInfo - get general error
 *                                          The Errors are updated each 10ms in background.
 *
 *            +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *            | 15  | 14  | 13  | 12  | 11  | 10  |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  |
 *            +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *            |                                                     |loss |DrvEn|DrvEn|Over |Uv   |Uv   |Uv   |
 *            |<-------------------- 00000000 --------------------->|of   |latch|value|temp |boost|ucc5 |vccp |
 *            |                                                     |clock|     |     |     |     |     |     |
 *            +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *                                                                                       |     |     |     +-+
 *                                                                                       |     |     +----+  |
 *                                                                                       |     |          |  |
 *                                                                                       |     +-------+  |  |
 *                                                                                       +----------+  |  |  |
 *                                            Missing Clock (running on internal clock)----------+  |  |  |  |
 *                                            SPI error---------------------------------------+  |  |  |  |  |
 *                                                                                            |  |  |  |  |  |
 *                                            diag10 error    -----------------------------+  |  |  |  |  |  |
 *                                            diag11 error    --------------------------+  |  |  |  |  |  |  |
 *                                            diag20 error    -----------------------+  |  |  |  |  |  |  |  |
 *                                            diag21 error    --------------------+  |  |  |  |  |  |  |  |  |
 *                                            diag30 error    -----------------+  |  |  |  |  |  |  |  |  |  |
 *                                            diag31 error    --------------+  |  |  |  |  |  |  |  |  |  |  |
 *                                                                          |  |  |  |  |  |  |  |  |  |  |  |
 *                                       ISR  drive enable    -----------+  |  |  |  |  |  |  |  |  |  |  |  |
 *                                       ISR  Checksum error  --------+  |  |  |  |  |  |  |  |  |  |  |  |  |
 *                                       ISR  code            -----+  |  |  |  |  |  |  |  |  |  |  |  |  |  |
 *                                            RegMon          --+  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
 *                                                              |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
 *            |<---------higher bits must not be used---------| V  V  V  V  V  V  V  V  V  V  V  V  V  V  V  V
 *            +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *            | 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0|  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
 *            +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *             31                   24 23                   16|15         |          8| 7         |          0|
 *
 * \param [in]   uint32  xDiagInstance_u32   - id of the diagnosis instance
 * \param [out]  uint32 *xDiagInfo_pu32      - pointer to result buffer
 *
 * \return       Std_ReturnType
 * \retval       E_OK     = no error
 * \retval       E_NOT_OK = error during execution
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
Std_ReturnType rba_IoExtFscSrv_GetDiagInfo( rba_IoExtFscSrv_DiagId_ten   xDiagId_en,
                                            uint32                     * xDiagInfo_pu32
                                          )
{
    Std_ReturnType                    staExec_en = E_NOT_OK;

    /* -------------------------------------------------------------------------------------------------- */

    /* Make sure we are initialized  */
    if ( RBA_IOEXTFSCSRV_STATE_INI2_DONE <= rba_IoExtFscSrv_stDriver_en )
    {
        /* Make sure we get valid input parameter and the netry is used for this config set */
        if (   ( (rba_IoExtFscSrv_Pb_pcst->nrDiag_u16 > (uint16)xDiagId_en) )
            && ( NULL_PTR != xDiagInfo_pu32 )
           )
        {
            SchM_Enter_rba_IoExtFscSrv_DiagInfo();

            /* copy error result to user buffer */
            *xDiagInfo_pu32 = (uint32)rba_IoExtFscSrv_Diag_ast[xDiagId_en].stCerr_u16;

            /* clear error after read */
            rba_IoExtFscSrv_Diag_ast[xDiagId_en].stCerr_u16 = 0u;

            SchM_Exit_rba_IoExtFscSrv_DiagInfo();

            staExec_en = E_OK;
        }

        if ( E_OK != staExec_en )
        {
            /* -------------------------------------------------------------------------------------------------- */
            /* error during interface execution - set internal error bit                                          */
            /* - input parameter bufferpointer is null pointer                                                    */
            /* - interface called befor driver is ready                                                           */
            /* -------------------------------------------------------------------------------------------------- */
            rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_GETDIAGINFO,
                                            RBA_IOEXTFSCSRV_ERROR_GETDIAG_POS);
        }
    } /* if ( RBA_IOEXTFSCSRV_STATE_INI2_DONE <= rba_IoExtFscSrv_stDriver_en ) */

    return(staExec_en);
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* RBA_IOEXTFSCSRV_ACTIVE */
#endif
