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
 *************************************************************************************************
 * Includes
 *************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "diumpr_inf.h"



/**
 ***************************************************************************************************
 *
 * uint DIUMPR_IdxCfg2CmnRatioIdx(uint idxCfg)
 *
 * Computes internal DIUMPR record index of a configured ratio.
 *
 * \param           index of configured ratio
 * \return          internal DIUMPR index of the configured ratio
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DIUMPR_IdxCfg2CmnRatioIdx(uint idxCfg)
{
    return((uint)(idxCfg + DIUMPR_NUMRATCLB));
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 *
 * uint DIUMPR_IdxClb2CmnRatioIdx(uint idxClb)
 *
 * Computes internal DIUMPR record index of a calibrated ratio.
 *
 * \param           index of the calibrated ratio
 * \return          internal DIUMPR index of the calibrated ratio
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DIUMPR_IdxClb2CmnRatioIdx(uint idxClb)
{
    return(idxClb);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 *
 * uint DIUMPR_GetRatioRecord(uint idxCmn, uint *num, uint *denom)
 *
 * Function returns the DIUMPR record addressed by the idxCmn.
 * idxCmn means common index which covers both configurated-cfg
 * and calibrated-clb ratio records.
 * Function does an intermitting read to DIUMPR ratios.
 *
 * \param           idxCmn index of the ratio
 * \param           num pointer to numerator buffer
 * \param           denom pointer to denominator buffer
 * \return          TRUE if record was successfully fetched
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
/* MISRA RULE 16.7 VIOLATION: Pointer num and denom are not of type constant */
uint DIUMPR_GetRatioRecord(uint idxCmn, uint *num, uint *denom)
{
    uint retVal;

    retVal = 0u;

    /* all cases treated in separately #if clauses to minimize code */
#if ((IUMPR_SY > 0) && ((DIUMPR_NUMRATCLB > 0) || (DIUMPR_NUMRATCFG > 0)))

#if (DIUMPR_NUMRATCLB > 0)
    if (idxCmn < (uint)DIUMPR_NUMRATCLB)
    {
        DSM_LCK_START();
        /* IUMPR ratio is one logical unit */
        *num    = (uint)DIUMPR_ctNum[idxCmn];
        *denom  = (uint)DIUMPR_ctDenom[idxCmn];
        DSM_LCK_END();

        retVal = 1u;
    }
#if (DIUMPR_NUMRATCFG > 0)
    else if (idxCmn < (uint)((uint)DIUMPR_NUMRATCLB + (uint)DIUMPR_NUMRATCFG))
    {
        idxCmn -= (uint)DIUMPR_NUMRATCLB;

        DSM_LCK_START();
        /* IUMPR ratio is one logical unit */
        *num    = (uint)DIUMPR_Num[idxCmn];
        *denom  = (uint)DIUMPR_Den[idxCmn];
        DSM_LCK_END();

        retVal = 1u;
    }
    else
    {
        /* satisfy MISRA */
        ;
    }
#endif
#endif

#if ((DIUMPR_NUMRATCLB == 0) && (DIUMPR_NUMRATCFG > 0))
    if (idxCmn < (uint)DIUMPR_NUMRATCFG)
    {
        DSM_LCK_START();
        /* IUMPR ratio is one logical unit */
        *num    = (uint)DIUMPR_Num[idxCmn];
        *denom  = (uint)DIUMPR_Den[idxCmn];
        DSM_LCK_END();

        retVal = 1u;
    }
#endif

#else    /* without functional IUMPR IUMPR_SY==0 and existing records - only empty call supported */
    PARAM_UNUSED(idxCmn);
    PARAM_UNUSED(num);
    PARAM_UNUSED(denom);
#endif

    return retVal;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 *
 * uint DIUMPR_GetRatioDfc(uint idxCmn)
 *
 * Function returns the DFC assigned to DIUMPR record addressed by the idxCmn.
 * idxCmn means common index which covers both configurated-cfg
 * and calibrated-clb ratio records.
 *
 * \param           idxCmn index of the ratio
 * \return          DFC reference number which is not DSM_DFCType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DIUMPR_GetRatioDfc(uint idxCmn)
{
    uint returnDfc;

    returnDfc = DIUMPR_DFC_UNUSED; /* default return */

    /* all cases treated in separately #if clauses to minimize code */
#if ((IUMPR_SY > 0) && ((DIUMPR_NUMRATCLB > 0) || (DIUMPR_NUMRATCFG > 0)))

#if (DIUMPR_NUMRATCLB > 0)
    if (idxCmn < (uint)DIUMPR_NUMRATCLB)
    {
        returnDfc = DIUMPR_Check_CA[idxCmn];
    }
#if (DIUMPR_NUMRATCFG > 0)
    else  if (idxCmn < (uint)((uint)DIUMPR_NUMRATCLB + (uint)DIUMPR_NUMRATCFG))
    {
        idxCmn -= (uint)DIUMPR_NUMRATCLB;
        returnDfc = DIUMPR_GetDIUMPR_DFC(idxCmn);
    }
    else
    {
        /* satisfy MISRA */
        ;
    }
#endif
#endif

#if ((DIUMPR_NUMRATCLB == 0) && (DIUMPR_NUMRATCFG > 0))
    /* configured IUMPR records only */
    if (idxCmn < (uint)DIUMPR_NUMRATCFG)
    {
        returnDfc = DIUMPR_GetDIUMPR_DFC(idxCmn);
    }
#endif

#else    /* without functional IUMPR IUMPR_SY==0 and existing records - only empty call supported */
    PARAM_UNUSED(idxCmn);
#endif

    return (returnDfc);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 *
 * uint DIUMPR_GetMinRatiosCmnIdx(uint8* adTmpBuf_u8, uint8 numBufSize_u8)
 *
 * Function returns the indexes of the ratios, being the worst ratios in each group.
 * The indexes are given in common format = idxCmn because the worst ratios can
 * be calibrated or configurated.
 * Order of component groups in returned buffer see DIUMPR_numIndGrp[]
 *
 * \param           adTmpBuf_u8 pointer to target buffer
 * \param           numBufSize_u8 size of target buffer
 * \return          DIUMPR_OK = all ok
 *                  DIUMPR_BUFFER_SIZE_EXCEEDED = buffer too small
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
/* MISRA RULE 16.7 VIOLATION: Pointer adTmpBuf_u8 is not of type constant */
uint DIUMPR_GetMinRatiosCmnIdx(uint8* adTmpBuf_u8, uint8 numBufSize_u8)
{
#if (IUMPR_SY > 0)
    uint stReturn;  /* temporary value for the return state of the function  */
    uint i;

    /* result is available after first call of DIUMPR_Proc, especially DIUMPR_numIndGrp */
    stReturn = DIUMPR_OK;

    /* check size of response buffer */
    if (DIUMPR_NUM_GROUPS_SY > (uint)numBufSize_u8)
    {
        /* Data exceeds the Buffer size of the given buffer */
        stReturn = DIUMPR_BUFFER_SIZE_EXCEEDED;
    }

    if (stReturn == DIUMPR_OK)
    {
        for (i=0; i<DIUMPR_NUM_GROUPS_SY; i++)
        {
            adTmpBuf_u8[i] = DIUMPR_numIndGrp[i];
        }
    }
    return(stReturn);
#else                         /* without functional IUMPR IUMPR_SY==0 - only empty call supported */
    PARAM_UNUSED(adTmpBuf_u8);
    PARAM_UNUSED(numBufSize_u8);
    return(DIUMPR_OK);
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
