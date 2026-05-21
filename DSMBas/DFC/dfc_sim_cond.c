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
 *             DSM - Legacy interface: Get freeze frame values from DFES entry
 *
 *
 * \scope      API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfc_inf.h"
/* check for system constants (and unsupported system conditions) */
#ifndef DFES_ACTVENHMTSIMCONDPID9F_SC
  #error >>>> 'DFES_ACTVENHMTSIMCONDPID9F_SC' undefined!
#endif


/*
 ***************************************************************************************************
 * Interface functions
 ***************************************************************************************************
 */

/****************************************************************
        SUPPORT FOR SIMILAR CONDITIONS

        currently no check of entry visibility implemented
        note: single subroutine to support the three data functions possible
              but different type of return values causes formal problems.

****************************************************************/

/**
 ***************************************************************************************************
 * Exists an entry for a given fault check in DFES?
 *
 * Exists an DFES entry.
 *
 * \param       CName = Name of fault check = reference constant of DSM_DFCType
 * \return      boolean - exists an entry in DFES?
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool DSM_DfcGetFcmFrzExists(DSM_DFCType CName)
{

    uint        idxFES;                 /* line in DFES */
    uint        numCheck;               /* number of the assigned check   */
    uint        stEntry;


    idxFES = IDX_NOT_VALID;
    numCheck = CName.id;

    if (numCheck > 0u)
    {
        idxFES = DFES_ConvChkNum2Idx(numCheck);

        if (idxFES != IDX_NOT_VALID)
        {
            stEntry = (uint)SrvB_GetBitField(DFES_stEntry[idxFES]
                                      ,DFES_ST_ENTRY_POS
                                      ,DFES_ST_ENTRY_LEN);

            if (stEntry < DFES_ST_ENTRY_LEG_PEN)
            {
                /* entry is not relevant for similar conditions
                 e.g. erased permanent DTC entry */
                idxFES = IDX_NOT_VALID;
            }
        }
    }
    return ((bool)(idxFES != IDX_NOT_VALID));
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Returns freeze frame engine speed value from fault entry
 *
 * Returns PID 0C value (engine speed in freeze frame quantization) from entry specified by
 * fault check - returns 0 if no valid entry.
 *
 * \param       CName = Name of fault check = reference constant of DSM_DFCType
 * \return      uint16 - PID 0C value of freeze frame (Engine Speed)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 DSM_DfcGetFcmEngineSpeedP0C(DSM_DFCType CName)
{

    uint        idxFES;                 /* line in DFES */
    uint        numCheck;               /* number of the assigned check   */
    uint        adrFFEntry;
    uint16      ret_val;                /* return value */

    ret_val = 0;
    numCheck = CName.id;

    idxFES = DFES_ConvChkNum2Idx(numCheck);
    if (idxFES != IDX_NOT_VALID)
    {

        /* get the position of the selected freeze frame entry */
        adrFFEntry = (idxFES * (uint)DFES_numSumTotFrzFrRAM)+ DFES_POS_FF_PID0C;

        #if (DFES_CNF_NUM_FRZFR_DID == 0)
        /* signal values are stored with low-byte first order in freeze frame */
        ret_val = (uint16)(((uint16)(DFES_FrzFrVal[adrFFEntry + 1u]) << 8)
                           +(uint16)(DFES_FrzFrVal[adrFFEntry]));
        #else
        /* OBD PIDs/DIDs from DCM have high-byte first order in freeze frame */
        ret_val = (uint16)(((uint16)(DFES_FrzFrVal[adrFFEntry]) << 8)
                           +(uint16)(DFES_FrzFrVal[adrFFEntry + 1u]));
        #endif

    }
    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Returns freeze frame load value from fault entry
 *
 * Returns PID 04 value (load value in freeze frame quantisation) from entry specified by
 * fault check - returns 0 if no valid entry.
 *
 * \param       CName = Name of fault check = reference constant of DSM_DFCType
 * \return      uint8 - PID 04 value of freeze frame (load value)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_DfcGetFcmLoadCondP04(DSM_DFCType CName)
{

    uint        idxFES;                 /* line in DFES */
    uint        numCheck;               /* number of the assigned check   */
    uint8       ret_val;                /* return value */

    ret_val = 0;
    numCheck = CName.id;

    idxFES = DFES_ConvChkNum2Idx(numCheck);
    if (idxFES != IDX_NOT_VALID)
    {
        /* use service to be independent of any alignment problems */
        /* copy from FFR-entry  */
        /* MISRA RULE 86 VIOLATION: return value not used  */
        SrvB_MemCopyU8( &ret_val
                    , &DFES_FrzFrVal[((idxFES * (uint)DFES_numSumTotFrzFrRAM)
                                     + DFES_POS_FF_PID04)]
                    , 1);
    }
    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Returns freeze frame coolant temperature value from fault entry
 *
 * Returns PID 05 value (coolant temperature in freeze frame quantization) from entry specified by
 * fault check - returns 0 if no valid entry.
 *
 * \param       CName = Name of fault check = reference constant of DSM_DFCType
 * \return      uint8 - PID 05 value of freeze frame (coolant temperature)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_DfcGetFcmCoolTempP05(DSM_DFCType CName)
{

    uint        idxFES;                 /* line in DFES */
    uint        numCheck;               /* number of the assigned check   */
    uint8       ret_val;                /* return value */

    ret_val = 0;
    numCheck = CName.id;

    idxFES = DFES_ConvChkNum2Idx(numCheck);
    if (idxFES != IDX_NOT_VALID)
    {
        /* use service to be independent of any alignment problems */
        /* copy from FFR-entry  */
        /* MISRA RULE 86 VIOLATION: return value not used  */
        SrvB_MemCopyU8( &ret_val
                    , &DFES_FrzFrVal[((idxFES * (uint)DFES_numSumTotFrzFrRAM)
                                     + DFES_POS_FF_PID05)]
                    , 1);
    }
    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
/**
 ***************************************************************************************************
 * This function updates freeze frame value of Fuel System Percentage Use from fault entry
 *
 * Updates PID 9F value (Fuel System Percentage Use in freeze frame quantisation) from entry 
 * specified by fault check - updates as  0 if no valid entry exists.
 *
 * \param       CName = Name of fault check = reference constant of DSM_DFCType
 * \param       valBuf = pointer to a buffer to store PID 9F value of freeze frame from fault entry
 * \return      void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_DfcGetFcmFuelSysUsgP9F(DSM_DFCType CName, uint8* valBuf)
{
    uint        idx;                    /* loop index   */
    uint        idxFES;                 /* line in DFES */
    uint        numCheck;               /* number of the assigned check   */

   /* initialize the array to avoid compiler warnings */

   for(idx = 0; idx < DFES_PID9F_ARR_SIZE ; idx++)
   {
        valBuf[idx] = 0;
   }

   numCheck = CName.id;
   idxFES = DFES_ConvChkNum2Idx(numCheck);
   if (idxFES != IDX_NOT_VALID)
   {
   
        /* use service to be indepenent of any alignment problems */
        /* copy from FFR-entry  */
        /* MISRA RULE 86 VIOLATION: return value not used  */
        SrvB_MemCopyU8(valBuf
                    , &DFES_FrzFrVal[((idxFES * (uint)DFES_numSumTotFrzFrRAM)
                                     + DFES_VAL_FF_PID9F)]
                    , DFES_PID9F_ARR_SIZE);
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

#if DFES_ACTVSIMRCDNPID03_SC == 1 
/**
 ***************************************************************************************************
 * Returns freeze frame fuel system status from fault entry
 *
 * Returns PID 03 Byte A value (fuel system status in freeze frame quantization) from entry specified by
 * fault check - returns 0 if no valid entry.
 *
 * \param       CName = Name of fault check = reference constant of DSM_DFCType
 * \return      uint8 - PID 03 byte A value of freeze frame (coolant temperature)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_DfcGetFcmFuelSystemStatusP03A(DSM_DFCType CName)
{

    uint        idxFES;                 /* line in DFES */
    uint        numCheck;               /* number of the assigned check   */
    uint        adrFFEntry;
    uint8       ret_val;                /* return value */
    ret_val = 0;
    numCheck = CName.id;

    idxFES = DFES_ConvChkNum2Idx(numCheck);
    if (idxFES != IDX_NOT_VALID)
    {
                    
        /* get the position of the selected freeze frame entry */
        adrFFEntry = (idxFES * (uint)DFES_numSumTotFrzFrRAM)+ DFES_POS_FF_PID03_A;

        /* Freeze frame values of PID 03 Byte A  */
        ret_val = (DFES_FrzFrVal[adrFFEntry + 1u]);

    }
    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

#if DFES_ACTVSIMRCDNPID03_SC == 1 
/**
 ***************************************************************************************************
 * Returns freeze frame fuel system status from fault entry
 *
 * Returns PID 03 Byte B value (fuel system status in freeze frame quantization) from entry specified by
 * fault check - returns 0 if no valid entry.
 *
 * \param       CName = Name of fault check = reference constant of DSM_DFCType
 * \return      uint8 - PID 03 Byte B value of freeze frame (coolant temperature)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_DfcGetFcmFuelSystemStatusP03B(DSM_DFCType CName)
{

    uint        idxFES;                 /* line in DFES */
    uint        numCheck;               /* number of the assigned check   */
    uint        adrFFEntry;
    uint8       ret_val;                /* return value */
    ret_val = 0;
    numCheck = CName.id;

    idxFES = DFES_ConvChkNum2Idx(numCheck);
    if (idxFES != IDX_NOT_VALID)
    {
                    
        /* get the position of the selected freeze frame entry */
        adrFFEntry = (idxFES * (uint)DFES_numSumTotFrzFrRAM)+ DFES_POS_FF_PID03_B;

        /* Freeze frame values of PID 03 Byte B  */
        ret_val = (DFES_FrzFrVal[adrFFEntry + 1u]);

    }
    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

