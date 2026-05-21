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
#include "dsmrdy_inf.h"

/* API functions always provided for GS, independent to DSMRDY_INHP41_SY, DSMRDY_SUPPID41_SY
   to avoid linking problems with DSMRDY_SUPPID41_SY = 0 */
#if ((DSMRDY_INHP41_SY > 0) || (CMBTYP_SY == CMBTYP_GS))

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* to get notification about layout changes/group encoding */
#if (DSMRDY_BYTEB_RDY_DEST_POS != 20)
        #error >>>> 'DSMRDY_BYTEB_RDY_DEST_POS' changed - check layout of group encoding
#endif
#if (DSMRDY_BYTECD_SRC_POS != 3)
        #error >>>> 'DSMRDY_BYTECD_SRC_POS' changed - check layout of group encoding
#endif
#if (DSMRDY_BYTECD_LOCK_DEST_POS != 8)
        #error >>>> 'DSMRDY_BYTECD_LOCK_DEST_POS' changed - check layout of group encoding
#endif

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


/**
 ***************************************************************************************************
 * Sets the status of the group of the mentioned DFC to completed (Pid41 or Readiness)
 *
 * This function is called diagnostic functions directly.
 * This function must not be called from ISRs or preemptive tasks.
 *
 * \param        numDFC (DFC ID which characterizes the group), Mode=0: PID41 else Readiness
 * \return       void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMRdy_Complete(uint numDFC, uint Mode)
{
    uint groupIdx;          /* index of current group                                             */
    uint internMsk;         /* bit encoded group id                                               */
    uint externMsk;         /* bit encoded group id                                               */
    uint curDfcIdx;         /* running index of DFC list                                          */
    uint curGrpLim;         /* running index of DFC list                                          */
    uint32 extRdyState;     /* copy of external encoded complete state (including force masks)    */
    uint16 intRdyState;     /* copy of internal encoded complete state                            */
    uint32 stClbDisblMsk;   /* buffer for DFC specific disbale mask (application value)           */
    uint dfc_found;
    uint intresult;

    DSMRdy_UpdtCalPt();     /* update pointers to calibration data                                */

    stClbDisblMsk = (uint32)DFC_GetCtlDisableMsk(numDFC);
    
    if ( (DFES_GetOBDRelevance(numDFC) > 0u)
	/* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects */
         && (!SrvB_GetBitU32_B (stClbDisblMsk,DFC_DISBL_MSK_DFC_UNUSED_POS))
	/* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects */
         && ((DFC_GetCtlMSSelect(numDFC) == FALSE)
    /* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects */
             || ((uint)DFC_GetCtlMSECUId(numDFC) == DFC_GetECUId()) )
       )
    {

        groupIdx = 0;
        internMsk = 1;
        externMsk = (uint)(1uL << DSMRDY_BYTEB_RDY_DEST_POS);

        intresult = 0;


        /* to reuse code all differences are gathered here */
        if (Mode == 0u)
        {
#if (DSMRDY_SUPPID41_SY > 0)
           
           /*copy value to local variable to check for the enabled group*/
            extRdyState = DSMRdy_xPId41;
            
            /* Lock for reading and evaluation not required, because the old state is only */
            /* used as a shortcut for calculating the new state. If the old state changes */
            /* during execution of this API, a group which is already set to complete might */
            /* be set to complete once more, which has no negative side effects. */
            intRdyState = DSMRdy_stGrpAct;
#else
            /* dummy values for fast computation */
            extRdyState = 0u;
            intRdyState = 0u;

#endif
        }
        else
        {
            extRdyState = DSMRdy_xPId1;
            
            /* Lock for reading and evaluation not required, because the old state is only */
            /* used as a shortcut for calculating the new state. If the old state changes */
            /* during execution of this API, a group which is already set to ready might */
            /* be set to ready once more, which has no negative side effects. */
            intRdyState = DSMRdy_stGrpRdy;
        }


        while (groupIdx < DSMRDY_NUM_ALL_GRP)
        {
            /* check whether group not set to completed - only then search necessary
               external representation used to check all reasons at once (complete, forced, MIL)
               additionally internal representation checked
               (before start end and in case of strange force masks usefull)               */
            if ((((extRdyState) & externMsk) > 0u) && (((uint)(intRdyState) & internMsk) > 0u))
            {
                /* group not complete => search for DFC in list of current group */
                curDfcIdx = DSMRdy_ctGrpOffs[groupIdx];
                curGrpLim = DSMRdy_ctGrpOffs[(groupIdx + 1u)];

                dfc_found = 0;

                while ((dfc_found == 0u) && (curDfcIdx < curGrpLim))
                {
                    /* no checks whether DFC valid within this ECU
                       assumed, that all request at runtime are valid */
                    if ( (uint) DSMRdy_adAsgnDFC2Grp[curDfcIdx] == numDFC )
                    {
                        dfc_found = 1;
                        /* dfc in group found - calculate additional mask in internal encoding */
                        intresult = intresult | internMsk;
                    }
                    curDfcIdx++;
                }
            }
            /* if new groups are added or the external representation changes
            this part must change ! */
            /* increment all masks and running group index                                            */
            groupIdx++;
            internMsk = internMsk << 1u;
            externMsk = externMsk << 1u;
            if (groupIdx == DSMRDY_BYTECD_SRC_POS)
            {
                externMsk = 1; /* first byte used */
            }
        }

        /* Write to global variables only, if required */
        if (intresult > 0u)
        {
            /* to reuse code conditional writing back of result */
            /* reset bits (groups) with matching DFC            */
            if (Mode == 0u)
            {
#if (DSMRDY_SUPPID41_SY > 0)
                DSM_LCK_START();
                
                /* Lock is required since DSMRdy_stGrpAct is written by         */
                /* this API, Ini process and by cooperative cyclic DSM process. */
                DSMRdy_stGrpAct &= (uint16)~intresult;
                
                DSM_LCK_END();
#endif
            }
            else
            {
                DSM_LCK_START();

                /* Lock is required since DSMRdy_stGrpRdy is written by  */
                /* this API and by cooperative cyclic DSM process.       */
                DSMRdy_stGrpRdy &= (uint16)~intresult;
                
                DSM_LCK_END();
            }
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


#if (DSMRDY_INHP41_SY > 0)
/**
 ***************************************************************************************************
 * Sets the status of the group of the mentioned DFC to disabled for Pid41
 *
 * This function is called by DSMRdy_Scan()-->DSMRdy_Inh41().
 * This function must not be called from ISRs or preemptive tasks.
 *
 * \param        numDFC (DFC ID which characterizes the group)
 * \return       void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMRdy_Disable(uint numDFC)
{
    uint groupIdx;          /* index of current group */
    uint internMsk;         /* bit encoded group id */
    uint externMsk;         /* bit encoded group id */
    uint curDfcIdx;         /* running index of DFC list*/
    uint curGrpLim;         /* running index of DFC list*/
    uint32 extLockState;     /* copy of external encoded complete state (including force masks)    */
    uint16 intLockState;     /* copy of internal encoded complete state */
    uint32 stClbDisblMsk;     /* buffer for DFC specific disbale mask (application value)           */
    uint dfc_found;
    uint intresult;

    DSMRdy_UpdtCalPt();            /* update pointer to calibration                               */

    stClbDisblMsk = (uint32)DFC_GetCtlDisableMsk(numDFC);

    if ( (DFES_GetOBDRelevance(numDFC) > 0u)
	/* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects */
         && (!SrvB_GetBitU32_B (stClbDisblMsk,DFC_DISBL_MSK_DFC_UNUSED_POS))
	/* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects */
         && ((DFC_GetCtlMSSelect(numDFC) == FALSE)
    /* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects */
             || ((uint)DFC_GetCtlMSECUId(numDFC) == DFC_GetECUId()) )
       )
    {

        groupIdx = 0;
        internMsk = 1;
        externMsk = (uint)(1uL << DSMRDY_BYTEB_LOCK_DEST_POS);
        intresult = 0;

        /*copy value to local variable to check for the enabled group*/
        extLockState = DSMRdy_xPId41;
        
        intLockState = DSMRdy_stGrpLock;

        while (groupIdx < DSMRDY_NUM_ALL_GRP)
        {
            /* check whether group not set to lock - only then search necessary
               external representation used to check all reasons at once (locked, EnvDisbl, FIdDisbl)
               additionally internal representation checked
               (before start end and in case of strange force masks usefull)               */
            if ((((extLockState) & externMsk) > 0u) && (((uint)(intLockState) & internMsk) == 0u))
            {
                /* group not locked => search for DFC in list of current group */
                curDfcIdx = DSMRdy_ctGrpOffs[groupIdx];
                curGrpLim = DSMRdy_ctGrpOffs[(groupIdx + 1u)];

                dfc_found = 0;

                while ((dfc_found == 0u) && (curDfcIdx < curGrpLim))
                {
                    /* no checks whether DFC valid within this ECU
                       assumed, that all request at runtime are valid */
                    if ( (uint) DSMRdy_adAsgnDFC2Grp[curDfcIdx] == numDFC )
                    {
                        dfc_found = 1;
                        /* dfc in group found - calculate additional mask in internal encoding */
                        intresult = intresult | internMsk;
                    }
                    curDfcIdx++;
                }
            }
            /* if new groups are added or the external representation changes
            this part must change ! */
            /* increment all masks and running group index                                            */
            groupIdx++;
            internMsk = internMsk << 1u;
            externMsk = externMsk << 1u;
            if (groupIdx == DSMRDY_BYTECD_SRC_POS)
            {
                externMsk = (uint)(1uL << DSMRDY_BYTECD_LOCK_DEST_POS);
            }
        }

        DSMRdy_stGrpLock |= (uint16)intresult;
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/**
 ***************************************************************************************************
 * Sets the status of the group of the mentioned DFC to completed (Pid41 or Readiness)
 *
 * This function is called diagnostic functions directly.
 * This function must not be called from ISRs or preemptive tasks.
 *
 * \param        numDFC (DFC ID which characterizes the group), Mode=0: PID41 else Readiness
 * \return       void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMRdy_SetCmplByDFC(DSM_DFCType DFC_Idx)
{
    uint numDFC;

    numDFC = DFC_Idx.id;
    DSMRdy_Complete(numDFC, 0u);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMRdy_SetRdyByDFC(DSM_DFCType DFC_Idx)
{
    uint numDFC;

    numDFC = DFC_Idx.id;
    DSMRdy_Complete(numDFC, 1u);

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMRdy_SetCmplByDFP(uint numPath)
{
    uint        ctTyp;                  /* counter for type loop                                  */
    uint        numCheck;               /* number of the assigned check                           */


    for(ctTyp = 0; ctTyp < 4u; ctTyp++)  /* scan all assigned checks                              */
    {
        /* get the assigned check number for type */
        numCheck = (uint) DSM_DfpToDFC[(numPath * 4u) + ctTyp];
        if(numCheck > 0u)                /* only if really a check is assigned                    */
        {
            DSMRdy_Complete(numCheck, 0u);  /* PID41 since mode parameter == 0 */
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMRdy_SetRdyByDFP(uint numPath)
{
    uint        ctTyp;                  /* counter for type loop                                  */
    uint        numCheck;               /* number of the assigned check                           */


    for(ctTyp = 0; ctTyp < 4u; ctTyp++)  /* scan all assigned checks                              */
    {
        /* get the assigned check number for type */
        numCheck = (uint) DSM_DfpToDFC[(numPath * 4u) + ctTyp];
        if(numCheck > 0u)                /* only if really a check is assigned                    */
        {
            DSMRdy_Complete(numCheck, 1u);  /* readiness since mode parameter == 1 */
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#endif
/* #if ((DSMRDY_INHP41_SY > 0) || (CMBTYP_SY == CMBTYP_GS)) */
