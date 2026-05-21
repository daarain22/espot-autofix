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

#ifndef _EPMHCAS_SIGBUF_PROT_H
#define _EPMHCAS_SIGBUF_PROT_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
 #include "epmhcas_auto_prot.h"
/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */


/* struct to save data of the edges. For each edge the time, the angle and the level before the
   edge is saved */
typedef struct
{
    uint32 tiEdge;
    sint16 phiEdge;
    uint8  stLev;
} EpmHCaS_Buf_t;


/* struct to store the status of the camshaft. For each camshaft one instance is build.
   The value in ctEdge could be negative. This happens during the PCP-channel is activated and
   modifies the values. Bit 16 of this counter is used as semaphore-variable */
typedef struct
{
    sint32 ctEdge;
    uint8  stSig;
    sint8  ctBufIdx;
    sint8  ctValidTime;
    sint8  ctValidEdge;
    uint8  stCurLev;
    sint8  ctEdgeWcy;
} EpmHCaS_stBuf_t;


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* the following values are only for use within this module. To access this values the corresponding
   functions must be used - otherwise it could happen, that the read data is not valid! */
extern volatile EpmHCaS_Buf_t       EpmHCaS_Buf             [NUMCASMAX] [EPMHCAS_NUMBUFSIZE];
extern volatile EpmHCaS_stBuf_t     EpmHCaS_stBuf           [NUMCASMAX];

/// EpmHCaS_stActEdge: Specifies the edge at which the CaS-Buffer is updated
/// 0: falling Edge; 1: rising Edge; 2: both Edges
extern uint8 EpmHCaS_stActEdge[NUMCASMAX];


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
extern boolean EpmHCaS_GetSigErr(enum EpmHCaS_numCaS_t numCaS);

extern sint8 EpmHCaS_CalcCtEdgeAbsPos(enum EpmHCaS_numCaS_t numCaS,
                                      sint8 ctEdgeWcy);

extern void EpmHCaS_ResetSigErr(enum EpmHCaS_numCaS_t numCaS);

extern void EpmHCaS_ResetCtValidEdge(enum EpmHCaS_numCaS_t numCaS);

extern void EpmHCaS_ResetCtValidTime(enum EpmHCaS_numCaS_t numCaS);

extern sint8 EpmHCaS_GetCtEdgeWcy(const EpmHCaS_stBufCtr_t *stBufCtr);

/* _EPMHCAS_SIGBUF_PROT_H */
#endif
