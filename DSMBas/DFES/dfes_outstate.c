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


/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - fault event storage (fes) create from the entry state the output states
 *
 * \scope       INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"

#if(( DSMBAS_VAR_SY == 147 ) && ( CMBTYP_SY == 0 ))
#ifndef DFES_ADDLMILMOD_SC
  #error >>>> 'DFES_ADDLMILMOD_SC' undefined!
#endif
#endif

#if(!(( DSMBAS_VAR_SY == 147 ) && ( CMBTYP_SY == 0 )))
#ifdef DFES_ADDLMILMOD_SC
 #if DFES_ADDLMILMOD_SC == 1
   #error >>>> 'DFES_ADDLMILMOD_SC' can not be 1 in this project context!
 #endif
#endif
#endif

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* measurement values and messages; maybe messages later */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
uint8 DFES_stErrLamp;              /* status of all error lamps                                   */
uint8 DFES_stErrDia;               /* status of all tester visibilities                           */
uint8 DFES_stOutstate;             /* status of the outstate information                          */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
uint8 DFES_ctOBD;                  /* number of entries visible in OBD Mode 3                     */
uint8 DFES_ctOBDPend;              /* number of entries visible in OBD Mode 7                     */
uint8 DFES_ctMIL;                  /* number of entries illuminating the MIL                      */
uint8 DFES_ctSrv;                  /* number of entries visible for Service tester                */
uint8 DFES_ctEntry;                /* number of entries occupied in dfes                          */
uint8 DFES_ctEntryUsed;            /* number of DFES entries used - including hidden entries...   */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

#if DSM_CONF_SUP_DFES_CTOBDDEF == 1
__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
uint8 DFES_ctOBDDef;               /* number of entries visible in OBD Mode 7 or 3 actually defect*/
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END
#endif

/* temporary buffers for evaluation of above measurement points */
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
static uint8 DFES_ctOBDTmp;        /* number of entries visible in OBD Mode 3                     */
static uint8 DFES_ctOBDPendTmp;    /* number of entries visible in OBD Mode 7                     */
static uint8 DFES_ctMILTmp;        /* number of entries illuminating the MIL                      */
static uint8 DFES_ctSrvTmp;        /* number of entries visible for Service tester                */
static uint8 DFES_ctEntryTmp;      /* number of entries occupied in dfes                          */
static uint8 DFES_ctEntryUsedTmp;  /* number of DFES entries used - including hidden entries...   */
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END

#if DSM_CONF_SUP_DFES_CTOBDDEF == 1
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
static uint8 DFES_ctOBDDefTmp;    /* number of entries visible in OBD Mode 7 or 3 actually defect */
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END
#endif

#if (DFES_PDTC_SY > 0)
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
uint8 DFES_ctPDTC;                 /* number of entries visible in OBD Mode A (PDTC)              */
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END
#endif

/* fixed information, copy to RAM to make it visible to INCA */
__PRAGMA_USE__dsm__20ms__RAM__x8__START
uint8 DFES_numEntryAvl;            /* number of available entries                                 */
uint8 DFES_numFrzFrmSize;          /* size of one freeze frame in bytes                           */
uint8 DFES_numExtdFrzFrmSize;      /* size of one extended freeze frame in bytes                  */
uint8 DFES_numEnvSize;             /* size of one environment block in bytes                      */
__PRAGMA_USE__dsm__20ms__RAM__x8__END



/* internal variables for evaluation */
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
static uint8 DFES_stLampTmp;       /* temporary buffer for collection of lamp state over one
                                      scanning cycle (= number of FES entries calls)              */

static uint8 DFES_stDiaTmp;        /* temporary buffer for collection of status of all tester
                                      visibilities                                                */
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END


/**
 ***************************************************************************************************
 Matrix for entry state / output relevance matrix
 */
__PRAGMA_USE__dsm__50ms_1s__constant__arr16__START
const uint16 DSM_StateToDiaOut[ ] =
{

/* DFES_ST_ENTRY_PRIV_EMPTY         */
    ( 0 ), /* visible to nothing at all, because contains nothing at all */

/* DFES_ST_ENTRY_PRIV_HISTORY       */
    ( DFES_ST_DIA_OUT_MANUF_LOW ),

/* DFES_ST_ENTRY_PRIV_TEMP          */
    ( 0 ),

/* DFES_ST_ENTRY_PRIV_ALLOC_FRZ     */
    ( 0 ),

/* DFES_ST_ENTRY_MAN_ERR            */
    ( DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH ),

/* DFES_ST_ENTRY_MAN_OK_DEB         */
    ( DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH ),

/* DFES_ST_ENTRY_MAN_ERR_DEB        */
    ( DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH ),

/* DFES_ST_ENTRY_MAN_ERR_LEG        */
    ( DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH ),

/* DFES_ST_ENTRY_MAN_OK_LEG         */
    ( DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH ),

/* DFES_ST_ENTRY_MAN_OK             */
    ( DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH ),

/* DFES_ST_ENTRY_LEG_PEN            */
    ( DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH
    | DFES_ST_DIA_OUT_OBDPENDING ),

/* DFES_ST_ENTRY_LEG_CONF           */
    ( DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH
    | DFES_ST_DIA_OUT_OBDPENDING
    | DFES_ST_DIA_OUT_OBD_LOW
    | DFES_ST_DIA_OUT_OBD_HIGH
    | DFES_ST_DIA_OUT_OBD_HIGHPLUS ),

/* DFES_ST_ENTRY_LEG_CONF_PEN       */
    ( DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH
    | DFES_ST_DIA_OUT_OBDPENDING
    | DFES_ST_DIA_OUT_OBD_LOW
    | DFES_ST_DIA_OUT_OBD_HIGH
    | DFES_ST_DIA_OUT_OBD_HIGHPLUS ),

/* DFES_ST_ENTRY_LEG_CONF_HEAL      */
    ( DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH
    | DFES_ST_DIA_OUT_OBD_LOW
    | DFES_ST_DIA_OUT_OBD_HIGH
    | DFES_ST_DIA_OUT_OBD_HIGHPLUS ),

/* DFES_ST_ENTRY_LEG_CONF_AGE       */
    ( DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH
    | DFES_ST_DIA_OUT_OBD_LOW
    | DFES_ST_DIA_OUT_OBD_HIGH
    | DFES_ST_DIA_OUT_OBD_HIGHPLUS ),

};
__PRAGMA_USE__dsm__50ms_1s__constant__arr16__END


/* A subset of DFES_xClsPrio_CA defines the visibility.
 * See DFES_PrioToVis[] documentation! (master!)
*/
__PRAGMA_USE__dsm__50ms_1s__constant__arr16__START
static const uint16 DSM_PrioToDiaOut[ ] =
{

/* 0000       unused/invalid encoding prio==0 !   ********************************************/
    ( 0u ),

/* 0001       "invisible_for_all_Testers" ****************************************************/
    ( DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH ),

/* 0010       "ServiceLow" *******************************************************************/
    ( DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW ),

/* 0011       "ServiceHigh"  *****************************************************************/
    ( DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH ),

/* 0100       "OBDLow" ***********************************************************************/
    ( DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH
    | DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_OBDPENDING
    | DFES_ST_DIA_OUT_OBD_LOW ),

/* 0101       "OBDHigh" **********************************************************************/
    ( DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH
    | DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_OBDPENDING
    | DFES_ST_DIA_OUT_OBD_HIGH ),

/* 0110       "OBDHighPlus" ******************************************************************/
    ( DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH
    | DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_OBDPENDING
    | DFES_ST_DIA_OUT_OBD_HIGHPLUS ),

/* 0111       "ServiceHigh_MaxPrio" **********************************************************/
    ( DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH ), /* same visibility as "ServiceHigh" */

/* 1000      "ServiceHigh_OBDLow_MaxPrio" ***************************************************/
    ( DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH
    | DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_OBDPENDING
    | DFES_ST_DIA_OUT_OBD_LOW ),

/* 1001       "ServiceHigh_OBDHigh_MaxPrio" **************************************************/
    ( DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH
    | DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_OBDPENDING
    | DFES_ST_DIA_OUT_OBD_HIGH ),

/* 1010       "ServiceHigh_OBDHighPlus_MaxPrio" **********************************************/
    ( DFES_ST_DIA_OUT_MANUF_LOW
    | DFES_ST_DIA_OUT_MANUF_HIGH
    | DFES_ST_DIA_OUT_SERVICE_LOW
    | DFES_ST_DIA_OUT_SERVICE_HIGH
    | DFES_ST_DIA_OUT_RELEVANT
    | DFES_ST_DIA_OUT_OBDPENDING
    | DFES_ST_DIA_OUT_OBD_HIGHPLUS ),

/* 1011       invalid calibration value ******************************************************/
    ( 0u ),

/* 1100       invalid calibration value ******************************************************/
    ( 0u ),

/* 1101       invalid calibration value ******************************************************/
    ( 0u ),

/* 1110       invalid calibration value ******************************************************/
    ( 0u ),

/* 1111       invalid calibration value ******************************************************/
    ( 0u )

};
__PRAGMA_USE__dsm__50ms_1s__constant__arr16__END

/**
 ***************************************************************************************************
 Matrix for entry state / visibility matrix
 */
__PRAGMA_USE__dsm__50ms_1s__constant__arr8__START
static const uint8 DSM_StateToVis[ ] =
{

/* DFES_ST_ENTRY_PRIV_EMPTY         */
    ( 0 ), /* visible to nothing at all, because contains nothing at all */

/* DFES_ST_ENTRY_PRIV_HISTORY       */
    ( DFES_VIS_ST_DELETED ),

/* DFES_ST_ENTRY_PRIV_TEMP          */
    ( 0 ),

/* DFES_ST_ENTRY_PRIV_ALLOC_FRZ     */
    ( 0 ),

/* DFES_ST_ENTRY_MAN_ERR            */
    ( DFES_VIS_ST_SHADOW ),

/* DFES_ST_ENTRY_MAN_OK_DEB         */
    ( DFES_VIS_ST_SERVICE_HISTORY ),

/* DFES_ST_ENTRY_MAN_ERR_DEB        */
    ( DFES_VIS_ST_SERVICE_HISTORY ),

/* DFES_ST_ENTRY_MAN_ERR_LEG        */
    ( DFES_VIS_ST_SERVICE_HISTORY ),

/* DFES_ST_ENTRY_MAN_OK_LEG         */
    ( DFES_VIS_ST_SERVICE_HISTORY ),

/* DFES_ST_ENTRY_MAN_OK             */
    ( DFES_VIS_ST_SHADOW ),

/* DFES_ST_ENTRY_LEG_PEN            */
    ( DFES_VIS_ST_PENDING ),

/* DFES_ST_ENTRY_LEG_CONF           */
    ( DFES_VIS_ST_DEBOUNCE
    | DFES_VIS_ST_SERVICE03 ),

/* DFES_ST_ENTRY_LEG_CONF_PEN       */
    ( DFES_VIS_ST_PENDING
    | DFES_VIS_ST_SERVICE03 ),

/* DFES_ST_ENTRY_LEG_CONF_HEAL      */
    ( DFES_VIS_ST_SERVICE03 ),

/* DFES_ST_ENTRY_LEG_CONF_AGE       */
    ( DFES_VIS_ST_SERVICE03 ),

};
__PRAGMA_USE__dsm__50ms_1s__constant__arr8__END


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
static void DFES_HandleOutState(uint idxFES);
static uint DFES_GetStateVisibility (uint idxFES);
__PRAGMA_USE__CODE__dsm__LowSpeed__END




/**
 ***************************************************************************************************
 * This function calculates the tester out state depending on entry state and calibration parameter
 *
 * \param            idxFES    ( index of the DFES entry which must be processed )
 * \return           tester out state
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DFES_GetOutState (uint idxFES)
{
    uint  numCheck;   /* buffer for check number of line to process                               */
    uint  numClass;   /* buffer for class assigned to line to process                             */
    uint  stOutState; /* buffer for tester out state                                              */
    uint8 stEntry;    /* buffer for entry state                                                   */

#if (DFES_EXTDFLT_SY > 0)
    uint isExtFlt;   /* entry must not be OBD visible (scan tool visible) i.e. TCSORT entries     */
    isExtFlt = (uint)DFES_stFltr[idxFES];
#endif

    stOutState = 0;  /* set buffer for temporary status to default                                */

    /* Fetch fault check number and assigned fault class */
    numCheck = DFES_numDFC[idxFES];
    /* fetch status of entry  */
    stEntry = SrvB_GetBitFieldU8(DFES_stEntry[idxFES]
                              ,DFES_ST_ENTRY_POS
                              ,DFES_ST_ENTRY_LEN);
    /* only if Entry is used and visible */
    if((numCheck > 0u) && (numCheck < (uint)DSM_ctCfgDFCMax))
    {
        if ((stEntry > (uint)DFES_ST_ENTRY_PRIV_HISTORY)
        #if (DFES_EXTDFLT_SY > 0)
           && ((isExtFlt & (uint)(~(EXTD_FLTR_SRVC))) == 0u)     /* any remaining bit hides the entry */
        #endif
           )
        {
            numClass = DFES_GetFltCls(numCheck);

            /* get visibility based on calibration combined with visibility based on entry state */
            stOutState = Get_TesterOutState(numClass, stEntry);

            #if (DFES_EXTDFLT_SY > 0)
            if (isExtFlt != 0)
            {
                stOutState &= (uint) NON_OBDVISIBLE;           /* filtered entries never OBD visible  */
            }
            #endif

        } /* valid Check number and not filtered or hidden                                            */
        else
        {
            /* set visibility to manufacturer low if history                                           */
            if(stEntry == (uint)DFES_ST_ENTRY_PRIV_HISTORY)
            {
                /* regular DFC in erased state  */
                stOutState = DFES_ST_DIA_OUT_MANUF_LOW;
            }
        }
    }

    #if (DFES_PDTC_SY > 0)
    /* add PDTC visibility to visibility filter of current entry                              */
    #if (DSM_PDTCTSTRA_SY == 0)
    /* first check if PDTC status for this DFES entry is set (Mil On and Stored in ENVRAM)    */
    if ( ( (DFES_stEntry[idxFES] & DFES_ST_ENTRY_PDTC_STRD) != 0u) )
    #else
    /* first check if PDTC status for this DFES entry switch only MIL On                      */
    if ( ( (DFES_stEntry[idxFES] & DFES_ST_ENTRY_PDTC) != 0u) )
    #endif
    {
        /* set bit in out state buffer for "PDTC" status                                      */
        #if (DFES_EXTDFLT_SY > 0)
        /* bit is scan tool relevant (OBD relevant) - shown only if not filtered out          */
        if (isExtFlt == 0)
        #endif
        {
            stOutState |= DFES_ST_DIA_OUT_PDTC;
        }
    }
    #endif

    return stOutState;
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * This function calculates the DFES state depending part of the visibility
 * (for decentral visibility buffer)
 *
 * \param            idxFES    ( index of the DFES entry which must be processed )
 * \return           visibility
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
static uint DFES_GetStateVisibility (uint idxFES)
{
    uint  numCheck;   /* buffer for check number of line to process */
    uint  stVis;      /* buffer for visibility */
    uint8 stEntry;    /* buffer for entry state */

    stVis = 0;       /* init buffer */

    /* Fetch fault check number and assigned fault class */
    numCheck = DFES_numDFC[idxFES];
    /* fetch status of entry  */
    stEntry = SrvB_GetBitFieldU8(DFES_stEntry[idxFES]
                              ,DFES_ST_ENTRY_POS
                              ,DFES_ST_ENTRY_LEN);
    /* only if Entry has feasible DFC-Id */
    if((numCheck > 0u) && (numCheck < (uint)DSM_ctCfgDFCMax))
    {
        /* get visibility based on entry state */
        stVis = DSM_StateToVis[stEntry];
    }

    #if (DFES_PDTC_SY > 0)
    /* add PDTC visibility to visibility filter of current entry                              */
    #if (DSM_PDTCTSTRA_SY == 0)
    /* first check if PDTC status for this DFES entry is set (Mil On and Stored in ENVRAM)    */
    if ( ( (DFES_stEntry[idxFES] & DFES_ST_ENTRY_PDTC_STRD) != 0u) )
    #else
    /* first check if PDTC status for this DFES entry switch only MIL On                      */
    if ( ( (DFES_stEntry[idxFES] & DFES_ST_ENTRY_PDTC) != 0u) )
    #endif
    {
        /* set bit for "PDTC" status */
        stVis |= DFES_VIS_ST_PDTC;
    }
    #endif

    return stVis;
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * This function is called periodically.
 *
 * This function generates the output information depending on entry state and calibration parameter
 * Different characteristic counters are updated;
 * internal attributes (for filtering and lamp requests) are updated.
 *
 * The access to the check number is not protected against preemptive interruption. Because of the
 * cyclic update a eventually inconsistency will last only for a short time.
 *
 * \param            idxFES    ( index of the DFES entry which must be processed )
 * \return           none      (output state of entry, global counters updated)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
static void DFES_HandleOutState(uint idxFES)
{
    uint numCheck;   /* buffer for check number of line to process                                */
    uint numClass;   /* buffer for class assigned to line to process                              */
    uint stBuf;      /* buffer for temporary status                                               */
    uint8 stEntry;   /* buffer for entry state                                                    */
    uint stLamp;     /* Lamp buffer                                                               */
    uint stCheck;    /* actual status of check                                                    */
    uint xClsFltMIL; /* local buffer of MIL control calibration                                   */
    uint xClsFltSVS; /* local buffer of SVS control calibration                                   */


#if (DFES_EXTDFLT_SY > 0)
    uint isExtFlt;   /* entry must not be OBD visible (scan tool visible) i.e. TCSORT entries     */

    isExtFlt = (uint)DFES_stFltr[idxFES];
#endif

    /* calculate the tester out state */
    stBuf = DFES_GetOutState(idxFES);

    stLamp = 0;      /* set lamp status to default all lamps off                                  */

    /* count used entries - without lock since accumulated result anyhow not consistent
     * (Even hidden entries (TCSORT) are considered - internal input for monitor re-try of entries)
     */
    if (DFES_numDFCImdt[idxFES] > 0u)
    {
        DFES_ctEntryUsedTmp++;
    }
    /* Fetch fault check number and assigned fault class */
    numCheck = DFES_numDFC[idxFES];
    /* fetch status of entry  */
    stEntry = SrvB_GetBitFieldU8(DFES_stEntry[idxFES]
                              ,DFES_ST_ENTRY_POS
                              ,DFES_ST_ENTRY_LEN);

    /* only if Entry is used and visible */
    if((numCheck > 0u) && (numCheck < (uint)DSM_ctCfgDFCMax)
    #if (DFES_EXTDFLT_SY > 0)
       && ((isExtFlt & (uint)(~(EXTD_FLTR_SRVC))) == 0u)     /* any remaining bit hides the entry */
    #endif
       && (stEntry > (uint)DFES_ST_ENTRY_PRIV_HISTORY))
    {
        numClass = DFES_GetFltCls(numCheck);
        stCheck = DFC_st[numCheck];                            /* get the current check status    */

        /* count the used entries - used in dfes_mon to re-enter preempted entries! */
        DFES_ctEntryTmp++;

        /******************************************************************************************/
        /* evaluate MIL state:                                                                    */
        /******************************************************************************************/

        /* get MIL control calibration */
        xClsFltMIL = (uint)DFES_GetMIL(numClass);

        /* continuous MIL       */
        if((xClsFltMIL & DFES_LAMP_MODE_ON) > 0u) /* if continuous Mil calibrated for this check  */
        {
            if(   (stEntry == (uint)DFES_ST_ENTRY_LEG_CONF)
               || (stEntry == (uint)DFES_ST_ENTRY_LEG_CONF_HEAL))
            {
                stLamp |= (uint)DFES_ST_LAMP_OUT_MIL;       /* set the MIL continuous Bit         */
                #if (DFES_EXTDFLT_SY > 0)
                if (isExtFlt == 0u)
                #endif
                {
                    DFES_ctMILTmp ++;                       /* increment number of MIL entries    */

                }
            }
        }

        /***********************/
        /* blinking MIL       */
        /* the blinking state depends on on calibration and the actual defect state. This can be
           get from the DFC state */
        if((xClsFltMIL & DFES_LAMP_MODE_BLINK) > 0u) /* if blinking Mil calibrated for this check */
        {
            /* blinking MIL - Blinking_Lamp_Support and Blinking_and_Continous_Lamp_Supp          */
            uint stBlink;    /* buffer for Lamp Blink status                                      */
            stBlink =
            #if (( DSMBAS_VAR_SY == 147 ) && ( CMBTYP_SY == 0 ))
               #if(DFES_ADDLMILMOD_SC == 1)

               ((xClsFltMIL & DFES_LAMP_MODE_BLINK1) == 0u) &&
               ((xClsFltMIL & DFES_LAMP_MODE_BLINK2) == 0u) &&

               #endif
            #endif
               ((stCheck & DSM_ST_CHECK_INT_LDF_MSK) > 0u);

            #if (( DSMBAS_VAR_SY == 147 ) && ( CMBTYP_SY == 0 ))
               #if(DFES_ADDLMILMOD_SC == 1)
               /* blinking MIL - Blinking_Lamp_Support_2 and Blinking_and_Continous_Lamp_Supp_2   */
               stBlink = stBlink || (((xClsFltMIL & DFES_LAMP_MODE_BLINK1) > 0u ) &&
                        (stEntry == (uint)DFES_ST_ENTRY_LEG_CONF));

               /* blinking MIL - Blinking_Lamp_Support_2 */
               stBlink = stBlink || (((xClsFltMIL & DFES_LAMP_MODE_BLINK2) > 0u ) &&
                        (stEntry == (uint)DFES_ST_ENTRY_LEG_CONF_HEAL));
               #endif
            #endif

               if(stBlink != FALSE)
               {
                    stLamp |= (uint)DFES_ST_LAMP_OUT_MIL_BLINK;        /* set the MIL blink Bit   */
                    /* only continuous MIL counted - blinking not considered  for DFES_ctMIL      */
               }

        }

        /******************************************************************************************/
        /* evaluate SVS state:                                                                    */
        /******************************************************************************************/

        /* get SVS control calibration */
        xClsFltSVS = (uint)DFES_GetSVS(numClass);

        /* continuous SVS       */
        if(  ((xClsFltSVS & DFES_LAMP_MODE_ON) > 0u)   /* if cont. SVS calibrated for this check  */
           &&
             (SrvB_GetBit(DFES_stEntry[idxFES], DFES_ST_ENTRY_SVS_POS)) /* and state bit set      */
          )
        {
            stLamp |= (uint)DFES_ST_LAMP_OUT_SVS;               /* set the SVS continuous Bit     */
        }

        /***********************************/
        /* continuous SVS controlled by LDF */
        if(  ((xClsFltSVS & DFES_SVS_MODE_LDF) > 0u) /* if cont. SVS by LDF calibrated and        */
           &&
             ((stCheck & DSM_ST_CHECK_INT_LDF_MSK) > 0u)             /* last deb. state is defect */
          )
        {
            stLamp |= (uint)DFES_ST_LAMP_OUT_SVS;               /* set the SVS continuous Bit     */
        }

        /********************************************************************/
        /* continuous SVS controlled by LDF and manufactorer FLC (state bit) */
        if(  ((xClsFltSVS & DFES_SVS_MODE_LDF_FLC) > 0u) /* if cont. SVS by LDF && FLC calibrated */
           &&
             ((stCheck & DSM_ST_CHECK_INT_LDF_MSK) > 0u)                /* last deb. state is def */
           &&
             (SrvB_GetBit(DFES_stEntry[idxFES], DFES_ST_ENTRY_SVS_POS)) /* and state bit set      */
          )
        {
            stLamp |= (uint)DFES_ST_LAMP_OUT_SVS;               /* set the SVS continuous Bit     */
        }

        /**********************/
        /* blinking SVS       */
        /* the blinking state depends on calibration and the actual defect state. This can be
           get from the DFC state */
        if((xClsFltSVS & DFES_LAMP_MODE_BLINK) > 0u) /* if blinking SVS calibrated for this check */
        {

            if((stCheck & DSM_ST_CHECK_INT_LDF_MSK) > 0u)          /* last deb. state is def.     */
            {
                stLamp |=  (uint)DFES_ST_LAMP_OUT_SVS_BLINK;       /* set the MIL blink Bit       */
            }
        }

        /******************************************************************************************/
        /* collect global lamp requests; update entry dependent lamp requests                     */
        /******************************************************************************************/
        DFES_stLampTmp |= (uint8)stLamp;  /* or to summary */
        DFES_OutLamps[idxFES] = (uint8)stLamp;



        /******************************************************************************************/
        /* evaluate tester visibility                                                             */
        /******************************************************************************************/


        /* Service visibility */

        if((stBuf & (uint)( DFES_ST_DIA_OUT_SERVICE_LOW
                           | DFES_ST_DIA_OUT_SERVICE_HIGH)) > 0u )
        {
            DFES_ctSrvTmp ++;
        }


        /* OBD visibility */
        if((stBuf & (uint)(  DFES_ST_DIA_OUT_OBD_LOW
                           | DFES_ST_DIA_OUT_OBD_HIGHPLUS
                           | DFES_ST_DIA_OUT_OBD_HIGH)) > 0u)  /* if mode 3  due to this entry    */
        {
            DFES_ctOBDTmp ++;                             /* increment number of OBD entries      */
        }


        if((stBuf & (uint)DFES_ST_DIA_OUT_OBDPENDING) > 0u)/* if pending due to this entry        */
        {
            DFES_ctOBDPendTmp ++;                         /* increment number of OBD entries      */
        }

        #if DSM_CONF_SUP_DFES_CTOBDDEF == 1
        /* mode 3 or pending errors which are actually defect */
        if ((stBuf & (uint)(  DFES_ST_DIA_OUT_OBD_LOW
                           | DFES_ST_DIA_OUT_OBD_HIGH
                           | DFES_ST_DIA_OUT_OBD_HIGHPLUS
                           | DFES_ST_DIA_OUT_OBDPENDING)) > 0u)
        {
            if((stCheck & DSM_ST_CHECK_INT_LDF_MSK) > 0u)
            {
                DFES_ctOBDDefTmp ++;                     /* increment number of OBD defect entries*/
            }
        }
        #endif


    } /* valid Check number and not filtered or hidden                                            */
    else
    {
        /* set no lamps for erased or empty entries or hidden entries                             */
        DFES_OutLamps[idxFES] = 0;
        if((numCheck > 0u) && (numCheck < (uint)DSM_ctCfgDFCMax)
           && (stEntry == (uint)DFES_ST_ENTRY_PRIV_HISTORY))
        {
            /* regular DFC in erased state  */

            /* if PDTC flags are currently set, count the Entry as a used entry
               to avoid re-enter mechanism in module dfes_mon...  */
            if ((DFES_stEntry[idxFES] &  DFES_ST_ENTRY_PDTC) != 0u)
            {
                /* count a PDTC marked entry as a used entries */
                DFES_ctEntryTmp++;
            }
        }
    }

    /* accumulate entry state into [temporary] summary state */
    DFES_stDiaTmp         |= (uint8) (stBuf & 0xFF);  /* summarize tester visibilities        */

    /* update current visibility per entry */
    DFES_StateVisibility[idxFES] = (uint16)DFES_GetStateVisibility(idxFES);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END



/**
 ***************************************************************************************************
 * This function is scheduled periodically in the background task.
 *
 * This function scans through the fcm. During each call for one entry the output state is
 * evaluated
 *
 * \param            void
 * \return           void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFES_ScanOutState( void )
{
    static uint8 DFES_ctScanOut;           /* loop variable                                       */


    /* start scanning only if all input data are valid (including DFES_stFltr[])*/
    #if (DFES_EXTDFLT_SY > 0)
    if (((uint)DFES_stExtdFltr & (uint)DFES_EXTD_FLTR_MSK) == (uint)DFES_EXTD_FLTR_MSK)
    #else
    if (TRUE)
    #endif
    {
        /* Handle overflow of working index. This must be first statement, to avoid problems if
           the variables are not correct initialized. Increment should happen only after scanning
           because otherwise the first cycle skips the first entry. */
        if(DFES_ctScanOut >= DFES_numEntries)
        {
            DFES_ctScanOut = 0;
        }

        /* scan one entry */
        DFES_HandleOutState(DFES_ctScanOut);

        /* if last entry,  evaluate output messages */
        if(DFES_ctScanOut == (DFES_numEntries - 1))
        {
            DFES_stErrLamp = DFES_stLampTmp;   /* write temporary value to output message         */
            DFES_stLampTmp = 0;                /* reset for next scan cycle                       */
            DFES_stErrDia  = DFES_stDiaTmp;    /* write temporary value to output message         */
            DFES_stDiaTmp  = 0;                /* reset for next scan cycle                       */

            /* copy temporary counters to output */
            DFES_ctOBD        = DFES_ctOBDTmp;
            DFES_ctOBDPend    = DFES_ctOBDPendTmp;
            DFES_ctMIL        = DFES_ctMILTmp;
            DFES_ctSrv        = DFES_ctSrvTmp;
            DFES_ctEntry      = DFES_ctEntryTmp;
            DFES_ctEntryUsed  = DFES_ctEntryUsedTmp;

            #if DSM_CONF_SUP_DFES_CTOBDDEF == 1
            DFES_ctOBDDef     = DFES_ctOBDDefTmp;
            #endif

            /* reset temporary counters */
            DFES_ctOBDTmp       = 0;
            DFES_ctOBDPendTmp   = 0;
            DFES_ctMILTmp       = 0;
            DFES_ctSrvTmp       = 0;
            DFES_ctEntryTmp     = 0;
            DFES_ctEntryUsedTmp = 0;

            #if DSM_CONF_SUP_DFES_CTOBDDEF == 1
            DFES_ctOBDDefTmp  = 0;
            #endif

            /* copy constant values to ram to make them visible */
            DFES_numEntryAvl        =  DFES_numEntries;
            DFES_numFrzFrmSize      =  DFES_numSizeFrzFrRAM;
            DFES_numExtdFrzFrmSize  =  DFES_numSizeExtdFrzFrRAM;
            DFES_numEnvSize         =  DFES_numSizeEnvRAM;
            /* mark the results as valid */
            DFES_stOutstate     =  TRUE;

        }
        /* increment loop variable, overflow handled at begin of next call */
        DFES_ctScanOut ++;
    }
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END

/**
 ***************************************************************************************************
 * This function generates the DiaOutState information depending on entry state and
 * calibration parameter.
 * [This function is called if the stored outstate value is not usable.]
 *
 *
 * \param            numClass    (class assigned to line)
 * \param            stEntry     (entry state of the line)
 * \return           calculated visibility state of line
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint Get_TesterOutState(uint numClass, uint stEntry)
{
    uint8 stPrio;       /* buffer for priority calibration (internal return value)                */
    uint  stBufLocal;   /* buffer for temporary status                                            */

    /* set return value to default value */
    stBufLocal   = 0u;

    /******************************************************************************************/
    /* evaluate tester visibility                                                             */
    /******************************************************************************************/
    stPrio = DFES_GetPrio(numClass);          /* get priority calibration for entry           */

    stPrio = SrvB_GetBitFieldU8(stPrio
                              , DFES_CAL_PRIO_HI_LO_POS
                              , DFES_CAL_PRIO_RELEVANT_LEN);

    /* get visibility based on calibration            */
    stBufLocal = DSM_PrioToDiaOut[stPrio];

    /* combine with visibility based on entry state*/
    stBufLocal &= (uint)DSM_StateToDiaOut[stEntry];

     /* return state */
    return(stBufLocal);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * This function kicks off a single calculation of all outstates.
 * The number characteristic entries are counted -> tester queries can be answered.
 *
 *
 * \param            void
 * \return           void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFES_IniOutState(void)
{
    uint idx;

#if (DSMAUX_TCSORT_SY > 0)
    /* ensure that extended filtering is already computed */
    DSMAUX_TCSortInit();
#endif

    /* evaluate OutState for all lines (including counters for PID01) */
    for(idx = 0; idx < (uint)DFES_numEntries; idx++)
    {
        DFES_ScanOutState();
    }
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
