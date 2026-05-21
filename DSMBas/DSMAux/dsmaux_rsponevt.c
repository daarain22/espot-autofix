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
#include "dsmaux_inf.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

 /* number of elements - length of event ring buffer                                              */
#define DSMAUX_ROEBUF_DEPTH      (1u << (DSMAUX_ROEBUFLEN))
 /* event counter/pointer modulo x - done by mask operation (therefore length 2**n)                */
#define DSMAUX_EVTCNT_MASK           (DSMAUX_ROEBUF_DEPTH - 1u)



/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#if (DSMAUX_ROEBUFLEN > 0)
#if (DSMAUX_ROEBUFUSEENVRAM > 0)

/* Implementation for Renesas Compiler requires #pragma section statement for ENVRAM */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
/* MISRA RULE 27 VIOLATION: should be externally visible  */
MEMLAY_USE_ENVRAM(uint16, DSMAUX_WrEvtCnt);
/* MISRA RULE 27 VIOLATION: should be externally visible  */
MEMLAY_USE_ENVRAM(uint8 , DSMAUX_ROE_EvtTyp     [DSMAUX_ROEBUF_DEPTH]);
/* MISRA RULE 27 VIOLATION: should be externally visible  */
MEMLAY_USE_ENVRAM(uint8 , DSMAUX_ROE_EvtIdxFES  [DSMAUX_ROEBUF_DEPTH]);
/* MISRA RULE 27 VIOLATION: should be externally visible  */
MEMLAY_USE_ENVRAM(uint16, DSMAUX_ROE_DFCName    [DSMAUX_ROEBUF_DEPTH]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

#else
__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* MISRA RULE 27 VIOLATION: should be externally visible  */
uint16 DSMAUX_WrEvtCnt;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
/* MISRA RULE 27 VIOLATION: should be externally visible  */
uint8  DSMAUX_ROE_EvtTyp    [DSMAUX_ROEBUF_DEPTH];
/* MISRA RULE 27 VIOLATION: should be externally visible  */
uint8  DSMAUX_ROE_EvtIdxFES [DSMAUX_ROEBUF_DEPTH];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
/* MISRA RULE 27 VIOLATION: should be externally visible  */
uint16 DSMAUX_ROE_DFCName   [DSMAUX_ROEBUF_DEPTH];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END
#endif
#endif


#if (DSMAUX_ROEBUFLEN > 0)
/**
 ***************************************************************************************************
 * Function which handles the read pointer and returns the last buffered event values.
 *
 * This function contains the following functionalities:
 *     - returns the buffered event values
 *     - update the given read counter to the next event buffer entry
 *
 * \return      status of event buffer access
 *              0 = no new event available,
 *              1 = read pointer updated, last buffer values returned
 *              2 = read pointer updated, last buffer values returned, buffer overflow
 * \param       buffer value type of DSMAUX_EvtType
 *
 * \param       uint16 customer specific read counter value
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSMAUX_RdLstEvtVal(DSMAUX_EvtType *valBuffer, uint16 *valRdCnt)
{
    uint    valLocEvtPtr;       /* local event pointer to get the requested information */
    uint8   valRet;             /* buffer for return value */


    /* init return value */
    valRet = 0u;

    /************************************************/
    /* handle event buffer request and read pointer */
    /************************************************/

    /* Begin atomic */
    DSM_LCK_START();

    if(DSMAUX_WrEvtCnt != *valRdCnt)
    {
        /* calculat ring buffer distance and      */
        /* check if event buffer overflow occours */
        if( (DSMAUX_WrEvtCnt - *valRdCnt) > (uint16)DSMAUX_ROEBUF_DEPTH )
        {
            /* yes, event buffer overflow occours */
            /* calculate correct distance to fit the array depth */
            /* check if special handling is necessary in case negative result of array distance */
            *valRdCnt = DSMAUX_WrEvtCnt - (uint16)DSMAUX_ROEBUF_DEPTH;
            valRet = 2u;
        }
        else
        {
            /* normal handling  */
            valRet = 1u;
        }

        /* calculate local pointer to event array */
        valLocEvtPtr = (uint)(*valRdCnt & (uint16)DSMAUX_EVTCNT_MASK);

        /* increment read counter  */
        (*valRdCnt)++;

        /* get event buffer entries */
        valBuffer->LstEvtTyp    = DSMAUX_ROE_EvtTyp     [valLocEvtPtr];
        valBuffer->LstEvtIdxFES = DSMAUX_ROE_EvtIdxFES  [valLocEvtPtr];
        valBuffer->Lst_idxDFC   = DSMAUX_ROE_DFCName    [valLocEvtPtr];
    }
    else
    {
        /* no new event available */
        valRet = 0u;
    }

    /* End atomic */
    DSM_LCK_END();

    return(valRet);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#else
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
/* MISRA RULE 8.13 VIOLATION: Public interface, prototype change not possible now */
uint8 DSMAUX_RdLstEvtVal(DSMAUX_EvtType *valBuffer, uint16 *valRdCnt)
{
    /* set all values to 0 */
    PARAM_UNUSED( *valRdCnt);
    PARAM_UNUSED(valBuffer->LstEvtTyp);
    return(0u);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


#if (DSMAUX_ROEBUFLEN > 0)
/**
 ***************************************************************************************************
 *
 *
 * Function to get the current write counter value
 *
 * \return      current write counter value
 *
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 DSMAUX_GetEvtWrtCnt (void)
{
    /* Set the read counter value to current write counter value */

    /* update read pointer */
    return(DSMAUX_WrEvtCnt);

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#else
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 DSMAUX_GetEvtWrtCnt (void)
{
    /* Set the read counter value to current write counter value */

    /* update read pointer */
    return(0u);

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif



#if (DSMAUX_ROEBUFLEN > 0)
/**
 ***************************************************************************************************
 *
 *
 * Function to fill the internal event buffer to store all occoured DSM events
 *
 * \return      void
 * \param       buffer value type of DSMAUX_EvtType
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_FillEvtBuf( DSMAUX_EvtType lstEvnt)
{
    /* Function has a free runing write pointer,
       due to this a buffer overflow is possible,
       so only the last 2^n events are stored */

    /* Begin atomic */
    DSM_LCK_START();

    /* store event buffer entries */
    DSMAUX_ROE_EvtTyp   [DSMAUX_WrEvtCnt & (uint16)DSMAUX_EVTCNT_MASK] = lstEvnt.LstEvtTyp;
    DSMAUX_ROE_EvtIdxFES[DSMAUX_WrEvtCnt & (uint16)DSMAUX_EVTCNT_MASK] = lstEvnt.LstEvtIdxFES;
    DSMAUX_ROE_DFCName  [DSMAUX_WrEvtCnt & (uint16)DSMAUX_EVTCNT_MASK] = (uint16)lstEvnt.Lst_idxDFC;

    /* increment the write counter */
    DSMAUX_WrEvtCnt++;

    /* End atomic */
    DSM_LCK_END();
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

/**
 ***************************************************************************************************
 *
 *
 * Checks if DFES_entry of event is still valid (entry is still assigned to the same DFC)
 *
 * \return      void
 * \param       event of DSMAUX_EvtType to check
 * \retval      =0 if event is invalid
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSMAUX_ChkEvtValid(DSMAUX_EvtType evt)
{
    uint evtIdxFES;
    uint evtDFC;
    uint retVal;

    evtIdxFES   = evt.LstEvtIdxFES;
    evtDFC      = evt.Lst_idxDFC;

    retVal = 1u;

    if (evtIdxFES != IDXFES_NOT_VALID)
    {
        if (evtDFC != (uint)DFES_numDFCImdt[evtIdxFES])
        {
            /* mismatch between DFES_entry and DFC of event */
            retVal = 0u;
        }
    }
    return retVal;

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
