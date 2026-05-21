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

#ifndef DSMRDY_SUPPID41_SY
    #error >>>> 'DSMRDY_SUPPID41_SY' not defined!
#endif

#ifndef DSMRDY_INHP41_SY
    #error >>>> 'DSMRDY_INHP41_SY' not defined!
#endif

#if (DSMRDY_INHP41_SY > 0) && (DSMRDY_SUPPID41_SY == 0)
    #error >>>> 'DSMRDY_INHP41_SY' > 0 with 'DSMRDY_SUPPID41_SY' == 0!
#endif



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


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

/* simulation of output messages */
__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
uint16  DSMRdy_stGrpRdyScan;
uint16  DSMRdy_stGrpRdyDFES;
uint16  DSMRdy_stGrpSup;
#if (DSMRDY_SUPPID41_SY > 0)
uint16  DSMRdy_stGrpAct;
uint16  DSMRdy_stGrpLock;
#endif
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END


__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
/* communication variable to organize last complete scan in afterrun
   implements with condition (DSM_stPostDrive == DSM_PSTDRV_END_DSMRDY) a kind of handshake */
static bool   dsmrdy_done;         /* scan finished            */
static bool   dsmrdy_scanReset;    /* reset scan results because of ReInit / ClearProc */
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END


__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
  uint32  DSMRdy_xObs;/*Readiness status for DSMRdyObs function */

/* Force Masks variables for DSMRdy Calculation
 *  Constants / Defines can not be used since single bit changes may be
 *  required during runtime in init task.
 */

/* internal force masks according ISO / SAE */
  uint32 DSMRdy_Pid01_Clr_Msk_u32;
  uint32 DSMRdy_Pid01_Set_Msk_u32;
  uint32 DSMRdy_Pid41_Clr_Msk_u32;
  uint32 DSMRdy_Pid41_Set_Msk_u32;

/* restrict calibration force masks */
  uint32 DSMRdy_Pid01_Clb_Msk_u32;
  uint32 DSMRdy_Pid41_Clb_Msk_u32;

__PRAGMA_USE__dsm__1_5ms__RAM__x32__END


/**
 ***************************************************************************************************
 * Scanns the DFC assigned by calibration to readiness and generates the readiness status.
 *
 * This function is called by the background process. During each call one DFC assigned by the
 * calibration is processed. If all calibration parameters are scanned, the output messages are
 * generated.
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMRdy_ScanProc(void)
{
    uint32 stBuf;           /* local buffer for assembling the status                             */
    uint   i;               /* loop index                                                         */
    uint   idxGrp;          /* work with local index copy to make code more efficient             */
    uint   firstIdxDFC;     /* first DFC of group                                                 */
    uint   lastIdxDFC;      /* last DFC of group                                                  */
    uint   idxDFC;          /* loop variable                                                      */
    /* temporary buffer for scanning results */
    uint16 stGrpRdyScan;    /* Readyness status for all groups from StatusRdy flag scanning       */
    uint16 stGrpRdyDFES;    /* Readyness status for all groups from DFES scanning                 */
#if (DSMRDY_SUPPID41_SY > 0)
    uint16 stGrpAct;        /* Test status of actual cycle for all groups from TST scanning       */
    uint16 stGrpLock;       /* Lock status for all groups                                         */
#endif


    /* stop scan process during DSM system state transition {clear, reInit} */
    if (DSMAUX_stTranGlbJob == DSM_TRAN_IDLE)
    {
        /* update pointer to calibration */
        DSMRdy_UpdtCalPt();

#if ((DSMRDY_SUPPID41_SY > 0) && (DSMRDY_INHP41_SY > 0))
        /* calculate disable state based on inhibit information (if configured) */
        DSMRdy_Inh41();
#endif

        /* init scanning cycle */
        stGrpRdyScan = 0u;
        stGrpRdyDFES = 0u;
#if (DSMRDY_SUPPID41_SY > 0)
        stGrpAct     = 0u;
        stGrpLock    = 0u;
#endif

        for (idxGrp = 0; idxGrp < DSMRDY_NUM_ALL_GRP; idxGrp ++)
        {

#if (DSMRDY_SUPPID41_SY > 0)
            uint wholeGrpStFinal;   /* accumulated final flags of all DFC in group,
                                     * i.e. set to TRUE if at least one Final is set */
            uint wholeGrpStEmpty;   /* Status "No PID$41 relevant DFCs in group"
                                     * i.e. set to TRUE if no OBD relevant DFCs are in group */
            uint err_grp;           /* accumulated mode07 vis. of all DFC in group
                                     * i.e. set to TRUE if at least one mode7 vis. DFC
                                     * is detected this ign cycle */
#endif

#if (DSM_CONF_SUP_DSMRDY_CT > 0)
            /* reset counter measurement points */
            DSMRdy_Ct[(DSMRDY_MP_OFFSET_RDY + idxGrp)]   =  0;
  #if (DSMRDY_SUPPID41_SY > 0)
            DSMRdy_Ct[(DSMRDY_MP_OFFSET_ACT + idxGrp)]   =  0;
            DSMRdy_Ct[(DSMRDY_MP_OFFSET_LOCK + idxGrp)]  =  0;
  #endif
#endif

            /* MISRA RULE 21.1 VIOLATION: none of the parameters is signed  */
            if(SrvB_GetBitU16_B(DSMRdy_stGrpSup, idxGrp))
            {
                firstIdxDFC = DSMRdy_ctGrpOffs[idxGrp];
                lastIdxDFC  = DSMRdy_ctGrpOffs[(idxGrp + 1u)];

#if (DSMRDY_SUPPID41_SY > 0)
                wholeGrpStFinal = 0;
                wholeGrpStEmpty = 1;
                err_grp = 0u;
#endif

                for (idxDFC = firstIdxDFC; idxDFC < lastIdxDFC; idxDFC++)
                {
                    uint numDFC;

                    /* Get the DFC to process and check whether it is a valid path */
                    /* and DFC is relevant to current ECU type                     */
                    numDFC = DSMRdy_adAsgnDFC2Grp[idxDFC];


                    
                    if( (numDFC > DFC_UNUSED)
                       &&((uint16)numDFC < DSM_ctCfgDFCMax)
                       /* support variant coding via class */
                       /* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects */
                       &&(DFES_GetOBDRelevance(numDFC) > 0u)
                       /* no static disable */
					   /* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects */
                       &&(!SrvB_GetBitU32_B(((uint32)DFC_GetCtlDisableMsk(numDFC)),DFC_DISBL_MSK_DFC_UNUSED_POS))
                       /* DFC independent from ECU Id or current ECU Id selected */
					   /* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects */
                       &&(   (DFC_GetCtlMSSelect(numDFC) == FALSE)
                       /* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects */
                          || ((uint)DFC_GetCtlMSECUId(numDFC) == DFC_GetECUId()) )
                      )
                    {
                        uint stDFC;
                        uint stMem;
#if (DSMRDY_SUPPID41_SY > 0)                                                
                        uint stFinal;
                        uint service07; /* dfc is service07 visible */
#endif                      
                        uint service03; /* dfc is service03 visible */

                        DSM_LCK_START();
                        /* take a consistent dfc snapshot
                         * "read final before tested" is a necessary protocol
                         * because ASW has 2 different APIs
                         * (stDFC + stFinal) read requires lock for consistency in case of clear/reInit */
#if (DSMRDY_SUPPID41_SY > 0)                         
                        stFinal = DFC_GetStFinal(numDFC);
#endif                      
                        /* (stDFC + stMem) consistency is required for stRdy calculation */
                        stDFC   = DFC_st[numDFC];
                        stMem   = DFC_GetStMem(numDFC);
                        DSM_LCK_END();
#if (DSMRDY_SUPPID41_SY > 0)
                        service07 = 0u;
#endif                      
                        service03 = 0u;

                        if(stMem > 0u)
                        {
                            uint  idxFES;

                            /* DFC has assigned fcm entry, get the output state */
                            /* Access to global DFES variable ok, because       */
                            /* DSMRdy_ScanProc is a cooperative process         */
                            idxFES = DFES_ConvChkNum2Idx(numDFC);

                            /* Due to divided parts in DFES handling, MEM bit of DFC can be set already */
                            /* but DFES line of the DFC is not yet initialized. Thus it might happen    */
                            /* that DFES_ConvChkNum2Idx() returns IDX_NOT_VALID.                        */
                            if (idxFES != IDX_NOT_VALID)
                            {
                                uint8 stEntry;

                                /* Access to global DFES variable ok, because       */
                                /* DSMRdy_ScanProc is a cooperative process         */
                                stEntry = SrvB_GetBitFieldU8(DFES_stEntry[idxFES]
                                                          ,DFES_ST_ENTRY_POS
                                                          ,DFES_ST_ENTRY_LEN);

                                if (stEntry > DFES_ST_ENTRY_PRIV_ALLOC_FRZ)
                                {
#if (DSMRDY_SUPPID41_SY > 0)
                                    /* Access to global DFES variable ok, because       */
                                    /* DSMRdy_ScanProc is a cooperative process         */
                                    service07 = DFES_IsVisible(idxFES,DFES_VIS_CLS_OBD,
                                                               DFES_VIS_ST_SERVICE07,DFES_VIS_FLT_NO);
#endif
                                    /* Access to global DFES variable ok, because       */
                                    /* DSMRdy_ScanProc is a cooperative process         */
                                    service03 = DFES_IsVisible(idxFES,DFES_VIS_CLS_OBD,
                                                               DFES_VIS_ST_SERVICE03,DFES_VIS_FLT_NO);
                                }

                                /* set stRdy if DFC has passed since clear and */
                                /* entry state lower than OBD pending          */
                                if(   ((stDFC & DSM_ST_CHECK_INT_TSC_MSK) > 0u)
                                    /* legal state not reached */
                                    && (stEntry < DFES_ST_ENTRY_LEG_PEN)
                                    /* stRdy is not yet set */
                                    && (DFC_GetStRdy(numDFC) == 0u)
                                   )
                                {
                                    /* set PID01 readiness for dfc */

                                    /* This bit can be written here in original without checking if */
                                    /* the TSC bit is still set in the original as it was when we   */
                                    /* took the copy some lines ago. The reason is, that TSC can    */
                                    /* only be reset by an fcm-clear. Fcm-clear will happen in      */
                                    /* cooperative task (as this code). However                     */
                                    /* this part of code is only executed if there is no running    */
                                    /* transition job. (DSMAUX_stTranGlbJob == DSM_TRAN_IDLE)        */

                                    /* Even if this write action is setting a bit in a bit array,   */
                                    /* this does not need to be done under lock, since this piece   */
                                    /* of code is the only actor writing to the bit.                */

                                    DFC_setStRdy(numDFC);
                                }
                            }
                        }
                        else
                        {
                            if ((stDFC & DSM_ST_CHECK_INT_TSC_MSK) > 0u)
                            {
                                /* set PID01 readiness for dfc */

                                /* This bit can be written here in original without checking if */
                                /* the TSC bit is still set in the original as it was when we   */
                                /* took the copy some lines ago. The reason is, that TSC can    */
                                /* only be reset by an fcm-clear. Fcm-clear will happen in      */
                                /* cooperative task (as this code). However                     */
                                /* this part of code is only executed if there is no running    */
                                /* transition job. (DSMAUX_stTranGlbJob == DSM_TRAN_IDLE)        */

                                /* Even if this write action is setting a bit in a bit array,   */
                                /* this does not need to be done under lock, since this piece   */
                                /* of code is the only actor writing to the bit.                */

                                DFC_setStRdy(numDFC);
                            }
                        }

                        /**************************************************************************/
                        /* Evaluate Readiness based on Rdy bit                                    */
                        /**************************************************************************/
                        if(DFC_GetStRdy(numDFC) > 0u)
                        {
#if DSM_CONF_SUP_DSMRDY_CT > 0
                            /* Test already finished, only counter must be incremented */
                            DSMRdy_Ct[(DSMRDY_MP_OFFSET_RDY + idxGrp)] += 1u;
#endif
                        }
                        else
                        {
                            /* Test not finished, set the assigned bit */
                            SrvB_SetBitU16(&stGrpRdyScan, idxGrp);
#if DSM_CONF_SUP_DSMRDY_XWHY > 0
                            /* only if Ready not already reached */
                            /* Lock is not required here, since result will only be used for */
                            /* measurement point. If group was set ready by API in the meanwhile */
                            /* update in measurement point will happen during next run of ScanProc */
                            /* MISRA RULE 21.1 VIOLATION: none of the parameters is signed  */
                            if(SrvB_GetBitU16_B(DSMRdy_stGrpRdy, idxGrp))
                            {
                                /* set reason measurement point */
                                DSMRDY_xWhySetRdy(idxGrp, (uint16)numDFC);
                            }
#endif
                        }

                        /**************************************************************************/
                        /* Evaluate Readiness based on DFES entry                                 */
                        /**************************************************************************/

                        /* compare output state with Mode 3 (MIL requested?) */
                        if(service03 > 0u )
                        {
                            /* set the the assigned group to ready */
                            SrvB_SetBitU16(&stGrpRdyDFES, idxGrp);
                        }


#if (DSMRDY_SUPPID41_SY > 0)

                        /******************************************************************************/
                        /* Evaluate the current cycle state (tested this driving cycle)               */
                        /******************************************************************************/
                        if((stDFC & DSM_ST_CHECK_INT_TST_MSK) > 0u)
                        {
  #if DSM_CONF_SUP_DSMRDY_CT > 0
                            /* Test already finished, only counter must be incremented */
                            DSMRdy_Ct[(DSMRDY_MP_OFFSET_ACT + idxGrp)] += 1u;
  #endif
                            /**************************************************************************/
                            /* any fault of this group tester visible?(and faulty this driving cycle) */
                            /**************************************************************************/
                            if ((service07 > 0u)
                                    && ((stDFC & DSM_ST_CHECK_INT_LDF_MSK) > 0u))
                            {
                                /* set if faulty tested during this driving cycle and tester visible */
                                err_grp = 1u;
                            }
                        }
                        else
                        {
                            /* Test not finished, set the assigned bit */
                            SrvB_SetBitU16(&stGrpAct, idxGrp);

  #if DSM_CONF_SUP_DSMRDY_XWHY > 0
                            /* set reason measurement point */
                            DSMRDY_xWhySetAct(idxGrp, (uint16)numDFC);
  #endif
                        }

                        /******************************************************************************/
                        /* Evaluate lock status (disable/final)                                       */
                        /******************************************************************************/

                        /* accumulated final flags of all DFCs of group  ) */
                        wholeGrpStFinal = (((wholeGrpStFinal > 0u) || (stFinal > 0u)) ? 1u : 0u);

                        /* PID$41 relevant DFC found, reset Status "No PID$41 relevant DFCs in group" */
                        wholeGrpStEmpty = 0;

                        /* Single DFC caused lock condition */
                        if ((stFinal > 0u) && ((stDFC & DSM_ST_CHECK_INT_TST_MSK) == 0u) )
                        {
  #if DSM_CONF_SUP_DSMRDY_CT > 0
                            /* Test locked, count it and set the assigned status bit */
                            DSMRdy_Ct[(DSMRDY_MP_OFFSET_LOCK + idxGrp)]  += 1u;
  #endif
                            /* Disable of group (lock) because at least one DFC is final but not tested */
                            SrvB_SetBitU16(&stGrpLock, idxGrp);
  #if DSM_CONF_SUP_DSMRDY_XWHY > 0
                            /* set reason measurement point */
                            DSMRDY_xWhySetLock(idxGrp, (uint16)numDFC);
  #endif
                        }
#endif /* #if (DSMRDY_SUPPID41_SY > 0)*/
                    }  /* end of if valid path */
                } /* end of for all DFCs of Readiness Group */

                /**************************************************************************************/
                /* finish group calculation                                                           */
                /**************************************************************************************/

#if (DSMRDY_SUPPID41_SY > 0)
                /* Accumulated lock condition */
                if (   ((SrvB_GetBitU16_B(stGrpAct, idxGrp) == FALSE) && (wholeGrpStFinal > 0u))
                    || (wholeGrpStEmpty > 0u)
                   )
                {
                    /* Disable of group (stGrpLock) because
                       all DFC are tested (stGrpAct) and at least one is final (wholeGrpStFinal)
                       OR
                       empty group */
                    SrvB_SetBitU16(&stGrpLock, idxGrp);
                }

  #if DSMRDY_FIDINH_SUP > 0
                /* Calculation of Group enable status from FId inhibit condition */
                DSMRdy_stFIdDisbl |= DSMRdy_FIdPID41Disbl(idxGrp);
  #endif

  #if DSMRDY_ENVCOND_SUP > 0
                /* Calculation of Group enable status from global enable condition */
                DSMRdy_stEnvDisbl |= DSMRdy_EnvPID41Disbl(idxGrp);
  #endif

                /* set immediately complete (i.e. clear Act flag) if one or */
                /* more tester visible errors found in current group        */
                if (err_grp > 0u)
                {
                    SrvB_ClrBitU16(&stGrpAct, (uint32)idxGrp);
                }
#endif
            }
        }

        /******************************************************************************************/
        /* process the final results                                                              */
        /******************************************************************************************/

        if (dsmrdy_scanReset == FALSE)
        {
            /* copy the temporary results */
            DSMRdy_stGrpRdyScan   =  stGrpRdyScan ;
            DSMRdy_stGrpRdyDFES   =  ~(stGrpRdyDFES) ;

    #if (DSMRDY_SUPPID41_SY > 0)
            /* DSMRdy_stGrpAct state variable storing the completed information;"0" must be dominant  */
            /* Lock is required since DSMRdy_stGrpAct is written also by API and Ini process          */
            DSM_LCK_START();
            DSMRdy_stGrpAct =  stGrpAct & DSMRdy_stGrpAct;
            DSM_LCK_END();

            /* DSMRdy_stGrpLock also modified in DSMRdy_Disable()*/
            DSMRdy_stGrpLock |=  stGrpLock;
    #endif
        }
        else
        {
            /* ignore temporary results reset calculation */
            DSMRdy_stGrpRdyScan     = 0xFFFFu;
            DSMRdy_stGrpRdyDFES     = 0xFFFFu;
    #if (DSMRDY_SUPPID41_SY > 0)
            /* init all existing group bits to 1      */
            /* Lock is required since DSMRdy_stGrpAct */
            /* is written also by API and Ini process */
            DSM_LCK_START();
            DSMRdy_stGrpAct  = ((uint16)(1uL << ((uint16)DSMRDY_NUM_ALL_GRP+1u))) - 1u;
            DSM_LCK_END();

            /* reset because also modified by DSMRdy_Disable() */
            DSMRdy_stGrpLock = 0;
     #if ((DSMRDY_FIDINH_SUP > 0) || (DSMRDY_ENVCOND_SUP > 0))
            DSMRdy_stFIdDisbl =  0;
            DSMRdy_stEnvDisbl =  0;
     #endif
            /* reset the lock information in DSMRdy_xPId41 with support information */
            /* Lock act cycle bits Byte B */
            /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
            SrvB_SetBitField(DSMRdy_xPId41
                           , DSMRDY_BYTEB_LOCK_DEST_POS
                           , DSMRDY_BYTEB_SRC_LEN
                           , SrvB_GetBitFieldU16(DSMRdy_stGrpSup
                                            , DSMRDY_BYTEB_SRC_POS
                                            , DSMRDY_BYTEB_SRC_LEN));

            /* Lock act. cycle bits Byte D */
            /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
            SrvB_SetBitField(DSMRdy_xPId41
                           , DSMRDY_BYTECD_LOCK_DEST_POS
                           , DSMRDY_BYTECD_SRC_LEN
                           , SrvB_GetBitFieldU16(DSMRdy_stGrpSup
                                            , DSMRDY_BYTECD_SRC_POS
                                            , DSMRDY_BYTECD_SRC_LEN));
                                                    
    #endif
            dsmrdy_scanReset = FALSE;
        }

        /* finalize ready bit information by merge of DFES scan, DFC scan, and old status         */
        /* Writing under lock is required here, since DSMRdy_stGrpRdy is also written by API      */
        DSM_LCK_START();
        DSMRdy_stGrpRdy = DSMRdy_stGrpRdy & DSMRdy_stGrpRdyScan & DSMRdy_stGrpRdyDFES;
        DSM_LCK_END();

        /*******************************/
        /* PID1                        */
        /* Byte A  */

        /* init PId value with number of faults visible in Mode 3 */
        stBuf = (uint32)DFES_ctOBD << DSMRDY_BYTEA_DEST_POS;

        if(DFES_ctMIL > 0u)
        {
            stBuf |= (uint32)DSMRDY_BYTEA_RDY_MIL_MSK;
        }

        /* copy bits */
        /* supported bits Byte B */
        /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
        SrvB_SetBitField(stBuf                                   /* target variable         */
                       , DSMRDY_BYTEB_SUP_DEST_POS                     /* destination position    */
                       , DSMRDY_BYTEB_SRC_LEN                          /* field length            */
                       , SrvB_GetBitFieldU16(DSMRdy_stGrpSup              /* source variable         */
                                        , DSMRDY_BYTEB_SRC_POS         /* source positions        */
                                        , DSMRDY_BYTEB_SRC_LEN));      /* source length           */

        /* supported bits Byte C */
        /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
        SrvB_SetBitField(stBuf
                       , DSMRDY_BYTECD_SUP_DEST_POS
                       , DSMRDY_BYTECD_SRC_LEN
                       , SrvB_GetBitFieldU16(DSMRdy_stGrpSup
                                        , DSMRDY_BYTECD_SRC_POS
                                        , DSMRDY_BYTECD_SRC_LEN));

        /* Ready bits Byte B */
        /* Lock for DSMRdy_stGrpRdy not required. API might change a single bit */
        /* but from this process's view, this is an atomic operation. So the    */
        /* bit is either set or not set.                                        */
        /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
        SrvB_SetBitField(stBuf
                       , DSMRDY_BYTEB_RDY_DEST_POS
                       , DSMRDY_BYTEB_SRC_LEN
                       , SrvB_GetBitFieldU16(DSMRdy_stGrpRdy
                                        , DSMRDY_BYTEB_SRC_POS
                                        , DSMRDY_BYTEB_SRC_LEN));

        /* Ready bits Byte D */
        /* Lock for DSMRdy_stGrpRdy not required. API might change a single bit */
        /* but from this process's view, this is an atomic operation. So the    */
        /* bit is either set or not set.                                        */
        /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
        SrvB_SetBitField(stBuf
                       , DSMRDY_BYTECD_RDY_DEST_POS
                       , DSMRDY_BYTECD_SRC_LEN
                       , SrvB_GetBitFieldU16(DSMRdy_stGrpRdy
                                        , DSMRDY_BYTECD_SRC_POS
                                        , DSMRDY_BYTECD_SRC_LEN));

        /* handle calibratible force low and force high mask */
        stBuf = (stBuf  &   (DSMRdy_adAuxCalPar->ClrMsk | (uint32)~DSMRdy_Pid01_Clb_Msk_u32))
                        |   (DSMRdy_adAuxCalPar->SetMsk & DSMRdy_Pid01_Clb_Msk_u32);

        /* handle internal force low and force high mask */
        stBuf = (stBuf  &   (DSMRdy_Pid01_Clr_Msk_u32))
                        |   (DSMRdy_Pid01_Set_Msk_u32);


        /* copy to output variable */
        DSMRdy_xPId1 = stBuf;

        /*For DSMRdyObs functionality*/
        DSMRdy_xObs = stBuf;

    #if (DSMRDY_SUPPID41_SY > 0)
        /*******************************/
        /* PID41                       */

        /* init PId value */
        stBuf = 0u;



    #if ((DSMRDY_FIDINH_SUP > 0) || (DSMRDY_ENVCOND_SUP > 0))

        /* Lock act cycle bits Byte B */
        /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
        SrvB_SetBitField(stBuf
                       , DSMRDY_BYTEB_LOCK_DEST_POS
                       , DSMRDY_BYTEB_SRC_LEN
                       , SrvB_GetBitFieldU16(((uint16)~(DSMRdy_stGrpLock | DSMRdy_stFIdDisbl |
                                                     DSMRdy_stEnvDisbl) & DSMRdy_stGrpSup)
                                        , DSMRDY_BYTEB_SRC_POS
                                        , DSMRDY_BYTEB_SRC_LEN));

        /* Lock act. cycle bits Byte D */
        /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
        SrvB_SetBitField(stBuf
                       , DSMRDY_BYTECD_LOCK_DEST_POS
                       , DSMRDY_BYTECD_SRC_LEN
                       , SrvB_GetBitFieldU16(((uint16)~(DSMRdy_stGrpLock | DSMRdy_stFIdDisbl |
                                                     DSMRdy_stEnvDisbl) & DSMRdy_stGrpSup)
                                        , DSMRDY_BYTECD_SRC_POS
                                        , DSMRDY_BYTECD_SRC_LEN));

    #else

        /* Lock act cycle bits Byte B */
        /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
        SrvB_SetBitField(stBuf
                       , DSMRDY_BYTEB_LOCK_DEST_POS
                       , DSMRDY_BYTEB_SRC_LEN
                       , SrvB_GetBitFieldU16(((uint16)~(DSMRdy_stGrpLock) & DSMRdy_stGrpSup)
                                        , DSMRDY_BYTEB_SRC_POS
                                        , DSMRDY_BYTEB_SRC_LEN));

        /* Lock act. cycle bits Byte D */
        /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
        SrvB_SetBitField(stBuf
                       , DSMRDY_BYTECD_LOCK_DEST_POS
                       , DSMRDY_BYTECD_SRC_LEN
                       , SrvB_GetBitFieldU16(((uint16)~DSMRdy_stGrpLock & DSMRdy_stGrpSup)
                                        , DSMRDY_BYTECD_SRC_POS
                                        , DSMRDY_BYTECD_SRC_LEN));

    #endif

        /* Complete act cycle bits Byte B */
        /* Lock for DSMRdy_stGrpAct not required. API might change a single bit */
        /* but from this process's view, this is an atomic operation. So the    */
        /* bit is either set or not set.                                        */
        /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
        SrvB_SetBitField(stBuf
                       , DSMRDY_BYTEB_COMPL_DEST_POS
                       , DSMRDY_BYTEB_SRC_LEN
                       , SrvB_GetBitFieldU16(DSMRdy_stGrpAct
                                        , DSMRDY_BYTEB_SRC_POS
                                        , DSMRDY_BYTEB_SRC_LEN));

        /* Complete act. cycle bits Byte C */
        /* Lock for DSMRdy_stGrpAct not required. API might change a single bit */
        /* but from this process's view, this is an atomic operation. So the    */
        /* bit is either set or not set.                                        */
        /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
        SrvB_SetBitField(stBuf
                       , DSMRDY_BYTECD_COMPL_DEST_POS
                       , DSMRDY_BYTECD_SRC_LEN
                       , SrvB_GetBitFieldU16(DSMRdy_stGrpAct
                                        , DSMRDY_BYTECD_SRC_POS
                                        , DSMRDY_BYTECD_SRC_LEN));

        /* handle calibratible force low and force high mask */
        stBuf = (stBuf  &   (DSMRdy_adAuxCalPar->Clr41Msk | (uint32)~DSMRdy_Pid41_Clb_Msk_u32))
                        |   (DSMRdy_adAuxCalPar->Set41Msk & DSMRdy_Pid41_Clb_Msk_u32);

        /* handle internal force low and force high mask */
        stBuf = (stBuf  &   (DSMRdy_Pid41_Clr_Msk_u32))
                        |   (DSMRdy_Pid41_Set_Msk_u32);

        /* copy to output variable */
        DSMRdy_xPId41 = stBuf;
        

    #endif /* #if (DSMRDY_SUPPID41_SY > 0) */


        /******************************************************************************************/
        /* copy measurement points from temporary results and reset temporary results             */
        /* reset xWhy if reason is no more present                                                */
        /******************************************************************************************/

        /* Loop for all readiness groups */
        for(i = 0; i < DSMRDY_NUM_ALL_GRP; i++)
        {
    #if DSM_CONF_SUP_DSMRDY_XWHY > 0
            /* MISRA RULE 21.1 VIOLATION: none of the parameters is signed  */
            /* if no lock check assigned reset xWhy lock */
     #if (DSMRDY_SUPPID41_SY > 0)
            if(SrvB_GetBitU16_B(DSMRdy_stGrpLock, i) == FALSE)
            {
                DSMRDY_xWhySetLock(i, DFC_UNUSED);
            }
     #endif
            /* if all DFC of group are ready */
            /* Lock is not required here, since result will only be used for       */
            /* measurement point. If group was set ready by API in the meanwhile   */
            /* update in measurement point will happen during next run of ScanProc */
            /* MISRA RULE 21.1 VIOLATION: none of the parameters is signed         */
            if(SrvB_GetBitU16_B(DSMRdy_stGrpRdy, i) == FALSE)
            {
                DSMRDY_xWhySetRdy(i, DFC_UNUSED);
            }

     #if (DSMRDY_SUPPID41_SY > 0)
            /* if all DFC of group are complete this cycle */
            /* Lock is not required here, since result will only be used for         */
            /* measurement point. If group was set completed by API in the meanwhile */
            /* update in measurement point will happen during next run of ScanProc   */
            /* MISRA RULE 21.1 VIOLATION: none of the parameters is signed           */
            if(SrvB_GetBitU16_B(DSMRdy_stGrpAct, i) == FALSE)
            {
                DSMRDY_xWhySetAct(i, DFC_UNUSED);
            }
     #endif
    #endif
        }

        if ( (DSM_stPostDrive == DSM_PSTDRV_END_DSMRDY) )
        {
            dsmrdy_done = TRUE;   /* result stored - state DSM_PSTDRV_END_DSMRDY in afterrun finished  */
        }

    }/* (DSMAUX_stTranGlbJob == DSM_TRAN_IDLE) */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 *
 * uint DSMRDY_GetScanState(void)
 *
 * This function returns the evaluation status of the READY scan for the postdrive handling.
 * As soon as all Ready relevant DFCs (PID01, PID41) are scanned the function return true.
 *
 * \param           void
 * \return          TRUE: scan process finished, FALSE: further postdrive delay required
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSMRDY_GetScanState(void)
{
    return((dsmrdy_done) ? 1u : 0u);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Reset the readiness status if called.
 *
 * This function will be called by the DSM Clear Task. It resets the non volatile ram  with the
 * readiness status and sets the scanning parameters to initialize a new cycle next time.
 * The Tst and TSC Flags must be reset by DFES clear depending on the clear type.
 *
 * \param       -
 * \return      -
 * \retval      -
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMRdy_ClearProc(void)
{
    dsmrdy_scanReset = TRUE; /* do reset in DSMRdy_ScanProc */
    dsmrdy_done = FALSE;

    DSMRdy_InitGrpSupport();

    /* reset non volatile readiness buffer */
    /* Lock is required here, since this variable is also written in API */
    DSM_LCK_START();
    DSMRdy_stGrpRdy = 0xFFFFu;
    DSM_LCK_END();

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Reset the readiness computation status if called.
 *
 * This function will be called by the DSM ReInit process.
 * It resets all internal states (without resetting non volatil e data).
 *
 * \param       -
 * \return      -
 * \retval      -
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMRdy_ReInit(void)
{
    dsmrdy_scanReset = TRUE; /* do reset in DSMRdy_ScanProc */
    dsmrdy_done = FALSE;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Group readiness lock calculated based on FId inhibit array
 *
 * This function is called by DSMRdy_ScanProc. This function computes the Group lock status
 * from the FId inhibit status of various FIds configured in the FID Inhibit array
 *
 *
 * \param       Group index
 * \return      Disable status of groups based on inhibit status of configured FIds
 * \retval      -
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#if (DSMRDY_SUPPID41_SY > 0) && (DSMRDY_FIDINH_SUP > 0)

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 DSMRdy_FIdPID41Disbl(uint idxFIdInh)
{
    const uint16 *DSMRdy_FIdptr;
    uint16        ctFId;            /* loop counter for FId array */
    DSM_FIdType   numFId;

    /* MISRA RULE 45 VIOLATION:     Calibration parameters can be only structure to have each
                                parameter with separate name. For processing an array is
                                necessary. For this reason this cast is necessary       */
    DSMRdy_FIdptr = (const uint16  *)&DSMRdy_FIdInh;

    DSMRdy_FIdptr += DSMRdy_FIdInhOffs[idxFIdInh];

    for(ctFId=DSMRdy_FIdInhOffs[idxFIdInh]; ctFId<DSMRdy_FIdInhOffs[idxFIdInh+1]; ctFId++)
    {
        numFId.id = *DSMRdy_FIdptr;
        DSMRdy_FIdptr++;
        if ((numFId.id > DSMRDY_FID_UNUSED) && (!DSM_GetDscPermission(numFId)))
        {
            /* By calibration switch 1 the legacy behaviour can be obtained (i.e. only condition "FId inhibited");
               By calibration switch 0 the condition "tester visibility of inhibit reason" is additionally considered */
            /* MISRA RULE 12.6 VIOLATION: Right hand operand has no side-effects */
            if ((DSMRdy_swtFIdPID41Disbl_C) || (DINH_GetFIdSrv7Visibility(numFId.id)))
            {
                DSMRdy_stFIdDisbl |= (uint16)(DSMRDY_PID41_FIDENV_MSK << idxFIdInh);

                #if DSM_CONF_SUP_DSMRDY_XWHY > 0
                /* Update Why condition here */
                DSMRdy_WhyFIdInh[idxFIdInh] = numFId.id;
                #endif

            }
        }
    }
    return (DSMRdy_stFIdDisbl);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/**
 ***************************************************************************************************
 * Group readiness lock calculated based on Global environment condition
 *
 * This function is called by DSMRdy_ScanProc. This function computes the Group lock status
 * from the environment conditions
 *
 *
 * \param       Group index
 * \return      Disable status of groups based on environment condition
 * \retval      -
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#if (DSMRDY_SUPPID41_SY > 0) && (DSMRDY_ENVCOND_SUP > 0)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 DSMRdy_EnvPID41Disbl(uint idxEnvCond)
{
    const sint32 * DSMRdy_EnvValptr;
    const uint16 * DSMRdy_EnvSigptr;
    const uint8  * DSMRdy_EnvOprptr;

    sint32 intSigVal;           /* Local variable to hold internal signal value */
    sint32 cmpVal ;             /* Local variable to hold comparision value     */
    uint16 ctEnv;               /* Loop counter for Environment array           */
    Signals_Num_t intSigNum;    /* Internal signal number                       */
    uint8  oprTyp;              /* Local variable to hold operator type         */


    /* for DAMOS a structure is generated which must be casted into a uint16 pointer type this
       will generate a MISRA warning 45 */
    /* MISRA RULE 45 VIOLATION:     Calibration parameters can be only structure to have each
                                    parameter with separate name. For processing an array is
                                    necessary. For this reason this cast is necessary       */
    DSMRdy_EnvSigptr = (const uint16 *)&DSMRdy_EnvCondSig;
    /* MISRA RULE 45 VIOLATION:     Calibration parameters can be only structure to have each
                                    parameter with separate name. For processing an array is
                                    necessary. For this reason this cast is necessary       */
    DSMRdy_EnvOprptr = (const uint8  *)&DSMRdy_EnvCondOpr;
    /* MISRA RULE 45 VIOLATION:     Calibration parameters can be only structure to have each
                                    parameter with separate name. For processing an array is
                                    necessary. For this reason this cast is necessary       */
    DSMRdy_EnvValptr = (const sint32 *)&DSMRdy_EnvCondVal;

    DSMRdy_EnvSigptr += DSMRdy_EnvCondOffs[idxEnvCond];
    DSMRdy_EnvOprptr += DSMRdy_EnvCondOffs[idxEnvCond];
    DSMRdy_EnvValptr += DSMRdy_EnvCondOffs[idxEnvCond];

    for (ctEnv=DSMRdy_EnvCondOffs[idxEnvCond]; ctEnv<DSMRdy_EnvCondOffs[idxEnvCond+1]; ctEnv++ )
    {

        intSigNum = *DSMRdy_EnvSigptr;   /* Get internal signal number          */
        DSMRdy_EnvSigptr++;              /* Increment to get next signal number */

        oprTyp    = *DSMRdy_EnvOprptr;   /* Get operator type */
        DSMRdy_EnvOprptr++;              /* Increment to get next operator type */

        cmpVal    = *DSMRdy_EnvValptr;   /* Get comparision value */
        DSMRdy_EnvValptr++;              /* Increment to get next comparision value */

        if (intSigNum != DSMRDY_PID41_SIGNAL_UNUSED)
        {
            intSigVal = Signals_GetInt(intSigNum);           /* Get internal value of the signal */

            switch (oprTyp)
            {
                case 0:
                {
                    /* Greater than */
                    if (intSigVal > cmpVal)
                    {
                        DSMRdy_stEnvDisbl |= (uint16)(DSMRDY_PID41_FIDENV_MSK << idxEnvCond);
                        #if DSM_CONF_SUP_DSMRDY_XWHY > 0
                        DSMRdy_WhyEnvCond[idxEnvCond] = intSigNum;
                        #endif
                    }
                    break;
                }

                case 1:
                {
                    /* Less than */
                    if (intSigVal < cmpVal)
                    {
                        DSMRdy_stEnvDisbl |= (uint16)(DSMRDY_PID41_FIDENV_MSK << idxEnvCond);
                        #if DSM_CONF_SUP_DSMRDY_XWHY > 0
                        DSMRdy_WhyEnvCond[idxEnvCond] = intSigNum;
                        #endif
                    }
                    break;
                }
                case 2:
                {
                    /* Equal to */
                    if (intSigVal == cmpVal)
                    {
                        DSMRdy_stEnvDisbl |= (uint16)(DSMRDY_PID41_FIDENV_MSK << idxEnvCond);
                        #if DSM_CONF_SUP_DSMRDY_XWHY > 0
                        DSMRdy_WhyEnvCond[idxEnvCond] = intSigNum;
                        #endif
                    }
                    break;
                }
                case 3:
                {
                    /* Not equal to */
                    if (intSigVal != cmpVal)
                    {
                        DSMRdy_stEnvDisbl |= (uint16)(DSMRDY_PID41_FIDENV_MSK << idxEnvCond);
                        #if DSM_CONF_SUP_DSMRDY_XWHY > 0
                        DSMRdy_WhyEnvCond[idxEnvCond] = intSigNum;
                        #endif
                    }
                    break;
                }
                case 4:
                {
                    /* Bit AND */
                    if ((uint32)intSigVal & (uint32)cmpVal)
                    {
                        DSMRdy_stEnvDisbl |= (uint16)(DSMRDY_PID41_FIDENV_MSK << idxEnvCond);
                        #if DSM_CONF_SUP_DSMRDY_XWHY > 0
                        DSMRdy_WhyEnvCond[idxEnvCond] = intSigNum;
                        #endif
                    }
                    break;
                }
                case 5:
                {
                    /* Bit OR  */
                    if ((uint32)intSigVal | (uint32)cmpVal)
                    {
                        DSMRdy_stEnvDisbl |=  (uint16)(DSMRDY_PID41_FIDENV_MSK << idxEnvCond);
                        #if DSM_CONF_SUP_DSMRDY_XWHY > 0
                        DSMRdy_WhyEnvCond[idxEnvCond] = intSigNum;
                        #endif
                    }
                    break;
                }

                default:
                {
                    /* Do nothing! */
                    break;
                }

            }   /* End of switch case */
        }   /* End of if condition */
    }   /* End of For loop */
    return (DSMRdy_stEnvDisbl);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#endif
