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

#ifndef EPMHCRS_SIGBUF_PUB_H_
#define EPMHCRS_SIGBUF_PUB_H_


/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */

/* Return Value of buffer access functions for an error                                           */
#define EPMHCRS_ERROR   1

#define IPO_MSK                 1    // interpolate between increments
#define TAA_MSK                 2    // usage of TAA information
#define GAP_MSK                 4    // usage of gap information
#define LIS_MSK                 8    // allow access to single increments from before driver reset



/* Switch for the desired time resolution                                                         */
typedef enum
{
   resRaw,          /* time is calculted in ticks                                                 */
   resRawHi,        /* time is calculted in ticks (50ns)                                          */
   resRawLow,       /* time is calculted in ticks (400ns)                                         */
   resMicro,        /* time is calculted in microseconds                                          */
   resNano          /* time is calculted in nanoseconds                                           */
}resMode_t;

/* Struct to save angle, timestamps and other additional inforamtions                            */
typedef struct
{
    volatile uint32     tiActv;        /* Timestamps for falling edges                            */
    volatile uint32     agActv;        /* Anglestamps for falling edges                           */
    volatile uint32     tiInactv;      /* Timestamps for rising edges                             */
    volatile sint16     ctInc;         /* Crankshaft data counter                                 */
    volatile sint16     ctIncPos;      /* Crankshaft data counter related to the gap              */
    volatile uint16     stDrv;         /* State of the crankshaft driver                          */
    volatile uint16     sigErr;        /* Signal errors                                           */
    volatile uint8      stInactv;      /* Validity of the rising edge                             */
    volatile uint8      gapNum;        /* Gap number                                              */
    volatile uint8      stRot;         /* Status of the rotation direction                        */
    volatile uint8      stDir;         /* Status of the direction evaluation                      */
    volatile uint8      ctTout;        /* Counter for the timeout                                 */
} EpmHCrS_EdgeInf_t;

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

extern uint8  EpmHCrS_GetTiSeg(sint16 phiAbs, sint16 phiLen, sint16 phiThd, sint32* tiSeg,
                               uint8 stMode, resMode_t resMode);
extern uint8  EpmHCrS_GetBufAry(sint16 numPer, sint32* tiPer, sint16 *idxWr, sint16 *ctInc,
                                uint8 stMode, resMode_t resMode);
extern sint16 EpmHCrS_GetBufAcs(sint16 numPer,sint16 idxBufRdStrt, sint32* tiPer, uint8 stMode, resMode_t resMode);

extern sint16 EpmHCrS_GetAgBufLen(sint16 phiAbs);
extern uint8  EpmHCrS_GetBufSegOBD(sint16 numOld, sint32 *tiDiff, uint32 *tiNew);
extern bool   EpmHCrS_GetCurrBufCont(uint32 *tiActv, uint32 *tiActvPrev, sint16 *ctIncPos, sint16 *ctIncPosPrev, uint8 * stRot);
extern uint8  EpmHCrS_GetBufPer(sint16 numDiff, sint32* tiPer, uint8 stMode, resMode_t resMode);
extern uint8  EpmHCrS_GetBufSegLenMIAP(sint16 phiAbs, sint32 tiSeg, sint16* phiLen, uint8 numTDCMIAP);
extern sint32 EpmHCrS_CalcBufIncPer(void);

extern sint16 EpmHCrS_GetCurrInc(void);

extern uint8 EpmHCrS_GetPlsWidthMeasBufAry(sint16 ctBufRdIdx, sint16 numPer, uint32* plsWidth);
extern uint8 EpmHCrS_GetEdgeInfAry (sint16 idxRd, uint8 numEdge, EpmHCrS_EdgeInf_t *edgeInfPtr);
extern bool EpmHCrS_GetBufPerDAbs(sint32* tiSeg, uint16 diffInc, uint16 startIncAbs);

#endif /* EPMHCRS_SIGBUF_PUB_H_ */
