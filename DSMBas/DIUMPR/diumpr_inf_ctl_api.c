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
 * DIUMPR_BinSearch - binary search
 *
 *                  search for a value in a sorted array and return the matching index
 *
 * \param           const uint16 * adBuf    Pointer to sorted array
 * \param           uint sizeBuf            size of array
 * \param           uint numLookFor         value to look for
 * \param           uint * idx              return the index of the value which contains numLookFor
 * \return          uint: FALSE (value not found) TRUE (search successful, idx contains index)
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
/* MISRA RULE 16.7 VIOLATION: Pointer idx is not of type constant */
uint DIUMPR_BinSearch(const uint16 * adBuf, uint sizeBuf, uint numLookFor, uint * idx )
{
    uint stReturn;

    stReturn = 0u;
#if ((IUMPR_SY > 0) && (DIUMPR_NUMRATCFG > 0))
    if (sizeBuf > 0u)
    {
        sint left, right, middle;

        left = 0;
        right = (sint)sizeBuf - 1;

        while ((stReturn == 0u) && (left <= right))
        {
            middle = (left + right) / 2;
            if (numLookFor == (uint)adBuf[middle])
            {
                stReturn = 1u;
                *idx = (uint)middle;
            }
            else
            {
                if (numLookFor < (uint)adBuf[middle])
                {
                    right = middle - 1;
                }
                else
                {
                    left  = middle + 1;
                }
            }
        }
    }
#else
    PARAM_UNUSED(adBuf);
    PARAM_UNUSED(sizeBuf);
    PARAM_UNUSED(numLookFor);
    PARAM_UNUSED(idx);
    /* must not be called if no configured IUMPR records exists -> monitor entry */
#endif
    if (! (stReturn > 0u))
    {
        /* generate monitoring entry to indicate configuration problem (DIUMPR-part missing)     */
        DFES_MonitoringEntry ( DSM_MISSING_FID_DIUMPR, (uint16) numLookFor, 0);
    }
    return (stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 *
 * uint DIUMPR_RlsNum(DSM_FIdType FIDName)
 *
 * This function release the numerator for a (configured) IUMPR relevant diagnosis.
 *
 * \param           FID name of IUMPR record
 * \return          void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DIUMPR_RlsNum(DSM_FIdType FIDName)
{
#if ((IUMPR_SY > 0) && (DIUMPR_NUMRATCFG > 0))
    uint numFID;   /* buffer for FID number       */
    uint numRatio; /* buffer for IUMPR record index */

    /* allow numerator complete input only if dfc interface is not blocked */
    if (DFES_stCtlSetting == 0u)
    {
        /* buffer the FID number */
        numFID = FIDName.id;

        if ((DIUMPR_BinSearch(DIUMPR_idxRID2FID, DIUMPR_NUMRATCFG, numFID, &numRatio)) > 0u)
        {
            /* begin atomic!! make access to fid status array and counter arry atomic */
            DSM_LCK_START();

            DIUMPR_St[numRatio] |= DIUMPR_RLS_NUM_MSK;

            /* end atomic */
            DSM_LCK_END();
        }
    }
#else
    PARAM_UNUSED(FIDName.id);
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 *
 * uint DIUMPR_RlsDenPhy(DSM_FIdType FIDName)
 *
 * This function sets the physical activity for a configured IUMPR relevant diagnosis.
 *
 * \param           FID name of IUMPR record
 * \return          void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DIUMPR_RlsDenPhy(DSM_FIdType FIDName)
{
#if ((IUMPR_SY > 0) && (DIUMPR_NUMRATCFG > 0))
    uint numFID;   /* buffer for FID number       */
    uint numRatio; /* buffer for IUMPR record index */

    /* buffer the FID number */
    numFID = FIDName.id;

    if ((DIUMPR_BinSearch(DIUMPR_idxRID2FID, DIUMPR_NUMRATCFG, numFID, &numRatio)) > 0u)
    {
        /* begin atomic */
        DSM_LCK_START();

        DIUMPR_St[numRatio] |= DIUMPR_ACTV_CON_MSK;

        /* end atomic */
        DSM_LCK_END();
    }
#else
    PARAM_UNUSED(FIDName.id);
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 *
 * void DIUMPR_LckDenPhy(DSM_FIdType FIDName)
 *
 * This function clears the physical activity for a (configured) IUMPR relevant diagnosis.
 *
 * \param           FID name of IUMPR record
 * \return          void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DIUMPR_LckDenPhy(DSM_FIdType FIDName)
{
#if ((IUMPR_SY > 0) && (DIUMPR_NUMRATCFG > 0))
    uint numFID;   /* buffer for FID number       */
    uint numRatio; /* buffer for IUMPR record index */

    /* buffer the FID number */
    numFID = FIDName.id;

    if ((DIUMPR_BinSearch(DIUMPR_idxRID2FID, DIUMPR_NUMRATCFG, numFID, &numRatio)) > 0u)
    {
        /* begin atomic */
        DSM_LCK_START();

        /* MISRA RULE 43 VIOLATION: use of service lib for bit access causes warning */
        SrvB_ClrBitMaskU8(&DIUMPR_St[numRatio],DIUMPR_ACTV_CON_MSK);

        /* end atomic */
        DSM_LCK_END();
    }
#else
    PARAM_UNUSED(FIDName.id);
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 *
 * uint DIUMPR_GetCfgRatioNumInc(DSM_FIdType)
 *
 * This function returns if the numerator of the configured ratio,
 * addressed by the FID has incremented this dcy.
 * Only configured ratios supported where relation ratio to FID is fix.
 *
 * \param           FIDName of iumpr record
 * \return          true if numerator has incremented this dcy
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DIUMPR_GetCfgRatioNumInc(DSM_FIdType FIDName)
{
#if ((IUMPR_SY > 0) && (DIUMPR_NUMRATCFG > 0))
    uint numFID;   /* buffer for FID number       */
    uint numRatio; /* buffer for IUMPR record index */
    uint retVal;

    retVal = 0u;

    /* buffer the FID number */
    numFID = FIDName.id;

    if ((DIUMPR_BinSearch(DIUMPR_idxRID2FID, DIUMPR_NUMRATCFG, numFID, &numRatio)) > 0u)
    {
        retVal = (((DIUMPR_St[numRatio] & DIUMPR_NUM_COUNTED_MSK) > 0u) ? 1u : 0u);
    }

    return retVal;
#else
    PARAM_UNUSED(FIDName.id);
    return (0u);
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 *
 * bool DIUMPR_GetCfgRatioDenInc(DSM_FIdType)
 *
 * This function returns if the denominator of the configured ratio,
 * addressed by the FID has incremented this dcy.
 * Only configured ratios supported where relation ratio to FID is fix.
 *
 * \param           FIDName of iumpr record
 * \return          true if numerator has incremented this dcy
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DIUMPR_GetCfgRatioDenInc(DSM_FIdType FIDName)
{
#if ((IUMPR_SY > 0) && (DIUMPR_NUMRATCFG > 0))
    uint numFID;   /* buffer for FID number       */
    uint numRatio; /* buffer for IUMPR record index */
    uint retVal;

    retVal = 0u;

    /* buffer the FID number */
    numFID = FIDName.id;

    if ((DIUMPR_BinSearch(DIUMPR_idxRID2FID, DIUMPR_NUMRATCFG, numFID, &numRatio)) > 0u)
    {
        retVal = (((DIUMPR_St[numRatio] & DIUMPR_DENOM_COUNTED_MSK) > 0u) ? 1u : 0u);
    }

    return retVal;
#else
    PARAM_UNUSED(FIDName.id);
    return (0u);
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
