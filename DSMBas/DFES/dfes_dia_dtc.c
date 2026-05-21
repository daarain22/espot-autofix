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

#ifndef DFES_DTC_TSTFAIL_SY
  #error '>>>> DFES_DTC_TSTFAIL_SY not defined!'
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
 * Get DTC for a given visibility index.
 *
 * For the given entry index "idxVisible" in the visibility buffer "ptVis" the DTC of the
 * referenced DFC is returned - by accessing the selected DTC "idxTable" table.
 * If the passed table-id does not exist, the table DFES_DTCO is used
 * If the index exceeds the entries in the visibility buffer 0xFFFF is returned.
 *
 * \param       ptVis      = pointer to the decentral visibility buffer
 * \param       idxVisible = index of the DFES entry
 * \param       idxTable   = index of the DTC table
 * \return      DTC
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_VisGetDTCEntry(const DFES_VisType* ptVis, uint idxVisible, uint idxTable)
{
    DTC_Type DFES_ptrDTC; /* Pointer to the DTC table  */
    uint numDFC;          /* buffer for the DFC number */
    uint numReturn;       /* buffer for return value   */
    uint idxReal;         /* index of the DFES entry   */

    numReturn = 0xFFFF;                                /* set default to not valid                      */

    if(idxVisible < DFES_VisGetCnt(ptVis))             /* valid index                                   */
    {
        idxReal = DFES_VisGetEntry(ptVis,idxVisible);  /* get from the visibility list the entry index  */
        numDFC  = DFES_numDFC[idxReal];                /* get the DFC number                            */
        if((numDFC <  (uint)DSM_ctCfgDFCMax)           /* if DFC number is in valid range               */
           &&(numDFC > 0u))
        {
            DFES_ptrDTC = DFES_GetDTC(idxTable);
            numReturn = DFES_ptrDTC[numDFC];
        }
    }
    return(numReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
/**
 ***************************************************************************************************
 * Get DTC for a given Check/DFC.
 *
 * Read the DTC for the Check "idxDFC" from the given table "idxTable".
 * If the passed table-id does not exist, the table DFES_DTCO is used.
 * If the passed idxDFC is no valid DFC  0xFFFF is returned.
 *
 * \param       idxDFC   = check reference number
 * \param       idxTable = index of the DTC table
 * \return      DTC
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_GetDTCDFC(uint idxDFC, uint idxTable)
{
    DTC_Type DFES_ptrDTC; /* Pointer to the DTC table */
    uint numReturn;       /* buffer for return value  */

    numReturn = 0xFFFF;                        /* set default to not valid                        */
    if((idxDFC <  (uint)DSM_ctCfgDFCMax)       /* if DFC number is in valid range                 */
       &&(idxDFC > 0u))
    {
        DFES_ptrDTC = DFES_GetDTC(idxTable);
        numReturn = DFES_ptrDTC[idxDFC];
    }
    return(numReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * Get diagnosis platform DTC for a given Entry index (a DFC).
 *
 * For the diagnosis platform the DFC number is the basic DTC. The two upper bits contain
 * furthermore the information fault actual present and sporadic.
 *
 * \param       ptVis      = pointer to the decentral visibility buffer
 * \param       idxVisible = index of the entry in search list (visibility buffer)
 * \return      DTC
 * \retval
 * \retval
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_VisGetDTCDiaP(const DFES_VisType* ptVis, uint idxVisible)
{
    uint numDFC;     /* buffer for the DFC number */
    uint numReturn;  /* buffer for return value */
    uint idxReal;    /* index of the real entry */

    /* Due to transitional effects (preemption of the current entry) unexpected results could occur in seldom cases
     *
     * The selected lines in *ptVis could be replaced by an other DFC (DFES_numDFC[] scanned)
     * The DFC_st[] state of the entry could be changed by a report since selection
     * The DFES_ctFrq[] could be changed since selection by a data scanning event
     *
     * The returned information are based on the current state - and the DFC selection can not be re-checked.
     *
     */

    numReturn = 0xFFFF;                                 /* set default to not valid                     */

    if(idxVisible < DFES_VisGetCnt(ptVis))              /* valid index                                  */
    {
        idxReal = DFES_VisGetEntry(ptVis,idxVisible);   /* get from the visibility list the real index  */
        numDFC  = DFES_numDFC[idxReal];                 /* get the DFC number                           */
        if((numDFC < (uint)DSM_ctCfgDFCMax)             /* if DFC number is in valid range              */
           &&(numDFC > 0u))
        {
            numReturn = numDFC;
            /* merge current fault state */
            if((DFC_st[numDFC] & DSM_ST_CHECK_INT_LDF_MSK) > 0u )
            {
                numReturn |= DFES_DIAP_FLT_ACT;
            }

            /* merge sporadic if frequency counter is greater 1 */
            if(DFES_ctFrq[idxReal] > 1)
            {
                numReturn |= DFES_DIAP_SPORADIC;
            }
        }
    }
    return(numReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Get next DFC-Id with a given DTC - if DFC-Id within visibility buffer return its visBuffer index.
 *
 * With a loop the DFC are searched for the given DTC in the selected table. The search starts
 * with the DFC selected with the starting index and ends if either the DTC was found or
 * all DFC have been checked. If a DTC is assigned to multiple DFC, the function must be called as
 * long as DFCs are found. Each time the DFC found in the last call must be provided as
 * starting index.
 *
 * \param       ptVis        = pointer to the decentral visibility buffer
 * \param       valDTC       = the DTC to search for
 * \param       idxDFCStart  = the DFC index after which the search shall start
 * \param       idxTable     = selection of the DTC table
 * \return      0   if DTC not found, 1 if found
 * \retval      *idxVisible  = entry number within the visibility list
 * \retval      *idxDFC      = DFC number found
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_VisGetIdxFromDTC(  const DFES_VisType* ptVis
                           , uint      valDTC
                           , uint      idxDFCStart
                           , uint      idxTable
                           , uint  *   idxVisible
                           , uint  *   idxDFC)
{
    DTC_Type DFES_ptrDTC;/* Pointer to the DTC table */
    uint idx;            /* loop index               */
    uint stReturn;       /* buffer for return status */
    uint numDFC;         /* buffer for found DFC     */
    uint numEntry;       /* index of real DFES entry */

    /* set Return value to default not found */
    stReturn = 0;
    /* set DFC number to default (only for avoid warning!) */
    numDFC = 0;
    /* set Entry to not found */
    numEntry = DFES_DTC_NO_ENTRY;

    if(DFES_DTC_TAB_DIAP != idxTable)        /* Request not from DiaP  */
    {
        /* set start index, increment by one because the start element shall not be checked.
           (this is either the not supported element 0 or it is the last query result)     */
        idx = idxDFCStart + 1u;
        /* Update the pointer to the selected DTC table */
        DFES_ptrDTC =  DFES_GetDTC(idxTable);
        /* search loop: */
        while((stReturn == 0u)                /* no DFC found */
             &&(idx < (uint)DSM_ctCfgDFCMax)) /* and last DFC not reached */
        {
            /* if calibration value equal to actual searched DTC */
            if(DFES_ptrDTC[idx] == valDTC)
            {
                stReturn = 1;
                numDFC   = idx;
                *idxDFC  = idx;
            }
            idx++;
        }
    }
    else                    /* Request from DiaP, valDTC actually contains a DFC number           */
    {
        if((valDTC > 0u) && (valDTC < (uint)DSM_ctCfgDFCMax))     /* Is DFC number in valid range */
        {
            stReturn = 1;
            numDFC   = valDTC;
            *idxDFC  = valDTC;
        }
    }


    /* if DFC was found check for assigned visible entry */
    if(  (stReturn > 0u)
       &&((uint)DFC_GetStMem(numDFC) > 0u) ) /* Entry exists */
    {
        /* search through the list of visible entries */
        idx = 0;
        while(idx < DFES_VisGetCnt(ptVis))
        {
            if(DFES_VisGetEntryDFC(ptVis,idx) == numDFC) /* if DFC found */
            {
                numEntry = idx;
                idx = 0xFFFF;  /* break the loop */
            }
            idx++;
        }
    }
    *idxVisible = numEntry;
    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * The fault type of a DFC (3rd DTC byte) is returned by this API.
 * (Useful if a DFC specific fault type was configured).
 *
 *
 * \param       idxDFC = fault check index for which the fault type is queried
 * \return      the calibrated fault type or 0 if DFC-Id not valid

 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_GetDFCTyp(uint idxDFC)
{
    uint retBuf;

    /* set return to default */
    retBuf = 0;

    /* if DFC-Id number is in valid range */
    if(idxDFC < (uint)DSM_ctCfgDFCMax )
    {
        /* return the calibrated value */
        retBuf = DFES_GetFaultTyp(idxDFC);
    }

    return(retBuf);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DSM_GetCheckMemStatus - Get status of DTC
 *
 * This function returns the DTC status bits associated with a DFC
 * (based on DFC state information and DFES states - therefore "DSM" used as prefix;
 *  function often extended by customer specific interpretation.)
 *
 *
 *              BIT ASSIGNMENT
 *  16 15 14 13 12 11 10 9 8 7 6 5 4 3 2 1 0 (LSB)
 *   |  |  |  |  |  |  | | | | | | | | | | |
 *   |  |  |  |  |  |  | | | | | | | | | | \_  -- test failed
 *   |  |  |  |  |  |  | | | | | | | | | \___  -- test failed this monitoring cycle
 *   |  |  |  |  |  |  | | | | | | | | \_____  -- pending DTC
 *   |  |  |  |  |  |  | | | | | | | \_______  -- confirmed DTC
 *   |  |  |  |  |  |  | | | | | | \_________  -- test not completed since last clear
 *   |  |  |  |  |  |  | | | | | \___________  -- test failed since last clear
 *   |  |  |  |  |  |  | | | | \_____________  -- test not completed this monitoring cycle
 *   |  |  |  |  |  |  | | | \_______________  -- DTCWarningLampCalibrationStatus
 *   |  |  |  |  |  |  | | \_________________  -- test Not Passed Since Current Power Up
 *   |  |  |  |  |  |  | \___________________  -- test Not Passed Since DTC cleared
 *   |  |  |  |  |  |  \_____________________  -- No platform use but reserved PSA specific
 *   |  |  |  |  |  \________________________  -- No platform use but reserved PSA specific
 *   |  |  |  |  \___________________________  -- No platform use but reserved PSA specific
 *   |  |  |  \______________________________  -- No platform use but reserved PSA specific
 *   |  |  \_________________________________  -- No platform use but reserved CV specific
 *   |  \____________________________________  -- No platform use but reserved CV specific
 *   \_______________________________________  -- No platform use but reserved CV specific
 *
 * \param        idxDFC           - index of DFC
 * \return       uint             - status of DTC
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
DSM_SFCMType DSM_GetCheckMemStatus(uint idxDFC)
{
    uint32 stMemStat;                                  /* Status of DTC                           */
    uint   stDFC;                                      /* Copy of DSM internal Status word        */
    uint   stMem;
    uint   idx = IDX_NOT_VALID;                        /* Index in the DFES memory                */
    uint   stEntry = DFES_ST_ENTRY_PRIV_EMPTY;         /* Entry status                            */
    uint   stCheck;                                    /* State machine Check                     */
#if (DSMCONF_SUP_TNPSCPU == 1)
    uint   stTnpsCPU;
#endif


    DSM_LCK_START();
    /* (stDFC + stMem + stTnpsCPU) consistency is necessary */
    stDFC = DFC_st[idxDFC];
    stMem   = DFC_GetStMem(idxDFC);
#if (DSMCONF_SUP_TNPSCPU == 1)
    stTnpsCPU = DFC_getStTnpsCPU(idxDFC);
#endif
    DSM_LCK_END();

    stMemStat = 0;

    /* Check for Pending or Confirmed DTC only if it exists for this DFC in DFES memory           */
    if(stMem > 0u)
    {
        idx = DFES_ConvChkNum2Idx(idxDFC);             /* Get FCM index for given fault number    */

        if ( idx != IDX_NOT_VALID)                     /* Check only if the index is a Valid one  */
        {
            /* reduce to status for entry state */
            stEntry = (uint) SrvB_GetBitField(DFES_stEntry[idx],
                                              DFES_ST_ENTRY_POS,
                                              DFES_ST_ENTRY_LEN);

            /* entry state must exceed DFES_ST_ENTRY_PRIV_ALLOC_FRZ */
            if (stEntry <= DFES_ST_ENTRY_PRIV_ALLOC_FRZ)
            {
                idx = IDX_NOT_VALID;                   /* set idx to invalid to reject entry      */
            }
        }
    }

    if(idx != IDX_NOT_VALID)                           /* Check only if the index is a Valid one  */
    {
        /* reduce to status for fault check state */
        stCheck = DFES_stChk[idx] & DFES_ST_CHECK_MSK;

        /* Bit 0 :  test failed */
        /* Check for last debounced fault state */

#if (DFES_DTC_TSTFAIL_SY > 0)
/* test failed latches over several DCYs */
        if(((stCheck == DFES_ST_CHECK_OK_SET)   ||
            (stCheck == DFES_ST_CHECK_ERR_INI)  ||
            (stCheck == DFES_ST_CHECK_ERR_DEB)))
#else
/* test failed only related to current DCY */
        if( (stCheck == DFES_ST_CHECK_ERR_DEB) &&
            ((stDFC & DSM_ST_CHECK_INT_TST_MSK) > 0u) )
#endif
        {
            stMemStat |= DSM_ST_TF_MSK;
        }

        /* Bit 1 :  test failed in this operating cycle */
        if( ( (stCheck == DFES_ST_CHECK_OK_HEALED) ||
              (stCheck == DFES_ST_CHECK_ERR_DEB)   )  &&
            ((stDFC & DSM_ST_CHECK_INT_TST_MSK) > 0u) )
        {
            stMemStat |= DSM_ST_TFTMC_MSK;
        }

        /* Bit 2 :  pending DTC  */
        /* Pending is reported if fault in Pending or Confirmed or in Confirmed Pending state */
        if( (stEntry == DFES_ST_ENTRY_LEG_PEN) ||
            (stEntry == DFES_ST_ENTRY_LEG_CONF)||
            (stEntry == DFES_ST_ENTRY_LEG_CONF_PEN))
        {
            stMemStat |= DSM_ST_PDTC_MSK;
        }

        /* Bit 3 :  confirmed DTC */
        /* Confirmed DTC is set if the fault is in Confirmed or Confirmed
           Pending or Confirmed Healing or Confirmed and aging            */
        if( (stEntry == DFES_ST_ENTRY_LEG_CONF)||
            (stEntry == DFES_ST_ENTRY_LEG_CONF_PEN)||
            (stEntry == DFES_ST_ENTRY_LEG_CONF_HEAL)||
            (stEntry == DFES_ST_ENTRY_LEG_CONF_AGE))
        {
            stMemStat |= DSM_ST_CDTC_MSK;
        }

        /* Bit 7 : DTCWarningLampCalibrationStatus - Error  entries illuminating the MIL lamp */
        /* MIL and SVS is considered (blinking and continuous) */
        if(((uint)DFES_OutLamps[idx] & ( DFES_ST_LAMP_OUT_MIL
                                       | DFES_ST_LAMP_OUT_MIL_BLINK
                                       | DFES_ST_LAMP_OUT_SVS
                                       | DFES_ST_LAMP_OUT_SVS_BLINK) ) > 0u)
        {
            /* Set status 'bit 7 : warningIndicatorRequested' */
            stMemStat |= DSM_ST_WIR_MSK;
        }


    }
    else /* No Error entry exists in memory  or Error pre-empted by high prior. errors or Class 0 */
    {
        /* Bit 0 :  test failed */
        /* Bit 1 :  test failed in this operating cycle */
        /* Check for Tested Flag & last debounced fault state*/
#if (DFES_DTC_TSTFAIL_SY > 0)
        /* test failed -bit0 latches over several DCYs */
        if( (stDFC & DSM_ST_CHECK_INT_LDF_MSK) == DSM_ST_CHECK_INT_LDF_MSK)
        {
            stMemStat |= DSM_ST_TF_MSK;    /* Set Bit 0 */
            if( (stDFC & DSM_ST_CHECK_INT_TST_MSK) == DSM_ST_CHECK_INT_TST_MSK)
            {
                stMemStat |= DSM_ST_TFTMC_MSK; /* Set Bit 1 */
            }
        }
#else
        /* test failed -bit0 only related to current DCY
        without DFES entry equals to test failed in this operating cycle */
        if( (stDFC & (DSM_ST_CHECK_INT_TST_MSK | DSM_ST_CHECK_INT_LDF_MSK))
                  == (DSM_ST_CHECK_INT_TST_MSK | DSM_ST_CHECK_INT_LDF_MSK) )
        {
            stMemStat |= DSM_ST_TF_MSK;    /* Set Bit 0 */
            stMemStat |= DSM_ST_TFTMC_MSK; /* Set Bit 1 */
        }
#endif
    }

    /* Bit 4 : test not completed since last clear */
    /* Check Test Since Clear or Fault Since Clear */

    if( (stDFC & (DSM_ST_CHECK_INT_TSC_MSK | DSM_ST_CHECK_INT_FSC_MSK)) == 0u)
    {
        /* Set status bit 4 : test not completed since last clear */
        stMemStat |= DSM_ST_TNCSLC_MSK;
    }

    /* Bit 5 : test failed since last clear */
    if((stDFC & DSM_ST_CHECK_INT_FSC_MSK) > 0u )
    {
        /* Set status 'bit 5 : test failed since last clear' */
        stMemStat |= DSM_ST_TFSLC_MSK;
    }

    /* Bit 6 : test not completed this operating cycle */
    /* Check for Tested Flag */
    if((stDFC & DSM_ST_CHECK_INT_TST_MSK) == 0u )
    {
        /* Set status 'bit 6 : test not completed this monitoring cycle' */
        stMemStat |= DSM_ST_TNCTMC_MSK;
    }


    #if (DSMCONF_SUP_TNPSCPU == 1)
    /* Bit 8 : test Not Passed Since Current Power Up */
    if (stTnpsCPU != FALSE)
    {
        stMemStat |= DSM_ST_TNPSCPU_MSK;
    }
    #endif

    #if (DSMCONF_SUP_TNPSDTCC == 1)
    /* Bit 9 : test Not Passed Since DTC cleared */
    if( (stDFC & DSM_ST_CHECK_INT_TSC_MSK) == 0u)
    {
        stMemStat |= DSM_ST_TNPSDTCC_MSK;
    }

    #endif

    return(stMemStat);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END





/**
 ***************************************************************************************************
 * function to get the DTC for a given DFC and transformation table
 *
 * \param      fault check number
 * \param      transformation table
 * \return     DTC
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
DTC_Type DFES_GetDTC(uint table)
{
    DTC_Type  DFES_adDTC;

    switch (table)
    {
#if DSMCONF_DTCTABLE_DTCM == 1
        case DFES_DTC_TAB_CUST:
        {
            /* MISRA RULE 45 VIOLATION: cast between different pointer due to DAMOS definition */
            DFES_adDTC = (DTC_Type)&(DFES_DTCM.DFC_Unused_C);
            break;
        }
#endif


#if DSMCONF_DTCTABLE_DTCX == 1
        case DFES_DTC_TAB_EXTD:
        {
            /* MISRA RULE 45 VIOLATION: cast between different pointer due to DAMOS definition */
            DFES_adDTC = (DTC_Type)&(DFES_DTCX.DFC_Unused_C);
            break;
        }
#endif

        default:
        {
            /* MISRA RULE 45 VIOLATION: cast between different pointer due to DAMOS definition */
            DFES_adDTC = (DTC_Type)&(DFES_DTCO.DFC_Unused_C);
            break;
        }
        /* MISRA RULE 64 VIOLATION: number of case statements depends on configuration */
    }

    return (DFES_adDTC);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * public function to get the fault class for a given DFC
 *
 * \param      fault check number DFC-Id
 * \return     fault class index
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_numClass(uint numCheck)
{
    return DFES_GetFltCls(numCheck);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
