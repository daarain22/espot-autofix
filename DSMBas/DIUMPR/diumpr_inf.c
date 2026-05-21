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
 * DIUMPR_GetInfoData - Interfacefunction of DIUMPR
 *
 *                  This function delivers all neccessary data about DIUMPR
 *                  and the status of this interface function.
 *                  Function does an intermitting read to DIUMPR ratios.
 *
 * \param           uint8 *   adTmpBuf_u8      - pointer to given buffer
 * \param           uint8     numbufsize_u8    - number of bytes of the given buffer
 * \return          uint      stReturn         - status of this interface function
 * \seealso         ISO/DIS 15031 for details
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DIUMPR_GetInfoData(uint8 * adTmpBuf_u8, uint8 numBufSize_u8)
{
#if ((IUMPR_SY > 0) && ((DIUMPR_NUMRATCLB > 0) || (DIUMPR_NUMRATCFG > 0)))
/***************************************************************************************************
 *  The content depents on
 *     old IUMPR version or reviewed one (IUMPR_VERS_SY)
 *     spark- or self-ignition           (CMBTYP_SY)
 *
 *  Two new groups had been added in te reviewed version
 *  With the review the content for self ignition engine has ben changed completly.
 *  For detailed information see current version of J1979 or ISO 14 429
 *
 ***************************************************************************************************
 */

    /* temporary variables */
    uint stReturn;                       /* temporary value for the return state of the function  */
    uint Idx;                            /* local loop variable                                   */
    uint numByteResp;                    /* number of bytes in response                           */
    uint idxRatio;                       /* local variable for ratio index                        */


    /* result is available after first call of DIUMPR_Proc, especially DIUMPR_numIndGrp */
    stReturn = DIUMPR_OK;

    /* get length of response */
    numByteResp = (uint)((4 * DIUMPR_NUM_GROUPS_SY) + 1);
    /*    (((DIUMPR_numGroups-1)*2)+2)*2)+1  = (4 * DIUMPR_numGroups) + 1
                   |          |  |  |  |  |
                   |          |  |  |  |   \_ Byte #3: Number of data items
                   |          |  |  |  |
                   |          |  |  |   \____ calculate number of 8bit value from 16bit value
                   |          |  |  |
                   |          |  |   \_______ general denominator and ignition cycle counter
                   |          |  |
                   |          |   \__________ numerator and denominator
                   |          |
                   |           \_____________ group private not considered
                   |
                    \________________________ number of groups
    */

    /* check size of response buffer */
    if (numByteResp > (uint)numBufSize_u8)
    {
        /* Data exceeds the Buffer size of the given buffer */
        stReturn = DIUMPR_BUFFER_SIZE_EXCEEDED;
    }

    /* all checks finished, copy calculated result in the response buffer */
    if (stReturn == DIUMPR_OK)
    {
        uint16 locCt; /* serves for single read access */

        /* copy number of data items */
        /* = 2 * (DIUMPR_numGroups - 1) + 1 + 1 = 2 * DIUMPR_numGroups */
        /*  (Num + Den) * (number of groups - private group) + genDen + IgnCtr */
        adTmpBuf_u8[0] = 2u * DIUMPR_NUM_GROUPS_SY;

        /* copy general denominator to buffer */
        /* ---------------------------------- */

        locCt = DIUMPR_ctGenDenom;
        /* copy high byte */
        adTmpBuf_u8[1] = (uint8)(locCt >> DIUMPR_BYTE);

        /* copy low byte */
        adTmpBuf_u8[2] = (uint8)locCt;

        /* copy ignition cycle counter to buffer */
        /* ------------------------------------- */

        locCt = DIUMPR_ctIgn;
        /* copy high byte */
        adTmpBuf_u8[3] = (uint8)(locCt >> DIUMPR_BYTE);

        /* copy low byte */
        adTmpBuf_u8[4] = (uint8)locCt;


        /* copy numerator and denominator of each group to buffer */
        /* ------------------------------------------------------ */

        /* for all groups unless private (- 1) */
        DSM_LCK_START();
        /* each IUMPR ratio is one logical unit (numerator+denominator)
         * but an outer lock is more runtime efficient */
        for(Idx=0; Idx< (uint)(DIUMPR_NUM_GROUPS_SY - 1); Idx++)
        {
            uint16 locCtNum;    /* serves for single read access */
            uint16 locCtDenom;  /* serves for single read access */

            locCtNum    = 0;
            locCtDenom  = 0;

            idxRatio = (uint)DIUMPR_numIndGrp[Idx];

#if (DIUMPR_NUMRATCLB > 0)  /* calibrated records exists - single or mixed */
            if (idxRatio < (uint)DIUMPR_NUMRATCLB)
            {
                /* IUMPR record from calibration */
                /* each IUMPR ratio is one logical unit (numerator+denominator)
                 * but an outer lock is more runtime efficient */
                locCtNum   = DIUMPR_ctNum[idxRatio];
                locCtDenom = DIUMPR_ctDenom[idxRatio];
            }
#if (DIUMPR_NUMRATCFG > 0)  /* configured records exists too - mixed case */
            else if (idxRatio < (uint)(DIUMPR_NUMRATCLB + DIUMPR_NUMRATCFG))
            {
                /* IUMPR record from configuration */
                idxRatio -= (uint)DIUMPR_NUMRATCLB;
                /* each IUMPR ratio is one logical unit (numerator+denominator)
                 * but an outer lock is more runtime efficient */
                locCtNum   = DIUMPR_Num[idxRatio];
                locCtDenom = DIUMPR_Den[idxRatio];
            }
#endif
#else   /* only configured records exist */
            if (idxRatio < (uint)DIUMPR_NUMRATCFG)
            {
                /* IUMPR record from configuration - no calibrated record exists */
                /* each IUMPR ratio is one logical unit (numerator+denominator)
                 * but an outer lock is more runtime efficient */
                locCtNum   = DIUMPR_Num[idxRatio];
                locCtDenom = DIUMPR_Den[idxRatio];
            }
#endif  /* independent of record type - ratio of unused groups encoded as (0, 0) */
            else
            {
                /* default value is zero for unused component groups */
            }

            /* copy high byte of numerator */
            adTmpBuf_u8[(4u*Idx)+5u] = (uint8)(locCtNum >> DIUMPR_BYTE);

            /* copy low byte of numerator */
            adTmpBuf_u8[(4u*Idx)+6u] = (uint8)locCtNum;

            /* copy high byte of denominator */
            adTmpBuf_u8[(4u*Idx)+7u] = (uint8)(locCtDenom >> DIUMPR_BYTE);

            /* copy low byte of denominator */
            adTmpBuf_u8[(4u*Idx)+8u] = (uint8)locCtDenom;
        }
        DSM_LCK_END();
    }

    return( stReturn );
#else   /* no IUMPR functionality or no IUMPR record exists */
    /* in order to support the PID$00 computation of servic$09 ... */
    adTmpBuf_u8[0] = 0;         /* PARAM_UNUSED(adTmpBuf_u8); */
    PARAM_UNUSED(numBufSize_u8);

    return (DIUMPR_DATA_NOT_AVAILABLE);

#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 *
 * uint DIUMPR_GetScanState(void)
 *
 * This function returns the evaluation status of all ratios for the postdrive handling.
 * As soon as all ratios are scanned the function return true.
 *
 * \param           void
 * \return          TRUE: scan process finished, FALSE: further postdrive delay required
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DIUMPR_GetScanState(void)
{
#if (IUMPR_SY > 0)
    return((DIUMPR_stScanRatios == 1u) ? 1u : 0u);
#else
    return(1u);
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 *
 * uint DIUMPR_GetGenDenomStatus(void)
 *
 * This function returns the evaluation status of General denominator.
 *
 * \param           void
 * \return          General denominator status
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint32 DIUMPR_GetGenDenomStatus(void)
{
#if (IUMPR_SY > 0)
    return DIUMPR_stEnaDenom;
#else
    return(0);
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 *
 * uint DIUMPR_GetGenDenom(void)
 *
 * This function returns General Denominator counter value.
 *
 * \param           void
 * \return          value of GeneralDenominator uint16
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DIUMPR_GetGenDenom(void)
{
#if (IUMPR_SY > 0)
    return(DIUMPR_ctGenDenom);
#else
    return(0);
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 *
 * uint DIUMPR_GetIgnCycleCnt(void)
 *
 * This function returns IngnitionCycleCounter value.
 *
 * \param           void
 * \return          value of IgnitionCycleCounter uint16
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DIUMPR_GetIgnCycleCnt(void)
{
#if (IUMPR_SY > 0)
    return(DIUMPR_ctIgn);
#else
    return(0);
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


#if ((HEVPLINAVL_SC > 0) && (DIUMPR_FUENGOPERTI_SC > 0))
/**
 ***************************************************************************************************
 *
 * uint DIUMPR_GetIgnCycleFuEngCnt(void)
 *
 * This function returns IngnitionCycleFueledEngineCounter value.
 *
 * \param           void
 * \return          value of DIUMPR_ctIgnFuEng uint16
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 DIUMPR_GetIgnCycleFuEngCnt(void)
{
#if (IUMPR_SY > 0)
    return(DIUMPR_ctIgnFuEng);
#else
    return(0);
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/**
 ***************************************************************************************************
 *
 * uint DIUMPR_GetPDTCEnStatus(void)
 *
 * interface to get the PDTC cycle status.
 *
 * \param           void
 * \return          PDTC cycle status
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DIUMPR_GetPDTCEnStatus(void)
{
#if ((IUMPR_SY > 0) && (DFES_PDTC_SY > 0))
    return (uint) DIUMPR_stEnaPDTC;
#else
    return(0);
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
