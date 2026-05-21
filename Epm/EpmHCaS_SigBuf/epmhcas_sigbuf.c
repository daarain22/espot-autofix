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
 * camshaft buffer functions
 *
 * \scope INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "epmhcas_sigbuf_inf.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/// EpmHCaS_stActEdge: Specifies the edge at which the CaS-Buffer is updated
/// 0: falling Edge; 1: rising Edge; 2: both Edges
uint8 EpmHCaS_stActEdge[NUMCASMAX];

volatile EpmHCaS_Buf_t     EpmHCaS_Buf      [NUMCASMAX] [EPMHCAS_NUMBUFSIZE];
volatile EpmHCaS_stBuf_t   EpmHCaS_stBuf    [NUMCASMAX];


/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */
static sint32 EpmHCaS_CalcNumEdgeRel(const EpmHCaS_stBufCtr_t *stBufCtr,
                                     EpmHCaS_BufValEquid_t *BufValEquid,
                                     sint32 numEdge,
                                     bool stEquidEdge);
/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Prepare buffer to access data from the camshaft-buffer
 *
 * detailed description of function: The function checks whether a core writes data to the buffers
 * or not. If not, parts of the status-buffer are copied to stBufCtr. Otherwise the function is waiting
 * for the access rights. therefore the "Spinlock"-mechanism is used.
 * The structure is used for the buffer-functions to read correct data. If a core writes currently to the buffer
 * the data in stBufCtr is not valid and and the service is waiting for access rights.
 *
 * \param   numCaS: number of camshaft for which the buffer access is prepared
 * \param   *stBufCtr: pointer to the struct, where the copy of the status-buffer values are saved
 * \return  buffer access is prepared or not
 * \retval  TRUE: access is possible
 * \retval  FALSE: access is not possible, the values in stBufCtr are not valid
 ***************************************************************************************************
 */
boolean EpmHCaS_PrepBuf(enum EpmHCaS_numCaS_t numCaS,
                        EpmHCaS_stBufCtr_t *stBufCtr)
{
    // copy number of camshaft for which the buffer is prepared to the struct
    stBufCtr->numCaS = numCaS;

    /* set common spin lock to guarantee a proper writing of the error handler buffer structure */
    // *** Lock all cores; disable interrupts ***
    Epm_GetNoNestLock();

    // copy all variables from the status buffer to the struct stBufCtr
    stBufCtr->ctEdge = EpmHCaS_stBuf[numCaS].ctEdge;
    stBufCtr->ctValidTime = EpmHCaS_stBuf[numCaS].ctValidTime;
    stBufCtr->ctValidEdge = EpmHCaS_stBuf[numCaS].ctValidEdge;
    stBufCtr->ctBufIdx = EpmHCaS_stBuf[numCaS].ctBufIdx;
    stBufCtr->ctEdgeWcy = EpmHCaS_stBuf[numCaS].ctEdgeWcy;

    // *** Unlock all cores; enable interrupts ***
    Epm_ReleaseNoNestLock();

    return (TRUE);
}

/**
 ***************************************************************************************************
 * Get angle from the buffer
 *
 * detailed description of function: The function returns an angle from the buffer. With numEdge the
 * ASW describes the edge of which the angle is wished. 0 stands for the last, 1 for one before,...
 * The last angle is the last angle at the time then the buffer access was prepared. All new
 *  edges (since the preparation of the buffer) couldn't be read
 *
 * \param   *stBufCtr: pointer to the structure, where the copy of the status-buffer values are saved
 * \param   *phiEdge: Address there the value of the angle should be written to
 * \param   numEdge: number of the edge from which the angle is wished
 * \return  value returned is valid or not
 * \retval  TRUE: returned angle is valid
 * \retval  FALSE: returned angle is not in the buffer or not valid
 ***************************************************************************************************
 */
boolean EpmHCaS_GetBufAngRel(const EpmHCaS_stBufCtr_t  *stBufCtr,
                             sint16 *phiEdge, sint32 numEdge)
{
    sint32 ctEdge;
    boolean   retval;

    if (stBufCtr->ctValidEdge > numEdge)
    {
        // calculate index for buffer-element
        ctEdge = stBufCtr->ctBufIdx - 1 - numEdge;
        if (ctEdge < (sint32) 0)
        {
            ctEdge += EPMHCAS_NUMBUFSIZE;
        }

        // write the value to the destination address
        *phiEdge = EpmHCaS_Buf [stBufCtr->numCaS] [ctEdge].phiEdge;
        // the value in *phiEdge is valid
        retval = TRUE;
    }
    else
    {
        // the edge wished with numEdge is not valid
        retval = FALSE;
    }
    return (retval);
}

/**
 ***************************************************************************************************
 * Get angle from the buffer (offset included)
 *
 * detailed description of function: The function returns an angle from the buffer. With numEdge the
 * ASW describes the edge of which the angle is wished. 0 stands for the last, 1 for one before,...
 * The last angle is the last angle at the time then the buffer access was prepared. All new
 * edges (since the preperation of the buffer) couldn't be read
 *
 * \param   *stBufCtr: pointer to the struct, where the copy of the status-buffer values are saved
 * \param   *phiEdge: Address there the value of the angle should be written to
 * \param   numEdge: number of the edge from which the angle is wished
 * \return  value returned is valid or not
 * \retval  TRUE: returned angle is valid
 * \retval  FALSE: returned angle is not in the buffer or not valid
 ***************************************************************************************************
 */
boolean EpmHCaS_GetBufAngAbs(const EpmHCaS_stBufCtr_t *stBufCtr,
                             sint16 *phiEdge,
                             sint32 numEdge)
{
    sint32 ctEdge;
    sint16 phiEdgeRel;
    boolean   retval;

    if (stBufCtr->ctValidEdge > numEdge)
    {
        // calculate index for buffer-element
        ctEdge = stBufCtr->ctBufIdx - 1 - numEdge;
        if (ctEdge < (sint32) 0)
        {
            ctEdge += EPMHCAS_NUMBUFSIZE;
        }

        // write the value to the destination address
        phiEdgeRel = EpmHCaS_Buf [stBufCtr->numCaS] [ctEdge].phiEdge;

        /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
        *phiEdge = (phiEdgeRel - EpmSyn_phiOffs) & (sint16)EPM_PHIMAXMSK;

        // the value in *phiEdge is valid
        retval = TRUE;
    }
    else
    {
        // the edge wished with numEdge is not valid
        retval = FALSE;
    }
    return (retval);
}

/**
 ***************************************************************************************************
 * Get time from the buffer
 *
 * detailed description of function: The function returns a time from the buffer. With numEdge the
 * ASW describes the edge of which the time is wished. 0 stands for the last, 1 for one before,...
 * The last time is the last time at the time then the buffer access was prepared. All new
 * edges (since the preparation of the buffer) couldn't be read. The time is returned in us.
 *
 * \param   *stBufCtr: pointer to the structure, where the copy of the status-buffer values are saved
 * \param   *tiEdge: Address there the value of the time should be written to
 * \param   numEdge: number of the edge from which the angle is wished
 * \return  value returned is valid or not
 * \retval  TRUE: returned time is valid
 * \retval  FALSE: returned time is not in the buffer or not valid
 ***************************************************************************************************
 */
boolean EpmHCaS_GetBufTime(const EpmHCaS_stBufCtr_t *stBufCtr,
                           sint32 *tiEdge,
                           sint32 numEdge)
{
    sint32 ctEdge;
    boolean   retval;

    if (stBufCtr->ctValidTime > numEdge)
    {
        // calculate index for buffer-element
        ctEdge = stBufCtr->ctBufIdx - 1 - numEdge;
        if (ctEdge < (sint32) 0)
        {
            ctEdge += EPMHCAS_NUMBUFSIZE;
        }

        // convert tiTemp from 400ns-steps to us and write the value to the destination address
        *tiEdge = (sint32) rba_Gtm_Tbu0Ticks2Us(EpmHCaS_Buf [stBufCtr->numCaS] [ctEdge].tiEdge);
        // the value in *tiEdge is valid
        retval = TRUE;
    }
    else
    {
        // the time wished with numEdge is not valid
        retval = FALSE;
    }
    return (retval);
}

/**
 ***************************************************************************************************
 * Get logical-camshaft-level from the buffer
 *
 * detailed description of function: The function returns a level from the buffer. With numEdge the
 * ASW describes the edge of which the level is wished. 0 stands for the last, 1 for one before,...
 * The last level is the last level at the time then the buffer access was prepared. All new
 * edges (since the preperation of the buffer) couldn't be read.
 *
 * \param   *stBufCtr: pointer to the struct, where the copy of the status-buffer values are saved
 * \param   *stLev: Address there the value of the logical level should be written to
 * \param   numEdge: number of the edge from which the angle is wished
 * \return  value returned is valid or not
 * \retval  TRUE: returned level is valid
 * \retval  FALSE: returned level is not in the buffer or not valid
 ***************************************************************************************************
 */
boolean EpmHCaS_GetBufLev(const EpmHCaS_stBufCtr_t *stBufCtr,
                          uint8 *stLev,
                          sint32 numEdge)
{
    sint32 ctEdge;
    boolean   retval;

    if (stBufCtr->ctValidTime > numEdge)
    {
        // calculate index for buffer-element
        ctEdge = stBufCtr->ctBufIdx - 1 - numEdge;
        if (ctEdge < 0L)
        {
            ctEdge += EPMHCAS_NUMBUFSIZE;
        }

        // write the value to the destination address
        *stLev = EpmHCaS_Buf [stBufCtr->numCaS] [ctEdge].stLev;
        // the value in *stLev is valid
        retval = TRUE;
    }
    else
    {
        // the Level wished with numEdge is not valid
        retval = FALSE;
    }
    return (retval);

}


/**
 ***************************************************************************************************
 * Get number of edges on the camshaft since system start
 *
 * detailed description of function: The function returns the number of edges on the camshaft since
 * the system was started or the buffer was initialized. You get the number of edges until the
 * function EpmHCaS_PrepBuf(...) was called.
 *
 * \param   *stBufCtr: pointer to the struct, where the copy of the status-buffer values are saved
 * \return  number of edges on the camshaft since system was started or the buffer was initialized
 ***************************************************************************************************
 */
sint16 EpmHCaS_GetCtEdge(const EpmHCaS_stBufCtr_t *stBufCtr)
{
    sint16 ctEdgeTemp;
    // returnvalue must be 16 Bit
    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPMHCAS_EDGECNT_MAX */
    ctEdgeTemp = (sint16) (stBufCtr->ctEdge & (sint16) EPMHCAS_EDGECNT_MAX);

    return ( ctEdgeTemp );
}

/**
 ***************************************************************************************************
 * Get number of valid time entries in buffer
 *
 * detailed description of function: The function returns the number of valid time entries in the
 * camshaft buffer
 *
 * \param   *stBufCtr: pointer to the struct, where the copy of the status-buffer values are saved
 * \return  number of valid time entries in the buffer
 ***************************************************************************************************
 */
uint8 EpmHCaS_GetBufEntr(const EpmHCaS_stBufCtr_t *stBufCtr)
{
    return ((uint8)stBufCtr->ctValidTime);
}

/**
 ***************************************************************************************************
 * Get number of valid angle entries in buffer
 *
 * detailed description of function: The function returns the number of valid angle entries in the
 * camshaft buffer
 *
 * \param   *stBufCtr: pointer to the struct, where the copy of the status-buffer values are saved
 * \return  number of valid angle entries in the buffer
 ***************************************************************************************************
 */
uint8 EpmHCaS_GetBufAngEntr(const EpmHCaS_stBufCtr_t *stBufCtr)
{
    return ((uint8)stBufCtr->ctValidEdge);
}

/**
 ***************************************************************************************************
 * Get current level of the camshaft signal
 *
 * detailed description of function: The function returns the current level on the camshaft signal.
 * The value is independent of EpmHCaS_PrepBuf(...). If you call the function it returns the level
 * at the time of call.
 *
 * \param   numCaS: number of camshaft for which the level is wished
 * \return  current-level on the camshaft
 * \retval  0: Level is LOW
 * \retval  1: Level is HIGH
 ***************************************************************************************************
 */
uint8 EpmHCaS_GetCurLev(enum EpmHCaS_numCaS_t numCaS)
{
	uint8 retval;
	
	/* check if any edge has been detected on CaS*/
	if (EpmHCaS_stBuf[numCaS].ctEdge == 0)
	{
	    retval = EpmHCaS_GetPortLev(numCaS);
		/* check if there is any error */
		if (retval == 0xFF)
		{
			/* retain the previous state */
			retval = EpmHCaS_stBuf[numCaS].stCurLev;
		}
	}
	else
	{
		retval = EpmHCaS_stBuf[numCaS].stCurLev;
	}
	
	return(retval);

}
/**
 ***************************************************************************************************
 * Get current level of the camshaft signal from port pin
 *
 * detailed description of function: The function returns the current level on the camshaft signal.
 * During system initialisation the level information from TIM is not reliable. In such instance 
 * it is advisable to read directly from port pin
 *
 * \param   numCaS: number of camshaft for which the level is wished
 * \return  current-level on the camshaft
 * \retval  0: Level is LOW
 * \retval  1: Level is HIGH
 * \retval  0xFF: port reading error 
 ***************************************************************************************************
 */
uint8 EpmHCaS_GetPortLev(enum EpmHCaS_numCaS_t numCaS)
{
    rba_IoSigDio_idSignal_tu16		Signal_I_D;
    rba_IoSigDio_stSignal_tu8		ReadportLvl; /*  Read the port pin level */
	uint8							retval;	 
	ReadportLvl = rba_IoSigDio_stIdle_e;   /* Initialize to zero */

    switch(numCaS)
    {
#if (CAS_I1_SY == 1)
    case CAS_I1:
    {
        /* Get the signal ID for First Inlet Camshaft */
        Signal_I_D = rba_IoSigDioConf_rba_IoSigDio_Signal_EpmCaSI1_I_D;
        break;
    }
#endif
#if (CAS_O1_SY == 1)
    case CAS_O1:
    {

        Signal_I_D = rba_IoSigDioConf_rba_IoSigDio_Signal_EpmCaSO1_I_D;

        break;
    }
#endif
#if (CAS_I2_SY==1)
    case CAS_I2:
    {
        /* Get the signal ID for second Inlet Camshaft */

        Signal_I_D = rba_IoSigDioConf_rba_IoSigDio_Signal_EpmCaSI2_I_D;

        break;
    }
#endif
#if (CAS_O2_SY == 1)
    case CAS_O2:
    {
        /* Get the signal ID for second Outlet Camshaft */

        Signal_I_D = rba_IoSigDioConf_rba_IoSigDio_Signal_EpmCaSO2_I_D;
        break;
    }
#endif
    default:
    {

        /* this code should never be reached for any cam shaft configuration during run time*/
        Signal_I_D = rba_IoSigDioConf_rba_IoSigDio_Signal_EpmCaSI1_I_D;

        break;
    }
    }

    if(E_OK == rba_IoSigDio_Get( Signal_I_D, &ReadportLvl))
    {
        /*
        Read the signal level and store in variable ReadportLvl
        ReadportLvl ==> 1 ==> Signal Pin level is high
        ReadportLvl ==> 0 ==> Signal Pin level is Low
         */
        if (rba_IoSigDio_stActive_e == ReadportLvl)
        {
            retval =  1 ;
        }
        else
        {
            retval = 0 ;
        }
    }
    else /* Index is not valid or Port pin is not ready */
    {
		retval = 0xFF;
    }	
	
    return (retval);
}
/**
 ***************************************************************************************************
 * Get Glitch-Bit for the camshaft
 *
 * detailed description of function: The function returns the status of the Glitchbit in the status-
 * variable of the corresponding camshaft. If a glitch has been detected since the last reset of
 * this bit TRUE is returned, otherwise FALSE. After reading the bit it's not automatically
 * resetted
 *
 * \param   numCaS: number of camshaft for which the glitchbit should be read
 * \return  status of Glitch-Bit
 * \retval  0: No Glitch detected since last reset
 * \retval  1: Glitch detected
 ***************************************************************************************************
 */
boolean EpmHCaS_GetSigErr(enum EpmHCaS_numCaS_t numCaS)
{
    boolean retval;

    if (Bfx_GetBit_u8u8_u8(EpmHCaS_stBuf[numCaS].stSig, EPMHCAS_GLITCHBIT_POS) != FALSE)
    {
        retval = TRUE;
    }
    else
    {
        retval = FALSE;
    }
    return (retval);
}

/**
 ***************************************************************************************************
 * Reset Glitch-Bit for the camshaft
 *
 * detailed description of function: The function resets the Glitch-Bit in the status-variable of
 * the corresponding camshaft.
 *
 * \param   numCaS: number of camshaft for which the glitchbit should be reset
 ***************************************************************************************************
 */
void EpmHCaS_ResetSigErr(enum EpmHCaS_numCaS_t numCaS)
{
    Bfx_PutBit_u8u8u8(&EpmHCaS_stBuf[numCaS].stSig, EPMHCAS_GLITCHBIT_POS, FALSE);
}


/**
 ***************************************************************************************************
 * Reset ctValidEdge for all camshafts
 *
 * The function sets the counter for the valid edges in the buffer to 0. This is necessary if e.g.
 * the engine is stopped and after lost crankshaft-syncro no more camshaft-edge occurs.
 *
 * \param   numCaS: number of camshaft for which the valid edge should be reset in the buffer or
 * \param           NUMCASMAX to reset the valid edge of all camshafts.
 ***************************************************************************************************
 */
void EpmHCaS_ResetCtValidEdge(enum EpmHCaS_numCaS_t numCaS)
{
    if( numCaS < NUMCASMAX )
    {
        EpmHCaS_stBuf[numCaS].ctValidEdge = 0;
    }
    else
    {
        for (numCaS = (enum EpmHCaS_numCaS_t)0; numCaS < NUMCASMAX; numCaS++)
        {
            EpmHCaS_stBuf[numCaS].ctValidEdge = 0;
        }
    }
}

/**
 ***************************************************************************************************
 * Reset ctValidTime for all camshafts
 *
 * The function sets the counter for the valid times in the buffer to 0. This is necessary if e.g.
 * the engine is stopped and after lost crankshaft-syncro no more camshaft-edge occurs.
 *
 * \param   numCaS: number of camshaft for which the valid time should be reset in the buffer or
 * \param           NUMCASMAX to reset the valid time of all camshafts.
 ***************************************************************************************************
 */
void EpmHCaS_ResetCtValidTime(enum EpmHCaS_numCaS_t numCaS)
{
    if( numCaS < NUMCASMAX )
    {
        EpmHCaS_stBuf[numCaS].ctValidTime = 0;
    }
    else
    {
        for (numCaS = (enum EpmHCaS_numCaS_t)0; numCaS < NUMCASMAX; numCaS++)
        {
            EpmHCaS_stBuf[numCaS].ctValidTime = 0;
        }
    }
}

/**
 ***************************************************************************************************
 * Get edge count value over one camshaft revolution
 *
 * detailed description of function: The function returns the raw value of the counter for edges on
 * the camshaft during one working cycle without offset correction
 *
 * \param   *stBufCtr: pointer to the struct, where the copy of the status-buffer values are saved
 * \return  edge counter value
 ***************************************************************************************************
 */
sint8 EpmHCaS_GetCtEdgeWcy(const EpmHCaS_stBufCtr_t *stBufCtr)
{
    return ( stBufCtr->ctEdgeWcy );
}

/*
 ***************************************************************************************************
 * EpmHCaS_CalcCtEdgeAbsPos() returns the cam-shaft edge counter ctEdgeAbsPos
 * with the offset correction.
 *
 * ctEdgeAbsPos has a direct dependency to EpmHCaS_dSegSeries_CA[]
 ***************************************************************************************************
 */
sint8 EpmHCaS_CalcCtEdgeAbsPos(enum EpmHCaS_numCaS_t numCaS,
                               sint8 ctEdgeWcy)
{
    sint8 ctEdgeAbsPos;

    // Calculate index in the reference array
    ctEdgeAbsPos = ctEdgeWcy + EpmSyn_ctEdgeWcyOfs[numCaS];
    // Wrap over if ctEdgeRefPos > maximum number of edges on camshaft
    if (ctEdgeAbsPos > EpmCaS_numSegSerLst[numCaS])
    {
        ctEdgeAbsPos = ctEdgeAbsPos - (EpmCaS_numSegSerLst[numCaS] + 1L);
    }

    return ctEdgeAbsPos;
}

/*
 ***************************************************************************************************
 * EpmHCaS_CalcNumEdgeRel() calculates numEdgeRel.
 * numEdgeRel identifies the edge in EpmHCaS_Buf[][] relative to current buffer write position
 *
 * If any edge is required:
 * numEdgeRel = numEdge
 *
 * If equidistant is required:
 * numEdgeRel = numEdge + offset
 ***************************************************************************************************
 */
static sint32 EpmHCaS_CalcNumEdgeRel(const EpmHCaS_stBufCtr_t *stBufCtr,
                                     EpmHCaS_BufValEquid_t *BufValEquid,
                                     sint32 numEdge,
                                     bool stEquidEdge)
{
    sint32 numEdgeRel;
    sint32 numFoundEdges; // Number of found edges
    sint32 numRqrdEdges;  // Number of required edges to be found
    sint8 ctEdgeAbsPos;	  // Absolute edge index

    // Initialize the variables for the search algorithm
    numEdgeRel = -1;
    numFoundEdges = 0;
    numRqrdEdges = numEdge + 1;
    ctEdgeAbsPos = EpmHCaS_CalcCtEdgeAbsPos(stBufCtr->numCaS, stBufCtr->ctEdgeWcy);

	// Calculate the relative edge number and the absolute edge counter.
	// Break condition (numEdgeRel < EPMHCAS_NUMBUFSIZE) forces an error on subsequent buffer acces functions
	// if requested edge could not be found.
	while ((numFoundEdges < numRqrdEdges)
		&& (numEdgeRel < EPMHCAS_NUMBUFSIZE))
    {
        numEdgeRel++;
        if (stEquidEdge) // Equidistant edge is reqested
        {
            // Check if current element is an equidistant edge
            if (EpmSyn_ctEdgeMapEqui[stBufCtr->numCaS][ctEdgeAbsPos] != EPMSYN_NOSEG_EDGE)
            {
                // Element is equidistand edge -> increment counter for found equidistant edges
                numFoundEdges++;
            }
        }
        else // Any edge
        {
            numFoundEdges++;
        }

        // Store the absolute position here before going one step back
        BufValEquid->ctEdgeEquid = ctEdgeAbsPos;

        // Step back for next while-cycle
        ctEdgeAbsPos--;
        // Check buffer underflow
        if (ctEdgeAbsPos < 0)
        {
            ctEdgeAbsPos = EpmCaS_numSegSerLst[stBufCtr->numCaS];
        }
    }
    return numEdgeRel;
}

/*
 ***************************************************************************************************
 * EpmHCaS_GetBufAgTime() fills the provided variable BufValEquid with the according edge data
 *
 * It receives the type of the edge (stEdgeType is ANY_EDGE or EQUIDISTANT_EDGE)
 * and the edge number (numEdge) caller is needed in
 ***************************************************************************************************
 */
uint8 EpmHCaS_GetBufAgTime(const EpmHCaS_stBufCtr_t *stBufCtr,
                           EpmHCaS_BufValEquid_t *BufValEquid,
                           sint32 numEdge,
                           bool stEquidEdge)
{
    sint32 numEdgeRel;
    bool stAgVld;         // Return value from function EpmHCaS_GetBufAngAbs
    bool stTimeVld;       // Return value from function EpmHCaS_GetBufTime
    uint8 retval;	      // Return value of this function

    numEdgeRel = EpmHCaS_CalcNumEdgeRel(stBufCtr, BufValEquid, numEdge, stEquidEdge);

    stAgVld = EpmHCaS_GetBufAngAbs(stBufCtr, &(BufValEquid->phiEdge), numEdgeRel);
    stTimeVld = EpmHCaS_GetBufTime(stBufCtr, &(BufValEquid->tiEdge), numEdgeRel);

    if (stAgVld && stTimeVld)
    {
        // Angle and time value is valid
        retval = AG_AND_TIME_VALID;
    }
    else if (stAgVld && (!stTimeVld))
    {
        // Only angle value is valid
        retval = AG_VALID;
    }
    else if ((!stAgVld) && stTimeVld)
    {
        // Only time value is valid
        retval = TIME_VALID;
    }
    else
    {
        // Angle and/or time value is invalid
        retval = AG_AND_TIME_INVALID;
    }
    return (retval);
}


/**
 ***************************************************************************************************
 * Get angle, time and index of equidistant edge from the buffer
 *
 * detailed description of function:
 *
 * \param   *stBufCtr: pointer to the struct, where the copy of the status-buffer values are saved
 * \param   *BufValEquid: address to the struct where the values of the edge should be written to
 * \param   numEdge: number of the equidistant edge from which the angle is wished
 * \return  which kind of returned value is valid
 * \retval  AG_AND_TIME_VALID: returned angle and time are valid
 * \retval  AG_VALID: returned angle value is valid, time value is invalid
 * \retval  TIME_VALID: returned time value is valid, angle value is invalid
 * \retval  AG_AND_TIME_INVALID: returned values are invalid
 ***************************************************************************************************
 */
uint8 EpmHCaS_GetBufAgTimEquid(const EpmHCaS_stBufCtr_t *stBufCtr,
                               EpmHCaS_BufValEquid_t *BufValEquid,
                               sint32 numEdge)
{
	// Request equidistant edges = TRUE
    return (EpmHCaS_GetBufAgTime(stBufCtr, BufValEquid, numEdge, TRUE));
}

/**
 ***************************************************************************************************
 * Get timestamp of a camshaft-edge (rising or falling edge)
 *
 * detailed description of function: The function returns a time stamp of a certain edge.
 * If the timestamp of a rising edge is wished, stLev must be 0
 * If the timestamp of a falling edge is wished, stLev must be 1
 * If the timestamp of both edges are wished, stLev must be 2
 * With numEdge the ASW describes the edge of which the time is wished. 0 stands for the last, 1
 * for one before,...
 * The last time is the last time at the time then the buffer access was prepared. All new
 * edges (since the preperation of the buffer) couldn't be read. The time is returned in us.
 *
 * \param   *stBufCtr: pointer to the struct, where the copy of the status-buffer values are saved
 * \param   *tiEdge: Address there the value of the time should be written to
 * \param   stLev: Level after the edge
 * \param   numEdge: number of the edge from which the angle is wished
 * \return  value returned is valid or not
 * \retval  TRUE: returned time is valid
 * \retval  FALSE: returned time is not in the buffer or not valid
 ***************************************************************************************************
 */
boolean EpmHCaS_GetBufTimeAtLev(const EpmHCaS_stBufCtr_t *stBufCtr,
                                sint32 *tiEdge,
                                uint8 stLev,
                                sint32 numEdge)
{
    sint32 ctEdge = 0L;
    sint32 ctEdgeFound = 0L;
    sint32 ctEdgeIdx;
    boolean retval = FALSE;

    if (stLev != 2)
    {
        // only rising or falling level must be checked
        // calculate index for last buffer-element
        ctEdgeIdx = (sint32) stBufCtr->ctBufIdx - 1L;
        if (ctEdgeIdx < 0L)
        {
            // check for underflow of index
            ctEdgeIdx += EPMHCAS_NUMBUFSIZE;
        }

        while ( (ctEdgeFound < (numEdge + 1L)   ) &&
                (ctEdge < stBufCtr->ctValidTime )    )
        {
            // search until the edge was found or the valid buffer-entries exceeded
            if (EpmHCaS_Buf [stBufCtr->numCaS] [ctEdgeIdx].stLev != stLev )
            {
                if (ctEdgeFound == numEdge)
                {
                    // the wished edge was found
                    *tiEdge = (sint32) rba_Gtm_Tbu0Ticks2Us(EpmHCaS_Buf[stBufCtr->numCaS]
                                                                       [ctEdgeIdx].tiEdge);
                    retval = TRUE;
                }

                // edge with the correct Level was found - increment found-counter
                ctEdgeFound++;
            }

            // increment ctEdge
            ctEdge++;

            // decrement index for buffer-access
            ctEdgeIdx--;
            if (ctEdgeIdx < 0L)
            {
                // check for underflow of index
                ctEdgeIdx += EPMHCAS_NUMBUFSIZE;
            }
        }
    }
    else
    {
        // both levels are wished - call the normal function
        retval = EpmHCaS_GetBufTime(stBufCtr, tiEdge, numEdge);
    }

    return(retval);
}

/**
 ***************************************************************************************************
 * Copy the absolute angle and level for several edges from the buffer (offset included)
 *
 * detailed description of function: The function returns the angle and the level of the n newest
 * edges from the buffer (where n is given by numEdge).
 *
 * \param   numCaS: number of camshaft for which the buffer access is prepared
 * \param   numEdge: number of the edges to copy
 * \param   *stCpyBuf: address of an array of structs to which the buffer values are copied
 * \return  value returned is valid or not
 * \retval  TRUE: returned angle is valid
 * \retval  FALSE: the copied values are not consistent.
 ***************************************************************************************************
 */
boolean EpmHCaS_CopyBuf(enum EpmHCaS_numCaS_t numCaS,
                        sint32 numEdge,
                        EpmHCaS_CopyBuf_t *stCpyBuf)
{
    sint32 ctTry = 0;
    sint32 ctEdge;
    sint32 ctEdgeOld;
    sint32 numNewEdges;

    sint16 phiEdgeRel;

    sint8  ctValidEdge;
    sint8  ctBufIdx;
    sint8  ctCopy;

    boolean   retval;

    // try to read consistent paramters from the buffer while there is no PCP access
    do
    {
        // inkrement ctTry -> this should be done before the status values are read
        ctTry++;
        // copy variables from the status buffer to the struct stBufCtr -> This variables could
        // be changed from the PCP!
        ctEdgeOld   = EpmHCaS_stBuf[numCaS].ctEdge;
        ctValidEdge = EpmHCaS_stBuf[numCaS].ctValidEdge;
        ctBufIdx    = EpmHCaS_stBuf[numCaS].ctBufIdx;
    }
    // do again if: ctEdge has changed or is negative and the maximum tries are not done yet
    while (((ctEdgeOld != EpmHCaS_stBuf[numCaS].ctEdge)||(EpmHCaS_stBuf[numCaS].ctEdge < 0)) &&
           (ctTry <= EPMHCAS_MAXTRYPREBUF) );

    if ((ctTry <= EPMHCAS_MAXTRYPREBUF) && (ctValidEdge >= numEdge))
    {
        // copy the demanded number of edge values to the temporary buffer
        for( ctCopy = 0; ctCopy < numEdge; ctCopy++ )
        {
            ctBufIdx--;
            if (ctBufIdx < 0L)
            {
                ctBufIdx += (sint8)EPMHCAS_NUMBUFSIZE;
            }

            // write the value to the destination address
            phiEdgeRel = EpmHCaS_Buf [numCaS] [ctBufIdx].phiEdge;

            /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
            stCpyBuf[ ctCopy ].phiEdge  = (phiEdgeRel - EpmSyn_phiOffs) & (sint16)EPM_PHIMAXMSK;

            stCpyBuf[ ctCopy ].stLev    = EpmHCaS_Buf [numCaS] [ctBufIdx].stLev;
        }

        // calculate the number of edges that have been added in the meantime by the PCP
        /* MISRA RULE 37 VIOLATION: ignore signed bit which may be set by the PCP */
        ctEdge      = EpmHCaS_stBuf[numCaS].ctEdge & 0x7FFFFFFFL;
        numNewEdges = ctEdge - ctEdgeOld;

        // the demanded number of edges plus the number of new edges must not exceed the
        // buffer size
        if( (numEdge + numNewEdges) <= EPMHCAS_NUMBUFSIZE )
        {
            retval = TRUE;
        }
        else
        {
            retval = FALSE;
        }
    }
    else
    {
        retval = FALSE;
    }
    return (retval);
}
