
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
#include "epmsrv_lib_inf.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#ifndef CRS_MIAP_SY
    #error >>>> 'CRS_MIAP_SY' not defined!
#endif

#define EPM_NUMINCWCY       (EPMHCRS_NUMINC * EPM_NUMCRSREVWCY)
#define EPM_NUMINCHLFWCY    (EPMHCRS_NUMINC * EPM_NUMCRSREVWCY / 2)


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Returns for a given TDC the depending ignition position.
 *
 * This function calculates from a given TDC the depending ignition position and returns it. If the
 * TDC is invalid (not found) 0x0ff is returned to the caller.
 *
 * \param uint8 numTDC for this TDC the ignition position should be found.
 * \retval uint8 ctCyl ignition position for depending TDC.
 * \usedresources Epm_numFireSeg
 ***************************************************************************************************
 */
uint8 EpmSrv_GetCntCyl(uint8 numTDC)
{

    /* ignition position of TDC */
    uint8 ctCyl = 0;

    /*-------------------------------------------------------------------*/
    /*                                                                   */
    /* Search TDC in array                                               */
    /*                                                                   */
    /*-------------------------------------------------------------------*/
    while ((ctCyl < Epm_numCylInt) && (Epm_numFireSeg_C[ctCyl] != numTDC))
    {
        ctCyl++;
    }

    /*-------------------------------------------------------------------*/
    /*                                                                   */
    /* Set ignition position or error depending on search result         */
    /*                                                                   */
    /*-------------------------------------------------------------------*/
    if (ctCyl == Epm_numCylInt)
    {
        ctCyl = MAXUINT8;
    }

    return ctCyl;

}


/**
 ***************************************************************************************************
 * Convert an angle to increments in high resolution.
 *
 * For the given angel the number of increments is calculated. Moreover the diffence angle to the
 * exact increment boundary is given as a positive angle offset.
 *
 * \param sint32 numAg angel value.
 * \param sint16 * numInc number of complete increments for the given angle
 * \param sint16 * phiOffs positive angle offset refering to increment boundary.
 ***************************************************************************************************
 */

void EpmSrv_CnvAg2IncHi(sint32 numAg, sint16 *numInc, sint16 *phiOffs)
{
    sint32  numTmp = numAg * EPM_NUMINCWCY;
    *numInc  = (sint16)(numTmp / EPM_PHIMAX);
    *phiOffs = (sint16)(((numTmp % EPM_PHIMAX) + EPM_NUMINCHLFWCY)/EPM_NUMINCWCY);
}


/**
 ***************************************************************************************************
 * Convert absolute angle to absolute number of increments.
 *
 * This function converts an absolute angle that refers to TDC1 (TDC1 = 0 deg) to a number of
 * increments that refers to increment position zero. The increment position zero precedes TDC1 with
 * an angle given in EpmSyn_phiOffs.
 *
 * \param sint16 phiAbs absolute angel refering to TDC1.
 * \retval sint16 absolut number of increments refering to increment position zero.
 ***************************************************************************************************
 */
sint16 EpmSrv_CnvAg2IncAbs( sint16 phiAbs )
{

    sint32 phiTmp;

    /* MISRA RULE 37 VIOLATION: angle overflow */
    phiTmp = (phiAbs + EpmSyn_phiOffs) & EPM_PHIMAXMSK; /* add the offset and scale to angle range*/

    phiTmp = phiTmp * EPMSRV_FACAG;                   /* convert angle to increments */

    phiTmp += 0x8000L;                               /* round to one tooth */
    phiTmp = SrvB_Div32(phiTmp, 0x10000L);

    return( (sint16)phiTmp );

}

/*
 ***************************************************************************************************
 * Convert absolute angle to count of increments relating to the zero-point of the angle clock.
 * The function provides always the lower crankshaft increment and
 * not the nearest one located to the input angle.
 *
 * \param sint16 phiAbs absolute angle relating to the zero point of the engine system.
 * \retval sint16 count of increments relating to the zero-point of the angle clock.
 ***************************************************************************************************
 */
uint8 EpmSrv_CnvAgAbs2IncLo(sint16 phiAbs)
{
    sint16 phiRel;
    uint8 ctIncLo;

    /* MISRA RULE 37 VIOLATION: angle overflow */
    phiRel = (phiAbs + EpmSyn_phiOffs) & EPM_PHIMAXMSK; /* calculate the relative angle */
     /* convert angle to increment, take here the lower increment and NOT THE NEAREST one */
    ctIncLo = SrvB_Div16((phiRel * EPMSRV_FACAG), 0x10000L);

    return(ctIncLo);
}



/**
 ***************************************************************************************************
 * Convert absolute number of increments to absolute angle value.
 *
 * This function converts an absolute number of increments that refers to increment position zero to
 * an angle value that refers to zero position. The increment position zero precedes TDC1 with
 * an angle given in Epm_Ini.
 *
 * \param sint32 ctInc absolute number of increments refer to increment position zero.
 * \retval sint16 absolut angle value that refers to zero position of angle system.
 ***************************************************************************************************
 */
sint16 EpmSrv_CnvInc2AgAbs( sint32 ctInc )
{

    sint32 phiTmp;


    phiTmp = ctInc * 0x10000L;                       /* round integer */
    phiTmp += (EPMSRV_FACAG / 2);

    phiTmp = SrvB_Div32(phiTmp, EPMSRV_FACAG);       /* convert increments to angle */

    /* MISRA RULE 37 VIOLATION: angle overflow */
    /* sub the offset and scale to angle range*/
    phiTmp = (phiTmp - EpmSyn_phiOffs) & (sint32)EPM_PHIMAXMSK;

    return( (sint16)phiTmp );

}



/**
 ***************************************************************************************************
 * Convert angle and time to an angle
 *
 * This function converts an angle and time segment duration to a new absolute angle position.
 * There are 2 different possible strategies to calculate the new angle
 * - EDC16-like: conversion over last increment time
 * - EDC17-like: multipoint increment angle prediction
 *
 * \param  phiBase  Absolute angle base.
 * \param  tiSeg    The segment duration (in micro seconds) for the angle segment length
 *                  calculation.
 *                  The segment length starts at phiBase and point to the past for positive
 *                  values.
 *                  The segment length starts at phiBase and point to the future for
 *                  negative values.
 * \param  *phiSeek Pointer to the desire angle. phiSeek = phiBase - phiLen.
 * \param  stgy     Strategy that should be used to calculate the new angle.
 *                  EPMSRV_CNVAGT2AG_EXTP    - last increment extrapolation
 *                  EPMSRV_CNVAGT2AG_MIAP    - multi point increment angle prediction
 *
 * \return Function return state
 * \retval 0 the new angle position could be computed, *phiSeek is valid.
 * \retval 1 the angle position *phiSeek is not valid because segment boundaries are outside of
 *           the valid buffers entries e.g. at the start, the buffer is not yet filled
 *           completely.
 ***************************************************************************************************
 */

uint8 EpmSrv_CnvAgT2Ag( sint16 phiBase, sint32 tiSeg, sint16 *phiSeek, uint8 stgy)
{
    sint16  phiLen;     // angle difference
    uint8   ret = 0;    // function return
    #if (CRS_MIAP_SY == 1)
    uint8   numTDCMIAP; // Number of TDC for Multi Point Increment Prediction
    #endif

    if (stgy == EPMSRV_CNVAGT2AG_EXTP)
    {
        // strategy of EDC16: conversion over last increment-time
        phiLen = SrvB_MulDiv16( tiSeg,
                                EPMSRV_CNVINC2AG(1L),
                                (EpmHwe_CnvTimeClockTicks2US((uint32)EpmHCrS_tiIncPer)));
         // messpoint
        EpmSrv_stCnvAgT2Ag_mp = EPMSRV_EXTRAPOLATION;
    }
    #if (CRS_MIAP_SY == 1)
    else if (stgy == EPMSRV_CNVAGT2AG_MIAP)
    {
        if (EMERGENCY_MODE == EpmHAgClk_Gen_GetAgClkMode())
        {
            // crankshaft signal buffer timestamps are invalid
            // error!
            ret    = EPMHCRS_ERROR;
            phiLen = 0;
            // messpoint
            EpmSrv_stCnvAgT2Ag_mp = EPMSRV_ERRORCRS;
        }
        else
        {
            // EpmHCrS_stSigMode != TIMERMODE
            // crankshaft signal buffer timestamps are valid

            // check the application label
            if (EpmSrv_numTDCMIAP_C > Epm_numCylInt)
            {
                // 720 Degree angle base
                numTDCMIAP = Epm_numCylInt;
            }
            else
            {
                // angle base num of TDC's backwards
                numTDCMIAP = EpmSrv_numTDCMIAP_C;
            }
            // Transformation angle & time to anle
            phiLen = 0;
            ret = EpmHCrS_GetBufSegLenMIAP( phiBase, tiSeg, &phiLen, numTDCMIAP);
            if (ret == EPMHCRS_ERROR)
            {
                // check the application label
                if (EpmSrv_numTDCMIAPStrt_C > Epm_numCylInt)
                {
                    // 720 Degree angle base
                    numTDCMIAP = Epm_numCylInt;
                }
                else
                {
                    // angle base num of TDC's backwards
                    numTDCMIAP = EpmSrv_numTDCMIAPStrt_C;
                }
                phiLen = 0;
                ret = EpmHCrS_GetBufSegLenMIAP( phiBase, tiSeg, &phiLen, numTDCMIAP);
                if (ret == EPMHCRS_ERROR)
                {
                    // messpoint
                    EpmSrv_stCnvAgT2Ag_mp = EPMSRV_ERRORMIAP;
                }
                else
                {
                    // messpoint
                    EpmSrv_stCnvAgT2Ag_mp = numTDCMIAP;
                }
            }
            else
            {
                // messpoint
                EpmSrv_stCnvAgT2Ag_mp = numTDCMIAP;
            }
        }
    }
    #endif
    else
    {
        // error!
        ret    = EPMHCRS_ERROR;
        phiLen = 0;
        // messpoint
        EpmSrv_stCnvAgT2Ag_mp = EPMSRV_ERRORSTGY;
    }

    /* MISRA RULE 37 VIOLATION: angle overflow */
    *phiSeek = (phiBase - phiLen) & (sint16) EPM_PHIMAXMSK;

    return( ret );
}

/**
 ***************************************************************************************************
 * Returns the predecessor ignition position of the current one given in ctCyl.
 *
 * This function calculate the predecessor ignition position of the current value given in
 * ctCyl. If the current position is zero the maximum number of cylinders - 1 is returned.
 *
 * \param uint8 ctCyl number of ignition position for which the predecessor should be returned.
 * \retval uint8 predecessor of ctCyl.
 ***************************************************************************************************
 */
uint8 EpmSrv_GetLstCyl(uint8 ctCyl)
{
    return ( (ctCyl == 0) ? (Epm_numCylInt - 1) : (ctCyl - 1) );
}

/**
 ***************************************************************************************************
 * Returns the successor ignition position of the current one given in ctCyl.
 *
 * This function calculate the successor ignition position of the current value given in
 * ctCyl. If the current position is maximum number of cylinders - 1 zero is returned.
 *
 * \param uint8 ctCyl number of ignition position for which the successor should be returned.
 * \retval uint8 successor of ctCyl.
 ***************************************************************************************************
 */
uint8 EpmSrv_GetNxtCyl(uint8 ctCyl)
{
    return ( (ctCyl == (Epm_numCylInt - 1)) ? 0 : (ctCyl + 1) );
}

/**
 ***************************************************************************************************
 * Convert an angle to increments.
 *
 * For the given angle the number of increments is calculated.
 *
 * \param sint16 agDiff angle value.
 * \retval sint16 number of increments
 ***************************************************************************************************
 */
sint16 EpmSrv_CnvAg2Inc(sint16 agDiff)
{
    sint32 phiTmp;

    phiTmp = agDiff * EPMSRV_FACAG;     /* convert angle to increments */

    if( phiTmp > 0L )                   /* positive input value */
    {
        phiTmp += 0x8000L;
    }
    else if (phiTmp < 0L )              /* negative input value*/
    {
        phiTmp -= 0x8000L;
    }
    else
    {
        /* do nothing and return 0 if phiTmp = 0 */
    }
    return (SrvB_Div16 (phiTmp, 0x10000));
}

/**
 ***************************************************************************************************
 * Convert increments to an angle.
 *
 * For the given number of increments an angle is calculated.
 *
 * \param sint16 numInc number of increments.
 * \retval sint16 calculated angel.
 ***************************************************************************************************
 */
sint16 EpmSrv_CnvInc2Ag(sint16 numInc)
{
    sint32 phiTmp;

    phiTmp = numInc * 0x10000;       /* round integer */
    if (phiTmp > 0L)                    /* for positive value: */
    {
        phiTmp += (EPMSRV_FACAG / 2);
    }
    else if (phiTmp < 0L)               /* for negative value: */
    {
        phiTmp -= (EPMSRV_FACAG / 2);
    }
    else
    {
        /* do nothing and return 0 increments */
    }

    return (SrvB_Div16 (phiTmp, EPMSRV_FACAG)); /* convert increments to angle and return*/

}

/**
 ***************************************************************************************************
 * Compares a value "x" with lower and upper limit "min" and "max".
 *
 * Returns TRUE if "x" is between "min" and "max" or equal "max", else returns FALSE.
 *
 * \param min lower border
 * \param x   value to be checked if inside range
 * \param max upper border
 * \retval state if x is between min and max
 ***************************************************************************************************
 */
bool EpmSrv_IntervLOpen(sint16 min, sint16 x, sint16 max)
{
    bool ret = FALSE;

    if (min > max)
    {
        // min value is greater as max value -> overflow in range occured, check if x is bigger
        // as max value or x is smaller as min value.
        if ( (x > min) || (x <= max) )
        {
            ret = TRUE;
        }
    }
    else
    {
        // no overflow - check if x is between min and max value
        if ( (x > min) && (x <= max) )
        {
            ret = TRUE;
        }
    }
    return(ret);
}

/**
 ***************************************************************************************************
 * Compares a value "x" with lower and upper limit "min" and "max".
 *
 * Returns TRUE if "x" is between "min" and "max" or equal "min", else returns FALSE.
 *
 * \param min lower border
 * \param x   value to be checked if inside range
 * \param max upper border
 * \retval state if x is between min and max
 ***************************************************************************************************
 */
bool EpmSrv_IntervROpen(sint16 min, sint16 x, sint16 max)
{
    bool ret = FALSE;

    if (min > max)
    {
        // min value is greater as max value -> overflow in range occured, check if x is bigger
        // as max value or x is smaller as min value.
        if ( (x >= min) || (x < max) )
        {
            ret = TRUE;
        }
    }
    else
    {
        // no overflow - check if x is between min and max value
        if ( (x >= min) && (x < max) )
        {
            ret = TRUE;
        }
    }
    return(ret);
}


/**
 ***************************************************************************************************
 * Compares a value "x" with lower and upper limit "min" and "max".
 *
 * Returns TRUE if x is between or equal both limits, returns FALSE else .
 *
 * \param min lower border
 * \param x   value to be checked if inside range
 * \param max upper border
 * \retval state if x is between min and max
 ***************************************************************************************************
 */
bool EpmSrv_IntervClsd(sint16 min, sint16 x, sint16 max)
{
    bool ret = FALSE;

    if (min > max)
    {
        // min value is greater as max value -> overflow in range occured, check if x is bigger
        // as max value or x is smaller as min value.
        if ( (x >= min) || (x <= max) )
        {
            ret = TRUE;
        }
    }
    else
    {
        // no overflow - check if x is between min and max value
        if ( (x >= min) && (x <= max) )
        {
            ret = TRUE;
        }
    }
    return(ret);
}

/**
 ***************************************************************************************************
 * Converts time to angle.
 *
 * Input for this function are time and speed. Under consideration of both time and speed an
 * depending angle is calculated. The output is the a normalized angle value.
 *
 * The formula is:
 *
 *
 *      ag =  tiDiff * nEng * EPM_N_RES_FL * ANGLE_RES_FL * 360
 *                                           ------------------
 *                                            FAC_USEC_TO_RPM
 *
 *                 ( 1 )         ( 2 )             ( 3 )
 *
 * ( 1 ) : the physical part to calculate an angle from time and speed
 * ( 2 ) : to change from internal resolution of engine speed to physical resolution rpm
 * ( 3 ) : to change from unit us to deg/rpm
 *
 * Part (2) and (3) calculate with system-constants that are partly floating values. The system
 * constants must be multiplied/divided in one part. After this it must be converted to an integer
 * value. If this is done so, the compiler calculates offline an integer value and the uC doesn't
 * use real-values.
 *
 * \param sint32 tiDiff time difference for that the angle should be calculated (time in us)
 * \param sint16 nEng actual engine speed
 * \retval sint16 calculated angle
 ***************************************************************************************************
 */

sint16 EpmSrv_CnvT2Ag(sint32 tiDiff,sint16 nEng)
{
    return (SrvB_MulDiv16(tiDiff, (sint32)(nEng), (sint32)((real32)FAC_USEC_TO_RPM / (ANGLE_RES_FL * EPM_N_RES_FL * 360.0f))));
}



/**
 ***************************************************************************************************
 * Converts angle to time.
 *
 * Input for this functions are angle and speed. Under consideration of both angle and speed a
 * depending time is calculated. The output is the a normalized time in 1 bit/microsec.
 * The user has to take care for correct parameters otherwise strange results will return.
 *
 * The formula is:
 *
 *            agDiff     1                     1
 *      ti =  ------ * ------------ * ----------------------
 *             nEng    EPM_N_RES_FL     360 * ANGLE_RES_FL
 *                                      ------------------
 *                                        FAC_USEC_TO_RPM
 *
 *            ( 1 )       ( 2 )                ( 3 )
 *
 * ( 1 ) : the physical part to calculate a time from angle and speed
 * ( 2 ) : to change from internal resolution of engine speed to physical resolution rpm
 * ( 3 ) : to change from unit deg/rpm to us
 *
 * Part (2) and (3) calculate with system-constants that are partly floating values. The system
 * constants must be multiplied/divided in one part. After this it must be converted to an integer
 * value. If this is done so, the compiler calculates offline an integer value and the uC doesn't
 * use real-values.
 *
 * \param sint16 agDiff angle difference for that the time should be calculated.
 * \param sint16 nEng actual speed.
 * \retval sint32 calculated time.
 ***************************************************************************************************
 */

sint32 EpmSrv_CnvAg2T(sint16 agDiff,sint16 nEng)
{
    sint32 tiTmp;

    if (nEng > 0)
    {
        tiTmp =( ( (sint32) agDiff *
                  ((sint32)FAC_USEC_TO_RPM / (sint32)(360.0f * ANGLE_RES_FL * EPM_N_RES_FL) ) ) /
                (sint32) nEng                                                                     );
    }
    else
    {
        tiTmp = MAXSINT32;
    }

    return tiTmp;
}


/**
 ***************************************************************************************************
 * Modulo operation for angle values.
 *
 * This function calculates the modulo of an angle with the maximum angle value.
 *
 * \param sint32 Angle to which the Mod has to be calculated.
 * \retval sint16 The result of modulo operation ( The remaining angle. )
 ***************************************************************************************************
 */

sint16 EpmSrv_ModuloAg(sint32 phiDiff)
{
    while( phiDiff >= (sint32)EPM_PHIMAXMSK )
    {
        phiDiff -= (sint32)(EPM_PHIMAX);
    }

    while( phiDiff < 0L )
    {
        phiDiff += (sint32)(EPM_PHIMAX);
    }

    return( (sint16)phiDiff );
}

/**
 ***************************************************************************************************
 * Difference calculation between 2 angles.
 *
 * This function calculates the difference between 2 angles.
 * In case agDif is bigger/smaller than (+EPM_PHIMAX/2)/(-EPM_PHIMAX/2) a "wrap around" is done
 *
 *  -------|------------------------|------------------------|--------------------->
 *    -EPM_PHIMAX/2                 0                     EPM_PHIMAX/2             agDif
 * 
 * param ag1: angle 1
 * param ag2: angle 2
 * return agDif: difference angle
 ***************************************************************************************************
 */
sint16 EpmSrv_CalcAgDif(sint16 ag1, sint16 ag2)
{
	sint16 agDif;

	agDif = ag1 - ag2;

    if (agDif >= (EPM_PHIMAX / 2))
    {
        agDif = (agDif - EPM_PHIMAX);
    }
	else  if(agDif < (-EPM_PHIMAX / 2))
    {
        agDif = (agDif + EPM_PHIMAX);
    }
    else
    {
        //do nothing, for MISRA
    }

	return(agDif);
}