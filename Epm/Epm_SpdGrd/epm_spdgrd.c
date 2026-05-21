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
 * calculation of diff.-enginespeed, enginespeed-gradient and filtered enginespeed-gradient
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
#include "epm_spdgrd_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#ifndef EPM_MEASURE_SY
    #error >>>> 'EPM_MEASURE_SY' not defined!
#elif (EPM_MEASURE_SY < 0) || (EPM_MEASURE_SY > 2)
    #error >>>> 'EPM_MEASURE_SY' is outside of range 0 .. 2!
#endif

#ifndef EPM_TDCDSTCLB_SC
    #error >>>> 'EPM_TDCDSTCLB_SC' not defined!
#endif
#ifndef NUMCYLMAX_SY
    #error >>>> 'NUMCYLMAX_SY' not defined!
#endif
#ifndef EPM_HIRESLSEGLENCAL_SC
    #error >>>> 'EPM_HIRESLSEGLENCAL_SC' not defined!
#endif


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

typedef struct
{
    uint32  tiMidSeg[EPM_SPDGRD_BUF_MAX];
    sint32  nEng[EPM_SPDGRD_BUF_MAX];
    uint8   ctBufLvl;
    uint8   idxBuf;
} Epm_SpdGrd_Buf_t;

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__epm__nsync__RAM__x32__START
static sint32 Epm_dnEngFltAcc;

static sint32 Epm_dnEngAvgFltAcc;
static sint32 Epm_tiSpdGrdWCycle;
static sint32 Epm_tiSpdGrdSegLast [NUMCYLMAX_SY];
__PRAGMA_USE__epm__nsync__RAM__x32__END

__PRAGMA_USE__epm__nsync__RAM__x16__START
static sint16 Epm_nEngOldS0;
static sint16 Epm_nEngOldS1;
static sint16 Epm_nSpdGrdLast [NUMCYLMAX_SY];
__PRAGMA_USE__epm__nsync__RAM__x16__END



/** Buffer for calculation of Epm_dnEngHiRes
    - index0  :  S_0 (FIRST), S_0_H
    - index1  :  S_1 (FIRST),                 **/
Epm_SpdGrd_Buf_t Epm_SpdGrd_Buf[2];

/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */
static void Epm_SpdGrdHiRes(uint8 numInt);
/**
 ***************************************************************************************************
 * init calculation of diff.-enginespeed, enginespeed-gradient and filtered enginespeed-gradient
 *
 * The process initializes the variables that are needed for calculation of exported values of
 * epm_spdgrd
 *
 ***************************************************************************************************
 */
void Epm_SpdGrd_Proc_SyncIni(void)
{
    sint32      ctTdc;
    uint8       numBuf;

    if (!SrvB_GetBit(EpmSeq_numIntTyp, EPMSEQ_RESYNCUPPERLVL_POS))
    {
        // initialize PT1 filters
        SrvX_PT1SetState ( &Epm_dnEngFltAcc, 0);
        SrvX_PT1SetState ( &Epm_dnEngAvgFltAcc, 0);

        // variables for calculation of diff.-enginespeed, enginespeed-gradient and filtered
        // eginespeed-gradient
        Epm_nEngOldS0 = 0;            // variable for enginespeed at last S0-Synchro-Interrupt
        Epm_nEngOldS1 = 0;            // variable for enginespeed at last S1-Synchro-Interrupt

#if (EPM_MEASURE_SY > 0)
        Epm_nEngOldS0_mp = Epm_nEngOldS0;
        Epm_nEngOldS1_mp =  Epm_nEngOldS1;
#endif

        // exported values of function epm_spdgrd
        Epm_nEngDiff    = 0;        // variable for diff.-enginespeed
        Epm_dnEng       = 0;        // variable for enginespeed-gradient
        Epm_dnEngFlt    = 0;        // variable for filtered enginespeed-gradient

        Epm_dnEngHiRes = 0;          // variable for engine speed-gradient

        for (numBuf = 0; numBuf < 2; numBuf++)
        {
            Epm_SpdGrd_Buf[numBuf].idxBuf   = 0;
            Epm_SpdGrd_Buf[numBuf].ctBufLvl = 0;
        }

        Epm_nEngDiffAvg = 0;        // variable for diff.-enginespeed
        Epm_dnEngAvg    = 0;        // variable for enginespeed-gradient
        Epm_dnEngAvgFlt = 0;        // variable for filtered enginespeed-gradient

        // clear all last segment times
        for (ctTdc = 0; ctTdc < Epm_numCyl; ctTdc++)
        {
            Epm_nSpdGrdLast [ctTdc]         = 0;
            Epm_tiSpdGrdSegLast [ctTdc]     = 0L;
        }

        Epm_tiSpdGrdWCycle              = 0L;
    }
}

/**
 ***************************************************************************************************
 * calculate diff.-enginespeed, enginespeed-gradient and filtered enginespeed-gradient
 *
 * Type: Process
 *
 * The process calculates depending on the angel-synchronous interrupttype (S0, S0-FIRST,
 * S0-FIRST-START, S1, S1-FIRST and S1-FIRST-START) the exported values
 *    - Epm_nEngDiff
 *    - Epm_dnEng
 *    - Epm_dnEngFlt
 *
 ***************************************************************************************************
 */

void Epm_SpdGrd_Syn_Proc(void)
{

    // for calculation of diff.-enginespeed, enginespeed-gradient and filtered enginespeed-gradient
    // full sychronisation is necessary
    if (Epm_stSync == EPM_FULL_SYNC)
    {
        #if (EPM_TDCDSTCLB_SC == 1)
        if ( (EpmSeq_numInt == S_0) || (EpmSeq_numInt == S_0_H) )
        #else
        if (EpmSeq_numInt == S_0)
        #endif
        {
            //*-------------------------------------------------------------------------------------
            //* calculate the standard speed gradient
            //*-------------------------------------------------------------------------------------
            // if this is the 1st S0-Synchro-Interrupt, and the 1st angelsynchronous interrupt after
            // enginestart or loss of synchronisation was the S1-FIRST- or S1-FIRST-START-Interrupt,
            // then no enginespeed was saved to Epm_nEngOldS0 yet. In this case no diff-enginespeed,
            // enginespeed-gradient and filtered enginespeed-gradient can be calculated
            if (Epm_nEngOldS0 != 0)
            {
                // calculate diff.-enginespeed between current and last S0-Synchro-Interrupt
                Epm_nEngDiff = Epm_nEng - Epm_nEngOldS0;

                // calculate enginespeed-gradient for last Segment between current and last
                // S0-Synchro-Interrupt (divide diff-enginespeed by last crankshaft-segmenttime[s])
                // Epm_dnEng = Epm_nEngDiff / (EpmCrS_tiSeg / 1000000);
                // sint16 SrvB_MulDiv16(sint32 x, sint32 y, sint32 z) = (x*y)/z
                Epm_dnEng = SrvB_MulDiv16((sint32) Epm_nEngDiff, 1000000, EpmCrS_tiSeg);

                // calculate filtered enginespeed-gradient for last Segment between current and last
                // S0-Synchro-Interrupt by low-pass-filtering the current enginespeed-gradient
                Epm_dnEngFlt = SrvX_PT1S16(Epm_dnEng, &Epm_dnEngFltAcc, Epm_tiSpdGrdFlt_C,
                                           EpmCrS_tiSeg);
            }

            // save current enginespeed Epm_nEng to local variable Epm_nEngOldS0 for calculations in
            // next S0-Synchro-Interrupt
            Epm_nEngOldS0 = Epm_nEng;

            //*-------------------------------------------------------------------------------------
            //* calculate the averaged speed gradient
            //*-------------------------------------------------------------------------------------
            // Update working cycle time
            Epm_tiSpdGrdWCycle             += EpmCrS_tiSeg - Epm_tiSpdGrdSegLast [Epm_ctCyl];
            Epm_tiSpdGrdSegLast [Epm_ctCyl] = EpmCrS_tiSeg;

            if (Epm_nSpdGrdLast [Epm_ctCyl] == 0)
            {
                // no complete working cycle for this cylinder has passed
                Epm_nSpdGrdLast [Epm_ctCyl] = Epm_nEng;
            }
            else
            {
                // complete working cycle for this cylinder, calculate the speed difference of the
                // current engine speed and the engine speed of this cylinder one workcycle ago.
                Epm_nEngDiffAvg     = Epm_nEng - Epm_nSpdGrdLast [Epm_ctCyl];

                // calculate the averaged speed gradient
                Epm_dnEngAvg        = SrvB_MulDiv16 ((sint32) Epm_nEngDiffAvg, 1000000,
                                                     Epm_tiSpdGrdWCycle);

                // calulate the PT1 filtered averaged speed gradient
                Epm_dnEngAvgFlt     = SrvX_PT1S16(Epm_dnEngAvg,         // unfiltered value
                                                  &Epm_dnEngAvgFltAcc,  // status var. of the filter
                                                  Epm_tiSpdGrdAvgFlt_C, // reciprocal time constant
                                                  EpmCrS_tiSeg);


                Epm_nSpdGrdLast [Epm_ctCyl] = Epm_nEng;
            }
        }

        else if (EpmSeq_numInt == S_1)
        {
            //*-------------------------------------------------------------------------------------
            //* calculate the standard speed gradient
            //*-------------------------------------------------------------------------------------
            // if this is the 1st S1-Synchro-Interrupt, and the 1st angelsynchronous interrupt after
            // enginestart or loss of synchronisation was the S0-FIRST- or S0-FIRST-START-Interrupt,
            // then no enginespeed was saved to Epm_nEngOldS1 yet. In this case no diff-enginespeed,
            // enginespeed-gradient and filtered enginespeed-gradient can be calculated
            if (Epm_nEngOldS1 != 0)
            {
                // calculate diff.-enginespeed between current and last S1-Synchro-Interrupt
                Epm_nEngDiff = Epm_nEng - Epm_nEngOldS1;

                // calculate enginespeed-gradient for last Segment between current and last
                // S1-Synchro-Interrupt (divide diff-enginespeed by last crankshaft-segmenttime[s])
                // Epm_dnEng = (Epm_nEngDiff * 1000000) / EpmCrS_tiSeg
                // sint16 SrvB_MulDiv16(sint32 x, sint32 y, sint32 z) = (x*y)/z
                Epm_dnEng = SrvB_MulDiv16((sint32) Epm_nEngDiff, 1000000, EpmCrS_tiSeg);

                // calculate filtered enginespeed-gradient for last Segment between current and last
                // S1-Synchro-Interrupt by low-pass-filtering the current enginespeed-gradient
                Epm_dnEngFlt = SrvX_PT1S16(Epm_dnEng, &Epm_dnEngFltAcc, Epm_tiSpdGrdFlt_C,
                                           EpmCrS_tiSeg);
            }

            // save current enginespeed Epm_nEng to local variable Epm_nEngOldS1 for calculations in
            // next S1-Synchro-Interrupt
            Epm_nEngOldS1 = Epm_nEng;
        }

        else if ( (EpmSeq_numInt == S_0_FIRST) || (EpmSeq_numInt == S_0_FIRST_START) )
        {
            // if the 1st angelsynchronous interrupt after enginestart or loss of synchronisation is
            // the S0-FIRST- or S0-FIRST-START-Interrupt, then save the current enginespeed Epm_nEng
            // to local variable Epm_nEngOldS0
            Epm_nEngOldS0 = Epm_nEng;
        }

        else if ( (EpmSeq_numInt == S_1_FIRST) || (EpmSeq_numInt == S_1_FIRST_START) )
        {
            // if the 1st angelsynchronous interrupt after enginestart or loss of synchronisation is
            // the S1-FIRST- or S1-FIRST-START-Interrupt, then save the current enginespeed Epm_nEng
            // to local variable Epm_nEngOldS1
            Epm_nEngOldS1 = Epm_nEng;
        }
        else
        {
            // for Misra
        }

        if (Epm_stOpMode != EPM_MODE_BACKUP_CRS)
        {
            /* Calculate Engine speed gradient using Epm_nEngHiRes and EpmCrS_tiSegHiRes in the Normal mode */
            Epm_SpdGrdHiRes(EpmSeq_numInt);
        }
#if (CRS_BACKUP_SY > 0)
        else
        {
            /* BACKUP MODE - calculate from Epm_dnEng */
            /* Epm_dnEngHiRes = (Epm_dnEng * (0.5/0.125))  */
            Epm_dnEngHiRes = (sint32)SrvB_Mul32(Epm_dnEng, 4);
        }
#endif
    }

#if (EPM_MEASURE_SY > 0)
    Epm_nEngOldS0_mp = Epm_nEngOldS0;
    Epm_nEngOldS1_mp = Epm_nEngOldS1;
#endif
}


static void Epm_SpdGrdHiRes(uint8 numInt)
{
    sint32 tiMidSeg2Curr;
    sint32 nEngDiff;
    sint32 tiLst;
    uint32 tiDiff;
    uint8  idx;
    uint8  numBuf;
    uint8  numIntrvl;
    sint8  idx_prev;
	sint16 EpmCrS_phiSegPos;
	
    /* load last time stamp of the previous crankshaft edge */
    EpmHCrS_GetIncTransRaw(&tiLst);

    if (EpmCrS_phiSegPos != 0)
    {
        /* Calculate the time between current point(EpmSyn_phiInt) to start of the speed segment (offset = EpmCrS_phiSegPos) */
        if (EpmHCrS_GetBufSegRaw( EpmSyn_phiInt, EpmCrS_phiSegPos, &tiMidSeg2Curr) == EPMHCRS_ERROR)
        {
            tiMidSeg2Curr = 0;
        }
    }
    else
    {
        /* The speed segment start at EpmSyn_phiInt */
        tiMidSeg2Curr = 0;
    }

    /* Calculate the time difference between the middle of the segment to current point */
    tiMidSeg2Curr = tiMidSeg2Curr + (EpmCrS_tiSegHiRes/2);

    /* update current speed and time stamp to the Buffer
       - Select the buffer that should be used of calculation of Epm_dnEngHiRes */


    if ((numInt == S_0) || (numInt == S_0_FIRST) || (numInt == S_0_FIRST_START)
#if (EPM_TDCDSTCLB_SC == 1)
    || (numInt == S_0_H)
#endif
    )
    {
        numBuf = 0;
    }
    else
    {
        numBuf = 1;
    }

    /* store time stamp of the middle of the segment and segment speed */
    idx   = Epm_SpdGrd_Buf[numBuf].idxBuf;
    Epm_SpdGrd_Buf[numBuf].tiMidSeg[idx] = ((uint32)(tiLst - tiMidSeg2Curr) & EPMHCRS_SIGBUF_TIMAX);
    Epm_SpdGrd_Buf[numBuf].nEng[idx]     = Epm_nEngHiRes;

    /* update the index to the buffer */
    if(idx == (EPM_SPDGRD_BUF_MAX - 1))
    {
        /* Reset the index, if index has reached max value*/
        Epm_SpdGrd_Buf[numBuf].idxBuf = 0;
    }
    else
    {
        Epm_SpdGrd_Buf[numBuf].idxBuf = idx + 1;
    }

    /* Increment buffer fill level */
    if ( Epm_SpdGrd_Buf[numBuf].ctBufLvl < EPM_SPDGRD_BUF_MAX)
    {
        Epm_SpdGrd_Buf[numBuf].ctBufLvl++;
    }

    /* Calculation of Engine speed gradient only possible if two or more calculation points exists */
    if ( Epm_SpdGrd_Buf[numBuf].ctBufLvl >= 2)
    {
        /* Calculate the interval over which the Engine speed gradient should be calculated */
        #if(EPM_HIRESLSEGLENCAL_SC == 1)
		if ((Epm_nEngHiRes <= Epm_nSwtGrdCalcIntrv_C))
        {
            numIntrvl = 1;
        }
        else if (Epm_numIntrvLngth_C >= 1)
        {
            numIntrvl =  SrvB_Min_U8(Epm_numIntrvLngth_C, (Epm_SpdGrd_Buf[numBuf].ctBufLvl - 1));
        }
        else
		#endif
        {
            numIntrvl = 1;
        }

        /* update the previous calculation point */
        idx_prev = (sint8)(idx - numIntrvl);
        if (idx_prev < 0)
        {
            idx_prev += (sint8)EPM_SPDGRD_BUF_MAX;
        }

        nEngDiff = (Epm_SpdGrd_Buf[numBuf].nEng[idx] -Epm_SpdGrd_Buf[numBuf].nEng[idx_prev]);
        tiDiff   = ((Epm_SpdGrd_Buf[numBuf].tiMidSeg[idx] - Epm_SpdGrd_Buf[numBuf].tiMidSeg[idx_prev]) & EPMHCRS_SIGBUF_TIMAX);

        /* calculate the engine speed gradient over the calibrated interval */
        Epm_dnEngHiRes = (sint32)SrvB_MulDiv32(nEngDiff, 20000000, (sint32)tiDiff);
    }
}
