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

#include "common.h"
#include "dsmdur_inf.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
/* define number of counters as constants to make access from library possible */
__PRAGMA_USE__dsm__1_5ms__constant__x8__START
#if (DSMDUR_GLB_CNT_ENBL > 0)
const uint8 DSMDur_numGlbCnt = DSMDUR_NUM_GLB_CNT;
#endif
const uint8 DSMDur_numDFESCnt = DSMDUR_NUM_DFES_CNT;
__PRAGMA_USE__dsm__1_5ms__constant__x8__END


/* The counter values are placed into the ENVRAM, because they must be non volatile */

/* Since the message returned by DSMDur_GetTi() is reset in every driving cycle, it is necessary to
   explicitly accumulate the total time elapsed across all driving cycles. DSMDur_tiCum is used
   for this purpose */
MEMLAY_USE_ENVRAM(sint32, DSMDur_tiCum);

/* Copy of DSMDur_tiCum used as reference for accumulation */
MEMLAY_USE_ENVRAM(sint32, DSMDur_tiCumCpy);

/* Implementation for Renesas Compiler requires #pragma section statement for ENVRAM */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
#if (DSMDUR_GLB_CNT_ENBL > 0)
/* Global counters (32 bit values) */
MEMLAY_USE_ENVRAM(uint32, DSMDur_ctGlb[DSMDUR_NUM_GLB_CNT]);
/* last enable status of the counter */
MEMLAY_USE_ENVRAM(uint8 , DSMDur_stGlb[DSMDUR_NUM_GLB_CNT]);
#endif
/* Counter for PID21 and PID31 */
MEMLAY_USE_ENVRAM(uint32, DSMDur_ctPID21h);
MEMLAY_USE_ENVRAM(uint32, DSMDur_ctPID31h);
/* last enable status of the PID21 counter */
MEMLAY_USE_ENVRAM(uint8 , DSMDur_stPID21h);
#if(DSMDUR_SUPPID4D_SC > 0)
/* counter for PID4D */
MEMLAY_USE_ENVRAM(uint16, DSMDur_cntrPID4Dh);
#endif
#if(DSMDUR_SUPPID4E_SC > 0)
/* counter for PID4E */
MEMLAY_USE_ENVRAM(uint16, DSMDur_cntrPID4Eh);
#endif
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/* DFES specific counters (16 bit values), array size = number of dfes entries. Each counter
   set specified as separate array, all sets with conditional compilation. Up to now only 3 sets
   are supported (this should be more than sufficient) */

/* Implementation for Renesas Compiler requires #pragma section statement for ENVRAM */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif

#if DSMDUR_NUM_DFES_CNT > 0
MEMLAY_USE_ENVRAM(uint16, DSMDur_ctDFES0[DFES_CNF_NUM_ENTRIES]);
#endif


#if DSMDUR_NUM_DFES_CNT > 1
MEMLAY_USE_ENVRAM(uint16, DSMDur_ctDFES1[DFES_CNF_NUM_ENTRIES]);
#endif


#if DSMDUR_NUM_DFES_CNT > 2
MEMLAY_USE_ENVRAM(uint16, DSMDur_ctDFES2[DFES_CNF_NUM_ENTRIES]);
#endif

#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/* a pointer array to enable processing of multiple DFES counters within a loop */
uint16 * const DSMDur_adDFESCnt[]=
{
#if DSMDUR_NUM_DFES_CNT > 0
    DSMDur_ctDFES0,
#endif
#if DSMDUR_NUM_DFES_CNT > 1
    DSMDur_ctDFES1,
#endif
#if DSMDUR_NUM_DFES_CNT > 2
    DSMDur_ctDFES2 , /* comma must be within the conditional part */
#endif
    NULL     /* provide at least one element to make array initialisation valid */
};


__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
sint32 DSMDur_lRef;     /* Reference value for distance (length) */
sint32 DSMDur_lRef10m;  /* Reference value for distance (length) in 10m quantization */
sint32 DSMDur_tiRef;    /* Reference value for operation time */
#if((DSMDUR_SUPPID4D_SC > 0) ||(DSMDUR_SUPPID4E_SC >0))
sint32 DSMDur_tiRef60s; /* Reference value for operation time in 60s(1min) quanitisation */
#endif
__PRAGMA_USE__dsm__1_5ms__RAM__x32__END




/**
 ***************************************************************************************************
 * This function delivers the calibration values for distance increment.
 *
 * Because the library can not access directly the damos paramters, this function is used.
 *
 * \param    none
 * \return   number of counts for one distance increment.
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSMDur_GetDistInc(void)
{
    /* MISRA RULE 45 VIOLATION: Calibration parameters access contains pointer conversions */
    return(DSMDur_valEvntQntDist_C);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * This function delivers the calibration values for time increment.
 *
 * Because the library can not access directly the damos paramters, this function is used.
 *
 * \param    none
 * \return   number of counts for one distance increment.
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSMDur_GetTiInc(void)
{
    /* MISRA RULE 45 VIOLATION: Calibration parameters access contains pointer conversions */
    return(DSMDur_valEvntQntTi_C);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#if (DSMDUR_GLB_CNT_ENBL > 0)
/**
 ***************************************************************************************************
 * This function delivers the calibration values for enable conditions.
 *
 * Because the library can not access directly the damos paramters, this function is used.
 *
 * \param    counter number
 * \return   enable mask
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSMDur_GetGlbEnaCal(uint idx)
{
    /* MISRA RULE 45 VIOLATION: Calibration parameters access contains pointer conversions */
    return(DSMDur_xEnaGlb_CA[idx]);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
/**
 ***************************************************************************************************
 * This function delivers the calibration values for Reset conditions.
 *
 * Because the library can not access directly the damos paramters, this function is used.
 *
 * \param    counter number
 * \return   enable mask
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSMDur_GetGlbRstCal(uint idx)
{
    /* MISRA RULE 45 VIOLATION: Calibration parameters access contains pointer conversions */
    return(DSMDur_xRstGlb_CA[idx]);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * This function delivers the calibration values for counter event type.
 *
 * Because the library can not access directly the damos paramters, this function is used.
 *
 * \param    counter number
 * \return   enable mask
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSMDur_GetGlbEvntCal(uint idx)
{
    /* MISRA RULE 45 VIOLATION: Calibration parameters access contains pointer conversions */
    return(DSMDur_xSelEvntGlb_CA[idx]);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#endif


#if DSMDUR_NUM_DFES_CNT > 0


/**
 ***************************************************************************************************
 * This function delivers the calibration values for DFES enable conditions.
 *
 * Because the library can not access directly the damos paramters, this function is used.
 *
 * \param    counter number
 * \return   enable mask
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSMDur_GetDFESEnaCal(uint idx)
{
    /* MISRA RULE 45 VIOLATION: Calibration parameters access contains pointer conversions */
    return(DSMDur_xEnaDFES_CA[idx]);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
/**
 ***************************************************************************************************
 * This function delivers the calibration values for DFES Reset conditions.
 *
 * Because the library can not access directly the damos paramters, this function is used.
 *
 * \param    counter number
 * \return   enable mask
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSMDur_GetDFESRstCal(uint idx)
{
    /* MISRA RULE 45 VIOLATION: Calibration parameters access contains pointer conversions */
    return(DSMDur_xRstDFES_CA[idx]);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * This function delivers the calibration values for DFES counter event type.
 *
 * Because the library can not access directly the damos paramters, this function is used.
 *
 * \param    counter number
 * \return   enable mask
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSMDur_GetDFESEvntCal(uint idx)
{
    /* MISRA RULE 45 VIOLATION: Calibration parameters access contains pointer conversions */
    return(DSMDur_xSelEvntDFES_CA[idx]);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#endif






/**
 ***************************************************************************************************
 * Call library function for DFES duration counters if configured, else simply return.
 *
 * Because the configuration is only visible in the conf files, here a redirection happens
 * dependent on the configuration.
 *
 * !!! You may call this function only in context of central cooperative DSM actor !!!
 *
 * \param       counter events
 * \param
 * \return      void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMDur_CallDFESCnt(uint stEvnt)
{
    PARAM_UNUSED(stEvnt)
    ;

#if DSMDUR_NUM_DFES_CNT > 0
     /* call the counter specific routine */
    DSMDur_HandleDFESCnt(stEvnt);
#endif

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * If configured, reset selected DFES specific counters direct.
 *
 * !!! You may call this function only in context of central cooperative DSM actor !!!
 *
 * \param       index of dfes entry to clear
 * \param
 * \return      void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMDur_RstDFESCntSel(uint idx)
{
    PARAM_UNUSED(idx)
    ;
#if DSMDUR_NUM_DFES_CNT > 0
    DSMDur_ctDFES0[idx] = 0;
#endif
#if DSMDUR_NUM_DFES_CNT > 1
    DSMDur_ctDFES1[idx] = 0;
#endif
#if DSMDUR_NUM_DFES_CNT > 2
    DSMDur_ctDFES2[idx] = 0;
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Access function for duration counter values within the dfes.
 *
 * \param       index of dfes entry
 * \param       number of counter set
 * \return      counter value
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSMDur_GetDFESCnt(uint idxDFES,
                       uint idxCnt)
{
    uint ctBuf;

    /* init with default */
    ctBuf = 0;
    /* if counter set is available */
    if(  (idxCnt < (uint) DSMDur_numDFESCnt)
         /* and in allowed range */
       &&(idxDFES < (uint) DFES_CNF_NUM_ENTRIES))
    {
        ctBuf = (DSMDur_adDFESCnt[idxCnt])[idxDFES];
    }
    return( ctBuf );
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * Access function for duration counter values within the dfes.
 *
 * \param       index of dfes entry
 * \param       number of counter set
 * \return      counter value
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint32 DSMDur_GetGlbCnt(uint idxCnt)
{
    uint32 ctBuf;

    /* init with default */
    ctBuf = 0;

    #if DSMDUR_GLB_CNT_ENBL > 0
    /* if counter set is available */
    if(idxCnt < (uint) DSMDUR_NUM_GLB_CNT)
    {
        ctBuf = DSMDur_ctGlb[idxCnt];
    }
    #else
    PARAM_UNUSED(idxCnt);
    #endif
    return( ctBuf );
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
