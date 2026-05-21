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
 * camshaft segment offset calculation
 *
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "epmcas_meas_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#ifndef EPM_MEASURE_SY
    #error >>>> 'EPM_MEASURE_SY' not defined!
#elif (EPM_MEASURE_SY < 2)
    #error >>>> 'EPM_MEASURE_SY' < 2 is not supported!
#endif
#ifndef CAS_I1_SY
    #error >>>> 'CAS_I1_SY' not defined!
#endif
#ifndef CAS_I2_SY
    #error >>>> 'CAS_I2_SY' not defined!
#endif
#ifndef CAS_O1_SY
    #error >>>> 'CAS_O1_SY' not defined!
#endif
#ifndef CAS_O2_SY
    #error >>>> 'CAS_O2_SY' not defined!
#endif
#if (( CAS_I1_SY==0) &&  ( CAS_I2_SY==0) && ( CAS_O1_SY==0) && ( CAS_O2_SY==0))
    #error >>>> No camshaft configured. At least one camshaft must be present!
#endif

/* bit mask to extract absolute/relative measurement bit from EpmCaS_swtMeasCaS_C */
#define EPMCAS_MEAS_RELATIVE    0x20u

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

typedef struct
{
    sint8    *ptrNumRawValueXX;
    sint16   *ptrCtMeasEdgeLstXX;
    sint16   *ptrPhiRawValueXX;
    
} EpmCaS_MeasVar_t;

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
void EpmCaS_Meas_ResetGlobalVariables(bool full);
sint32 EpmCaS_Meas_CalcEdgeDiff(enum EpmHCaS_numCaS_t ctCaS, sint16 ctEdgeNew);
void EpmCaS_Meas_CopyEdgeToArray(enum EpmHCaS_numCaS_t ctCaS, sint16 phiEdge);
void EpmCaS_Meas_MeasureCaSEdgeRaw(uint8 stSigModeMeas, uint8 stOpModeMeas);
/*
 ***************************************************************************************************
 * Local variable definition
 * Variables are used local and do not have any further declaration
 ***************************************************************************************************
 */
static const EpmCaS_MeasVar_t EpmCaS_MeasVar[NUMCASMAX] =
{
#if (CAS_I1_SY == 1)
    { &EpmCaS_numRawValueI1, &EpmCaS_ctMeasEdgeLstI1, EpmCaS_phiRawValueI1_mp},
#endif
#if (CAS_O1_SY == 1)
    { &EpmCaS_numRawValueO1, &EpmCaS_ctMeasEdgeLstO1, EpmCaS_phiRawValueO1_mp},
#endif
#if (CAS_I2_SY == 1)
    { &EpmCaS_numRawValueI2, &EpmCaS_ctMeasEdgeLstI2, EpmCaS_phiRawValueI2_mp},
#endif
#if (CAS_O2_SY == 1)
    { &EpmCaS_numRawValueO2, &EpmCaS_ctMeasEdgeLstO2, EpmCaS_phiRawValueO2_mp},
#endif
};
/*
 ***************************************************************************************************
 * Local inline functions
 ***************************************************************************************************
 */

 /**
 ***************************************************************************************************
 * init camshaft edge raw value measurement
 *
 * Type: Ini-Process
 *
 * The process initializes the camshaft edge raw value measurement.
 *
 ***************************************************************************************************
 */
void EpmCaS_Meas_Proc_IniEnd(void)
{
    EpmCaS_stMeasUnLckd = TRUE;             /* unlock measurement */
    EpmCaS_stMeasCllsn = FALSE;             /* reset task collision flag */
    EpmCaS_Meas_ResetGlobalVariables(TRUE); /* init counter, measurement point array and array index */
}

/**
 ***************************************************************************************************
 * nsync process for camshaft edge raw value measurement
 *
 * Type: Process
 *
 *
 ***************************************************************************************************
 */
void EpmCaS_Meas_Proc(void)
{
    uint8 stSigModeMeasNSync;
    uint8 stOpModeMeasNSync;

    stSigModeMeasNSync = EpmCrS_stSigMode;
    stOpModeMeasNSync = Epm_stOpMode;

    if(EpmCaS_stMeasUnLckd)
    {
        EpmCaS_stMeasUnLckd = FALSE;        /* Lock semaphore to deny access by other task */
        EpmCaS_stMeasCllsn = FALSE;         /* reset task collision flag */
        EpmCaS_Meas_MeasureCaSEdgeRaw(stSigModeMeasNSync, stOpModeMeasNSync);
        EpmCaS_stMeasUnLckd = TRUE;         /* release semaphore to allow access by other task */
    }
    else
    {
        EpmCaS_stMeasCllsn = TRUE;          /* set task collision flag */
    }
}

/**
 ***************************************************************************************************
 * 10ms process for camshaft edge raw value measurement
 *
 * Type: Process
 *
 *
 ***************************************************************************************************
 */
void EpmCaS_Meas_10ms_Proc(void)
{
    uint8 stSigModeMeas10ms;
    uint8 stOpModeMeas10ms;

    stSigModeMeas10ms = EpmCrS_stSigMode;
    stOpModeMeas10ms = Epm_stOpMode;

    if(EpmCaS_stMeasUnLckd)
    {
        EpmCaS_stMeasUnLckd = FALSE;        /* Lock semaphore to deny access by other task */
        EpmCaS_stMeasCllsn = FALSE;         /* reset task collision flag */
        EpmCaS_Meas_MeasureCaSEdgeRaw(stSigModeMeas10ms, stOpModeMeas10ms);
        EpmCaS_stMeasUnLckd = TRUE;         /* release semaphore to allow access by other task */
    }
    else
    {
        EpmCaS_stMeasCllsn = TRUE;          /* set task collision flag */
    }
}

  /**
 ***************************************************************************************************
 * Initialize edge counters, measurement point array index and - dependent on value of bool full -
 * the measurement point array
 *
 * /param full: bool to decide if measurement point array is reset or not
 *
 * /retval: void
  ***************************************************************************************************
 */
void EpmCaS_Meas_ResetGlobalVariables(bool full)
{
    uint32   numMp;
    enum EpmHCaS_numCaS_t ctCaS;

    for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
    {
        *EpmCaS_MeasVar[ctCaS].ptrNumRawValueXX     = -1; /* Array index of measurement point EpmCaS_phiRawValueXX_mp */
        *EpmCaS_MeasVar[ctCaS].ptrCtMeasEdgeLstXX   = -1; /* Last value of the camshaft edge counter XX */
        if (full)
        {
            for (numMp = 0; numMp < (uint32)EPMCAS_NUMSEG_SC; numMp++)
            {
                EpmCaS_MeasVar[ctCaS].ptrPhiRawValueXX[numMp] = 0;
            }
        } // end if
    }
} /* function end */

/**
 ***************************************************************************************************
 * Calculate the number of new edges in the camshaft buffer since the function call in the cycle
 * before
 *
 * /param ctCaS: number of camshaft for which the edges are updated
 * /param ctEdgeNew: new value of edge counter of the camshaft buffer
 * /param EpmCaS_ctMeasEdgeLst*: old value of edge counter of the camshaft buffer since last
 *                               calculation cycle (global variable)
 * /return:
 * /retval: ctDiff: number of new edges in the camshaft buffer ctCaS since the cycle before
 ***************************************************************************************************
 */
sint32 EpmCaS_Meas_CalcEdgeDiff(enum EpmHCaS_numCaS_t ctCaS, sint16 ctEdgeNew)
{
    sint32 ctDiff = 0;
    sint16 ctMeasEdgeLstXX;
    
    ctMeasEdgeLstXX = *EpmCaS_MeasVar[ctCaS].ptrCtMeasEdgeLstXX;

    if (ctMeasEdgeLstXX < 0)
    {
        ctDiff = 0;
    }
    else
    {
        /* MISRA RULE 37 VIOLATION: overflow is avoided by EPMHCAS_EDGECNT_MAX */
        ctDiff = (sint32)((ctEdgeNew - ctMeasEdgeLstXX)
                 & EPMHCAS_EDGECNT_MAX);
    }
    
    *EpmCaS_MeasVar[ctCaS].ptrCtMeasEdgeLstXX = ctEdgeNew;

    return ctDiff;
} /* function end */

/**
 ***************************************************************************************************
 * Copy the angle of the referred edge phiEdge to the corresponding measurement point
 *
 * /param ctCaS: number of camshaft for which the edges are updated
 * /param phiEdge: angle value of current edge
 * /param EpmCaS_numRawValue*: Array index for the current camshaft
 *
 * /retval: void
 ***************************************************************************************************
 */
void EpmCaS_Meas_CopyEdgeToArray(enum EpmHCaS_numCaS_t ctCaS, sint16 phiEdge)
{
    sint8 numRawValueXX;
    
    numRawValueXX = *EpmCaS_MeasVar[ctCaS].ptrNumRawValueXX;
    numRawValueXX++;
    if (numRawValueXX > EpmCaS_numSegSerLst[ctCaS])
    {
        numRawValueXX  = 0;
    }
    EpmCaS_MeasVar[ctCaS].ptrPhiRawValueXX[numRawValueXX] = phiEdge;
    *EpmCaS_MeasVar[ctCaS].ptrNumRawValueXX = numRawValueXX;

} /* function end */

/**
 ***************************************************************************************************
 * Main function for activation and configuration of measurement variant
 * Function was separated to support nsync an 10ms updates
 *
 * /param void
 *
 * /retval: void
 ***************************************************************************************************
 */
void EpmCaS_Meas_MeasureCaSEdgeRaw(uint8 stSigModeMeas, uint8 stOpModeMeas)
{
    EpmHCaS_stBufCtr_t      stBufCtr;       /* control structure for camshaft buffer accesses */

    enum EpmHCaS_numCaS_t   ctCaS;          /* counter for camshaft number */

    sint32                  ctEdgeDiff;     /* initialization to avoid compiler warning */

    sint16                  ctEdgeNew;
    sint16                  phiEdge;

    uint8                   ctEdgeValid;

    bool                    bRetVal;

    PARAM_UNUSED(stSigModeMeas);

    //**********************************************************************************************
    //* check if measurement can be activated. This is true if the crankshaft state is in
    //* WAITGAP, GAPFOUND or TIMERMODE
    //**********************************************************************************************
    if (AGCLK_RUNNING == EpmHAgClk_Gen_GetAgClkState())
    {
        for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
        {

            //******************************************************************************************
            //* read only data from the buffer if the PCP does not currently write to it
            //******************************************************************************************
            if (EpmHCaS_PrepBuf(ctCaS,&stBufCtr))
            {
                //**************************************************************************************
                //* Get current number of camshaft edges in the buffer
                //**************************************************************************************
                ctEdgeNew                   = EpmHCaS_GetCtEdge(&stBufCtr);

                //**************************************************************************************
                //* For all CaS on the first activation sequence initialize the 'last edge counter' with
                //* the number of edges in the buffer.
                //* Then calculate the difference of the current number of camshaft edges in the buffer
                //* the number of camshaft edges from the calculation cycle before
                //**************************************************************************************
                ctEdgeDiff                  = EpmCaS_Meas_CalcEdgeDiff(ctCaS, ctEdgeNew);

                //**************************************************************************************
                //* Get current number of valid camshaft edges in the buffer
                //**************************************************************************************
                ctEdgeValid                 = EpmHCaS_GetBufAngEntr (&stBufCtr);

                //**************************************************************************************
                //* If there are new camshaft edges since the calculation cycle before and the number
                //* of valid camshaft edges in the buffer is greater or equal the number of new camshaft
                //* edges, the angles of the new camshaft edges can be calculated
                //**************************************************************************************
                if ((ctEdgeDiff > 0L) && ((sint32)ctEdgeValid >= ctEdgeDiff))
                {

                    //**********************************************************************************
                    //* decrement ctEdgeDiff for use as index to read angle values
                    //**********************************************************************************
                    ctEdgeDiff--;

                    //**********************************************************************************
                    //* Edge counter has changed since last check. Get angle raw values and write them
                    //* to the measurement point array
                    //**********************************************************************************
                    if ((EpmCaS_swtMeasCaS_C & EPMCAS_MEAS_RELATIVE) > 0)
                    {
                        //******************************************************************************
                        //* Relative angle values are demanded
                        //******************************************************************************
                        for (; ctEdgeDiff >= 0L; ctEdgeDiff--)
                        {
                            bRetVal  = EpmHCaS_GetBufAngRel (&stBufCtr, &phiEdge, ctEdgeDiff);

                            if (bRetVal)
                            {
                                //**********************************************************************
                                //* Angle read from buffer is valid, update next measurement point
                                //**********************************************************************
                                EpmCaS_Meas_CopyEdgeToArray(ctCaS, phiEdge);
                            }
                        }
                    }
                    else
                    {
                        //******************************************************************************
                        //* Absolute angle values are demanded, this is only possible if
                        //* synchronization has been detected
                        //******************************************************************************
                        if (stOpModeMeas != EPM_MODE_WAIT)
                        {
                            //**************************************************************************
                            //* System is synchronized (except in EPM_MODE_LOCKRESYNC is
                            //* Epm_ResyncReason is other than camshaft offset fault)
                            //**************************************************************************
                            for (; ctEdgeDiff >= 0L; ctEdgeDiff--)
                            {
                                bRetVal  = EpmHCaS_GetBufAngAbs (&stBufCtr, &phiEdge, ctEdgeDiff);

                                if (bRetVal)
                                {
                                    //**********************************************************************
                                    //* Angle read from buffer is valid, update next measurement point
                                    //**********************************************************************
                                    EpmCaS_Meas_CopyEdgeToArray(ctCaS, phiEdge);
                                }
                            }
                        }
                        else
                        {
                            //**************************************************************************
                            //* System is definitely not synchronized, it is not possible to calculate
                            //* absolute angle values
                            //**************************************************************************
                            for (; ctEdgeDiff >= 0L; ctEdgeDiff--)
                            {
                                //**********************************************************************
                                //* reset measurement points
                                //**********************************************************************
                                EpmCaS_Meas_CopyEdgeToArray(ctCaS, 0);
                            }
                        }
                    }
                } /* if more valid edges are available in the buffer than the number of new edges */
            } /* if Buffer can be read end */
        } /* for end */
    }
    //**********************************************************************************************
    //* If measurement can not be activated, the static array index and the static last edge counter
    //* are set to initial values
    //**********************************************************************************************
    else
    {
        EpmCaS_Meas_ResetGlobalVariables(FALSE); /* reset counter and array index but */
                                     /* do not reset measurement point array */
    }
} /* main function end */
