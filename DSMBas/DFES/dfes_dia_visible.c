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
#include "dfes_inf.h"
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#ifndef DSM_CONF_SUP_DFES_VIS_OBSV
    #error >>>> 'DSM_CONF_SUP_DFES_VIS_OBSV' undefined!
#endif


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* A subset of DFES_xClsPrio_CA defines the visibility.
 * The bits 1-4 in DFES_xClsPrio_CA[] serve a numeric priority and visibility.
 * DFES_PrioToVis[] and DSM_PrioToDiaOut[] do the visibility translation.
 * The verbal pavast computation and the visibility translation tables must match!
 * Any change in the verbal conversion must be mirrored here and eventually in dsmbas_out_pl.dump
 * (the verbal conversion exported for DSM calibration tool...).

Verbal encoding at DFES_xClsPrio_CA[]:
7 6 5 4 3 2 1 0
| | | | | | |  \_ | reserved for priority penalty (must not be used; tie rule for new/not scanned entries)

| | | | | |  \___ \  Visibility / priority starting with dezimal 1 inside the bitfield.
| | | | |  \_____  \ Any active entry must have priority > than "erased",
| | | |  \_______  / so the class priority level starts at the absolute value of 3 (ID=1 inside bitfield)
| | |  \_________ /  because (3 -1(penalty) =2) is greater than ("erased"=1)

| |  \___________ | limitation of dynamic priority (currently unused == 0)
|  \_____________ | limitation of dynamic priority (must be 1 if OBD or MaxPrio -== part of dynamic priority)
 \_______________ | limitation of dynamic priority (must be 1 if OBD or MaxPrio -== part of dynamic priority)

Current encoding (must be updated if changed in multiple files!)
ID, acting as index at DFES_PrioToVis[] and DSM_PrioToDiaOut[], is extracted from
    DFES_CAL_PRIO_HI_LO_POS     - 1st bit position and  (==1)
    DFES_CAL_PRIO_RELEVANT_LEN  - field size            (==4)

The verbal translation value has always a minimum offset of +2 to ID (starting with 3),
and an additional offset to support dynamic state priorities.

ID      Verbal

1       invisible_for_all_Testers
2       ServiceLow
3       ServiceHigh

4       OBDLow
5       OBDHigh
6       OBDHighPlus

7       ServiceHigh_MaxPrio

8       ServiceHigh_OBDLow_MaxPrio
9       ServiceHigh_OBDHigh_MaxPrio
10      ServiceHigh_OBDHighPlus_MaxPrio

  DFES_PrioToVis[ ]   decodes the ID bit field (bit1 ..bit4) into the new visibility
  DSM_PrioToDiaOut[ ] decodes the ID bit field (bit1 ..bit4) into the legacy visibility
*/
__PRAGMA_USE__dsm__50ms_1s__constant__arr8__START
const uint8 DFES_PrioToVis[ ] =
{

/* 0000       unused/invalid encoding prio==0 !   ********************************************/
    ( 0u ),

/* 0001       "invisible_for_all_Testers" ****************************************************/
    ( DFES_VIS_CLS_INVISIBLE ),

/* 0010       "ServiceLow" *******************************************************************/
    ( DFES_VIS_CLS_SERVICE_LOW ),

/* 0011       "ServiceHigh"  *****************************************************************/
    ( DFES_VIS_CLS_SERVICE_HIGH ),

/* 0100       "OBDLow" ***********************************************************************/
    ( DFES_VIS_CLS_OBD_LOW ),

/* 0101       "OBDHigh" **********************************************************************/
    ( DFES_VIS_CLS_OBD_HIGH_MSK ),

/* 0110       "OBDHighPlus" ******************************************************************/
    ( DFES_VIS_CLS_OBD_HIGHPLUS ),

/* 0111       "ServiceHigh_MaxPrio" **********************************************************/
    ( DFES_VIS_CLS_SERVICE_HIGH ), /* same visibility as "ServiceHigh" */

/* 1000      "ServiceHigh_OBDLow_MaxPrio" ***************************************************/
    ( DFES_VIS_CLS_OBD_LOW ),

/* 1001       "ServiceHigh_OBDHigh_MaxPrio" **************************************************/
    ( DFES_VIS_CLS_OBD_HIGH_MSK ),

/* 1010       "ServiceHigh_OBDHighPlus_MaxPrio" **********************************************/
    ( DFES_VIS_CLS_OBD_HIGHPLUS ),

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
__PRAGMA_USE__dsm__50ms_1s__constant__arr8__END


/**
 ***************************************************************************************************
 * The function returns TRUE if a check is OBD relevant.
 *
 * -
 *
 * \param     numCheck
 * \return    TRUE if the check is OBD relevant
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_GetOBDRelevance(uint numCheck)
{
    uint8  numCls;  /* class of dfc */
    uint16 visCls;  /* visibility of dfc */

    numCls = 0u;
    visCls = 0u;

    if((numCheck > 0u))
    {
        numCls = DFES_GetFltCls(numCheck);
        if (numCls > 0u)
        {
            uint prioCls;   /* priority of the DFC class */
            prioCls = DFES_GetPrio(numCls);
            prioCls = (uint16) SrvB_GetBitField(prioCls
                                      , DFES_CAL_PRIO_HI_LO_POS
                                      , DFES_CAL_PRIO_RELEVANT_LEN);
            /* get class visibility */
            visCls = DFES_PrioToVis[prioCls];
        }
    }
    /* in case of numCls == 0 visCls is 0 - returns no OBD relevance */
    return((uint)((visCls & DFES_VIS_CLS_OBD) > 0u));
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * The function returns True if a check is MIL relevant.
 *
 * -
 *
 * \param     void
 * \return    dfc number
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_GetMILRelevance(uint numCheck)
{
/* MISRA RULE 33 VIOLATION: The right hand operand contains no side effects, only status query */
    return((uint)((DFES_GetFltCls(numCheck))> 0) && ((DFES_GetMIL(DFES_GetFltCls(numCheck))) > 0));
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END





/* ================================================================================================= */
/* decentral visibility buffer */
/* ================================================================================================= */

/**
 ***************************************************************************************************
 * Returns the class depended visibility of a DFES entry
 * [The result of independently running polling handlers is used.
 *  In case of transition a delay must be expected!]
 *
 *
 * \param       idxFES = DFES line
 * \return      class visibility
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_GetClassVisibility(uint idxFES)
{
    uint numCheck;   /* buffer for check number of line to process */
    uint numCls;     /* buffer for class assigned to line to process */
    uint prioCls;    /* priority of the DFC class */
    uint visCls;     /* class visibility of the entry */

    visCls = 0;

    numCheck = DFES_numDFC[idxFES];

    /* only if Entry is used */
    if((numCheck > 0u) && (numCheck < (uint)DSM_ctCfgDFCMax))
    {
        numCls = DFES_GetFltCls(numCheck);
        prioCls = DFES_GetPrio(numCls);
        prioCls = (uint) SrvB_GetBitField(prioCls
                                  , DFES_CAL_PRIO_HI_LO_POS
                                  , DFES_CAL_PRIO_RELEVANT_LEN);

        /* get class visibility */
        visCls = DFES_PrioToVis[prioCls];
    }

    return visCls;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * Returns if a DFES entry is visible according to the filter criteria
 * [The result of independently running polling handlers is used.
 *  In case of transition a delay must be expected!]
 *
 *
 * \param       idxFES = DFES line
 * \param       clsMsk = filter mask for class of DFC
 * \param       stMsk  = filter mask for state of DFES entry
 * \param       fltMsk = filter mask for extended filtering
 * \return      false: entry not visible, true: entry visible
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_IsVisible (uint idxFES, uint clsMsk, uint stMsk, uint fltMsk)
{
    uint numCheck;   /* buffer for check number of line to process */
    uint ret;        /* return value: is entry visible */

#if (DFES_EXTDFLT_SY == 0)
    PARAM_UNUSED(fltMsk);
#endif

    ret = FALSE;

    numCheck = DFES_numDFC[idxFES];

    /* only if entry is used */
    if((numCheck > 0u) && (numCheck < (uint)DSM_ctCfgDFCMax))
    {
        /* class is selected by clsMsk */
        if ((clsMsk & DFES_GetClassVisibility(idxFES)) > 0)
        {
            /* entry state is selected by stMsk */
            if ((stMsk & DFES_StateVisibility[idxFES]) > 0)
            {
#if (DFES_EXTDFLT_SY > 0)
                /* entry is not filtered or reason of filtering is selected in fltMsk */
                if (((~fltMsk) & DFES_stFltr[idxFES]) == 0)
#endif
                {
                    ret = TRUE;
                }
            }
        }
    }

    return ret;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * fills the visibility buffer according to the selected visibility masks
 * the result is not sorted
 *
 *
 * \param       ptVis  = pointer to visibility buffer
 * \param       clsMsk = filter mask for class of DFC
 * \param       stMsk  = filter mask for state of DFES entry
 * \param       fltMsk = filter mask for extended filtering
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_VisSet (DFES_VisType* ptVis, uint clsMsk, uint stMsk, uint fltMsk)
{
    uint idxFES;   /* index DFES entry */

    ptVis->count = 0;

    for (idxFES = 0; idxFES < DFES_CNF_NUM_ENTRIES; idxFES++)
    {
        /* check if entry is visible */
        if (DFES_IsVisible(idxFES, clsMsk, stMsk, fltMsk))
        {
            ptVis->buffer[ptVis->count] = (uint8) idxFES;
            ptVis->count++;
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * sorts the visibility buffer according to history of the entry (old -> new)
 *
 *
 * \param       ptVis  = pointer to visibility buffer
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_VisSortHistOld2New (DFES_VisType* ptVis)
{
    uint idx;                    /* loop index */
    uint idxFinish;              /* index from which up list is sorted already */
    uint stSort;                 /* status of sort */
    uint idxBuffer;              /* buffer for exchange operation */

    /* sort only if more than one result was found */
    if(ptVis->count > 1)
    {
        /* set sort indicator to not sorted, at least one loop is necessary */
        stSort = 0;
        /* start sort from beginning, sort only the visible entries of list */
        idxFinish = ptVis->count;
        while(  (stSort == 0u)              /* not already sorted */
              &&(idxFinish > 1u))           /* something left to sort */
        {
            /* set in front of each loop sort indicator to sorted,
               if one element must be moved it is set to not sorted.
               So one loop without element move is necessary to finish sorting */
            stSort = 1;
            /* reduce for each loop search range by one, for first loop this handles the fact that
               with each calculation two elements are compared */
            idxFinish --;
            for(idx = 0; idx < idxFinish; idx++)
            {
                if(DFES_idxSequence[ptVis->buffer[idx]]
                     > DFES_idxSequence[ptVis->buffer[(idx + 1u)]])
                {
                    /* References must exchange places */
                    idxBuffer = ptVis->buffer[(idx + 1u)];
                    ptVis->buffer[(idx + 1u)] = ptVis->buffer[idx];
                    ptVis->buffer[idx ] = (uint8) idxBuffer;
                    stSort = 0u;
                }
            }
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * sorts the visibility buffer according to DFES entry
 *
 *
 * \param       ptVis  = pointer to visibility buffer
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_VisSortDFES (DFES_VisType* ptVis)
{
    uint idx;                    /* loop index */
    uint idxFinish;              /* index from which up list is sorted already */
    uint stSort;                 /* status of sort */
    uint idxBuffer;              /* buffer for exchange operation */

    /* sort only if more than one result was found */
    if(ptVis->count > 1)
    {
        /* set sort indicator to not sorted, at least one loop is necessary */
        stSort = 0;
        /* start sort from beginning, sort only the visible entries of list */
        idxFinish = ptVis->count;
        while(  (stSort == 0u)              /* not already sorted */
              &&(idxFinish > 1u))           /* something left to sort */
        {
            /* set in front of each loop sort indicator to sorted,
               if one element must be moved it is set to not sorted.
               So one loop without element move is necessary to finish sorting */
            stSort = 1;
            /* reduce for each loop search range by one, for first loop this handles the fact that
               with each calculation two elements are compared */
            idxFinish --;
            for(idx = 0; idx < idxFinish; idx++)
            {
                if(ptVis->buffer[idx] > ptVis->buffer[(idx + 1u)])
                {
                    /* References must exchange places */
                    idxBuffer = ptVis->buffer[(idx + 1u)];
                    ptVis->buffer[(idx + 1u)] = ptVis->buffer[idx];
                    ptVis->buffer[idx ] = (uint8) idxBuffer;
                    stSort = 0u;
                }
            }
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * Deletes an entry in the visibility buffer, following entries will be moved by 1
 *
 *
 * \param       ptVis  = pointer to visibility buffer
 * \param       idxVis = index of entry to be deleted
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_VisDelEntry(DFES_VisType* ptVis, uint idxVis)
{
    uint idx;

    /* idxVis is in allowed range */
    if(idxVis < ptVis->count)
    {
        /* move following entries */
        for (idx = idxVis; idx < (uint)(ptVis->count - 1); idx++)
        {
            ptVis->buffer[idx] = ptVis->buffer[idx + 1];
        }
        ptVis->count--;
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Calculates the union set of two visibility buffers
 *
 *
 * \param       ptVis1 = pointer to visibility buffer 1 (will contain the result)
 * \param       ptVis2 = pointer to visibility buffer 2 (will have the same content, only the
 *                       sequence of the entries in the buffer may be changed)
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_VisUnion(DFES_VisType* ptVis1, DFES_VisType* ptVis2)
{
    uint read1;        /* read pointer for buffer 1 */
    uint read2;        /* read pointer for buffer 2 */
    uint numEntries1;  /* number of entries in buffer 1 (before execution of the operation) */
    uint numEntries2;  /* number of entries in buffer 2 */

    /* init */
    read1 = 0;
    read2 = 0;
    numEntries1 = ptVis1->count;
    numEntries2 = ptVis2->count;

    /* sort the input buffers according to DFES line */
    DFES_VisSortDFES(ptVis1);
    DFES_VisSortDFES(ptVis2);

    /* calculate the union set, result in ptVis1 */
    while ((read1 < numEntries1) && (read2 < numEntries2))
    {
        if (ptVis1->buffer[read1] < ptVis2->buffer[read2])
        {
            /* entry in ptVis1 is not in ptVis2,
               entry already in ptVis1 => nothing to do */
            read1++;
        }
        else
        {
            if (ptVis1->buffer[read1] > ptVis2->buffer[read2])
            {
                /* entry in ptVis2 is not in ptVis1
                   insert entry into ptVis1 at the end */
                ptVis1->buffer[ptVis1->count] = ptVis2->buffer[read2];
                ptVis1->count++;
                read2++;
            }
            else
            {
                /* entry in ptVis1 is also in ptVis2 => nothing to do */
                read1++;
                read2++;
            }
        }
    }

    /* "end" of ptVis1 reached, but not of ptVis2 => copy the "rest" of ptVis2 to ptVis1 */
    while (read2 < numEntries2)
    {
        /* entry in ptVis2 is not in ptVis1
           insert entry into ptVis1 at the end */
        ptVis1->buffer[ptVis1->count] = ptVis2->buffer[read2];
        ptVis1->count++;
        read2++;
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * Calculates the difference set of two visibility buffers
 *
 *
 * \param       ptVis1 = pointer to visibility buffer 1 (will contain the result)
 * \param       ptVis2 = pointer to visibility buffer 2 (will have the same content, only the
 *                       sequence of the entries in the buffer may be changed)
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_VisDifference(DFES_VisType* ptVis1, DFES_VisType* ptVis2)
{
    uint read1;        /* read pointer for buffer 1 */
    uint read2;        /* read pointer for buffer 2 */

    /* init */
    read1 = 0;
    read2 = 0;

    /* sort the input buffers according to DFES line */
    DFES_VisSortDFES(ptVis1);
    DFES_VisSortDFES(ptVis2);

    /* calculate the difference set, result in ptVis1 */
    while ((read1 < ptVis1->count) && (read2 < ptVis2->count))
    {
        if (ptVis1->buffer[read1] < ptVis2->buffer[read2])
        {
            /* entry in ptVis1 is not in ptVis2 => nothing to do */
            read1++;
        }
        else
        {
            if (ptVis1->buffer[read1] > ptVis2->buffer[read2])
            {
                /* entry in ptVis2 is not in ptVis1 => nothing to do */
                read2++;
            }
            else
            {
                /* entry in ptVis1 is also in ptVis2 => remove entry from ptVis1 */
                DFES_VisDelEntry(ptVis1,read1);
                /* entry in ptVis1 deleted => don't increment read1 */
                read2++;
            }
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * Calculates the intersection set of two visibility buffers
 *
 *
 * \param       ptVis1 = pointer to visibility buffer 1 (will contain the result)
 * \param       ptVis2 = pointer to visibility buffer 2 (will have the same content, only the
 *                       sequence of the entries in the buffer may be changed)
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_VisIntersection(DFES_VisType* ptVis1, DFES_VisType* ptVis2)
{
    uint read1;        /* read pointer for buffer 1 */
    uint read2;        /* read pointer for buffer 2 */

    /* init */
    read1 = 0;
    read2 = 0;

    /* sort the input buffers according to DFES line */
    DFES_VisSortDFES(ptVis1);
    DFES_VisSortDFES(ptVis2);

    /* calculate the difference set, result in ptVis1 */
    while ((read1 < ptVis1->count) && (read2 < ptVis2->count))
    {
        if (ptVis1->buffer[read1] < ptVis2->buffer[read2])
        {
            /* entry in ptVis1 is not in ptVis2 => remove entry from ptVis1 */
            DFES_VisDelEntry(ptVis1,read1);
            /* entry in ptVis1 deleted => don't increment read1 */
        }
        else
        {
            if (ptVis1->buffer[read1] > ptVis2->buffer[read2])
            {
                /* entry in ptVis2 is not in ptVis1 => nothing to do */
                read2++;
            }
            else
            {
                /* entry in ptVis1 is also in ptVis2 => nothing to do */
                read1++;
                read2++;
            }
        }
    }

    /* "end" of ptVis2 reached, but not of ptVis1 => remove "rest" from ptVis1 */
    if (read1 < ptVis1->count)
    {
        /* remove done by changing the number of entries */
        ptVis1->count = (uint8) read1;
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#if (DSM_CONF_SUP_DFES_VIS_OBSV > 0)
/**
 ***************************************************************************************************
 * Observer for the class visibility of a DFES entry
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFES_VisObsv(void)
{
    if (DFES_ClsVisibilityEntry_C < DFES_numEntries)
    {
        DFES_ClsVisibility_mp = (uint16)DFES_GetClassVisibility(DFES_ClsVisibilityEntry_C);
    }
    else
    {
        DFES_ClsVisibility_mp = 0;
    }
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
#endif /* (DSM_CONF_SUP_DFES_VIS_OBSV > 0) */
