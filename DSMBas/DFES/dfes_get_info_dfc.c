/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Get information about a DFC entry in DFES
 *
 * \param           dfc: name of fault check (ID of DFC)
 * \param           info: pointer to result buffer
 * \return          exists entry in DFES? (boolean)
 * \retval          result written in passed buffer *info
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_GetInfoDFC(DSM_DFCType dfc, DSM_InfoDFCType * info)
{
    uint            line;       /* line of DFES entry                */
    uint            ret;        /* return value                      */
    DSM_InfoDFCType locInfo;    /* temporary result buffer           */
    uint8           stEntry;    /* state of fault entry (line state) */
    uint8           locStEntry; /* Buffer for DFES_stEntry           */

    ret = FALSE;

    /* check if an entry for the DFC exists */
    line = DFES_ConvChkNum2Idx(dfc.id);
    if (line != IDX_NOT_VALID)
    {
        ret = TRUE;
        locInfo = 0u;
        locStEntry = DFES_stEntry[line];

        stEntry = SrvB_GetBitFieldU8(locStEntry
                                  ,DFES_ST_ENTRY_POS
                                  ,DFES_ST_ENTRY_LEN);

        /* calculate pending state */
        if (DSM_StateToDiaOut[stEntry] & DFES_ST_DIA_OUT_OBDPENDING)
        {
            locInfo |= DSM_IT_PEND_MSK;
        }

        /* calculate confirmed state */
        if (DSM_StateToDiaOut[stEntry] & ( DFES_ST_DIA_OUT_OBD_LOW
                                          |DFES_ST_DIA_OUT_OBD_HIGH
                                          |DFES_ST_DIA_OUT_OBD_HIGHPLUS)
        )
        {
            locInfo |= DSM_IT_CONF_MSK;
        }

        /* calculate MIL_ON status */
        if (   ((stEntry == DFES_ST_ENTRY_LEG_CONF) || (stEntry == DFES_ST_ENTRY_LEG_CONF_HEAL))
            && ((DFES_GetMILRelevance(dfc.id) & DFES_LAMP_MODE_ON)>0))
        {
            locInfo |= DSM_IT_MIL_MSK;
        }

        /* DFC visibility on GSST */
        if (Get_TesterOutState(DFES_GetFltCls(dfc.id),stEntry)
            & (  DFES_ST_DIA_OUT_OBDPENDING
               | DFES_ST_DIA_OUT_OBD_LOW
               | DFES_ST_DIA_OUT_OBD_HIGH
               | DFES_ST_DIA_OUT_OBD_HIGHPLUS))
        {
            locInfo |= DSM_IT_OBD_MSK;
        }

        #if (DFES_PDTC_SY > 0)
        /* PDTC status without regard to the extended filtering */
        #if (DSM_PDTCTSTRA_SY == 0)
        /* first check if PDTC status for this DFES entry is set (Mil On and Stored in ENVRAM)    */
        if((locStEntry & DFES_ST_ENTRY_PDTC_STRD) != 0u)
        #else
        /* first check if PDTC status for this DFES entry switch only MIL On                      */
        if((locStEntry & DFES_ST_ENTRY_PDTC) != 0u)
        #endif
        {
            locInfo |= DSM_IT_PDTC_MSK;
        }
        #endif  /* DFES_PDTC_SY */

        /* copy result */
        *info = locInfo;
    }

    return ret;

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
