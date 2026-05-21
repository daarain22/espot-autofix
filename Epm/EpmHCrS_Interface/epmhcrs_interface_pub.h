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

#ifndef _EPMHCRS_INTERFACE_PUB_H                                  /* protect multiple includes  */
#define _EPMHCRS_INTERFACE_PUB_H



/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */
#define EPMHCRS_AGCNT_MSK   0x7FFF      /**< mask (length) of 720 deg in angle base */
#define EPMHCRS_AGCNT_MAX   0xFFFFFFUL  /**< max. value of angle base 720 deg * 512 revolutions */

#define EpmHCrS_tiIncPer        EpmHCrS_GetTiIncPer()
#define EpmHCrS_tiIncPerAvrg    EpmHCrS_CalcTiIncPerAvrg()
#define EpmHCrS_tiIncTrans     (EpmHCrS_tiActvEdge & 0xFFFFFF)
#define EpmHCrS_ctInc           EpmHCrS_GetCurrInc()

#define DISBLNEWSYNC        DISABLNEWSYNC
#define IGNEDGE             DEBEDGE


/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
//services from epmhcrs_interface
extern sint32 EpmHCrS_CnvAg(sint32 phiAbs, sint32 phiLimit);
extern sint32 EpmHCrS_CnvAgCor(sint32 phiAbs, sint32 phiLimit);
extern sint16 EpmHCrS_CnvGT12AgAbs(sint32 GT1Ticks);
extern sint16 EpmHCrS_CnvGT12AgAbsCor(sint32 GT1Ticks);
extern sint16 EpmHCrS_GetCurrPos(void);
extern sint16 EpmHCrS_GetCurrPosCor(void);
extern uint32 EpmHCrS_GetAgCnt(void);
extern void   EpmHCrS_ResyncUpperLvl(void);
extern sint32 EpmHCrS_GetTiIncPer (void);
extern uint8  EpmHCrS_GetBufSeg(sint16 phiAbs, sint16 phiLen, sint32* tiSeg);
extern uint8  EpmHCrS_GetBufSegHi(sint16 phiAbs, sint16 phiLen, sint32* tiSeg);
extern uint8  EpmHCrS_GetBufSegFBC(sint16 phiAbs, sint16 phiLen, sint32* tiSeg);
extern uint8  EpmHCrS_GetBufSegRaw(sint16 phiAbs, sint16 phiLen, sint32* tiSeg);
extern uint8  EpmHCrS_GetBufPerRaw(sint16 numDiff, sint32* tiPer);
extern uint8  EpmHCrS_GetBufPerTAA(sint16 numDiff, sint32* tiPer);
extern uint8  EpmHCrS_GetBufNumPer(sint16 numPer, sint32* tiPer, sint16 *idxWr, uint16 *ctInc);
extern uint8  EpmHCrS_GetBufNumPerRaw(sint16 numPer, sint32* tiPer, sint16 *idxWr, uint16 *ctInc);
extern sint32 EpmHCrS_CalcTiIncPerAvrg (void);
extern void   EpmHCrS_SetTAABuf(const sint8* IncCorBuf, sint numIncCorBuf, sint idxIncCorBuf);
extern void   EpmHCrS_SetTAABufHiRes(const sint16* IncCorBuf, sint numIncCorBuf, sint idxIncCorBuf);




#define EpmHCrS_GetAngleCnt EpmHCrS_GetAgCnt()          /* Get value of the the angle-clock */


/* _EPMHCRS_INTERFACE_PUB_H */
#endif
