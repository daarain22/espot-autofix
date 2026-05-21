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

#ifndef _IGNH_H
#define _IGNH_H

#include "Std_Types.h"

/* IGNH # channels */
#if (SY_ZNDAUS == 1)         /* single spark coil */
  #define IGNH_NUM_CHLS      (NUMCYLMAX_SY)
  #define IGNH_NUM_USED_CHLS (Epm_numCyl)
#elif (SY_ZNDAUS == 2)       /* double ended coil */
  #define IGNH_NUM_CHLS      (NUMCYLMAX_SY/2)
  #define IGNH_NUM_USED_CHLS (Epm_numCyl/2)
#elif (SY_ZNDAUS == 3)        /* twin spark */
  #define IGNH_NUM_CHLS      (NUMCYLMAX_SY*2)
  #define IGNH_NUM_USED_CHLS (Epm_numCyl*2)
#else
  #error >>>> wrong 'SY_ZNDAUS' value
#endif

#define IGNH_NOFS_MAX 4095u   /* max. number of follow-up pulses */

/** Driver mode of operation */
#define IGNH_DRV_STOPPED_P 0x00u
#define IGNH_DRV_NORMAL_P 0x01u
#define IGNH_DRV_DIRECT_P 0x02u

typedef enum IgnH_DrvMode
{
    IGNH_DRV_STOPPED = IGNH_DRV_STOPPED_P,
    IGNH_DRV_NORMAL = IGNH_DRV_NORMAL_P,
    IGNH_DRV_DIRECT = IGNH_DRV_DIRECT_P
} IgnH_DrvMode_t;

uint32 IgnH_CalcStartAngle(const uint8 chl, const uint32 angle, const uint32 time, const uint32 timeperincr);
uint32 IgnH_TabLookUp(sint32 input);
boolean IgnH_ChlGetActFlag(const uint8 chl);
boolean IgnH_ChlIsCycleActive(const uint8 chl);
boolean IgnH_ChlMcsChlisRunning(const uint8 chl);
void IgnH_ChlMcsRestrtChl(const uint8 chl);
void IgnH_ChlMcsResetChl(const uint8 chl);
void IgnH_ChlSetData(const uint8 chl, uint32 ia, const uint32 dt, const uint32 fspt, const uint32 fsdt,
                     const uint16 nofs);
/* MSI_SC == 1 */
void IgnH_ChlSetDataMSI(const uint8 chl, uint32 ia, const uint32 dt, const uint32 fspt, const uint32 fsdt,
                        const uint16 nofs, boolean actvMSI);
IgnH_DrvMode_t IgnH_ChlGetMode(const uint8 chl);
uint8 IgnH_ChlSetMode(const uint8 chl, const IgnH_DrvMode_t mode);
void IgnH_ChlSetEvtDo(const uint8 chl, const uint8 idx, const boolean doit);
void IgnH_ChlSetEvtMode(const uint8 chl, const uint8 idx, const uint8 mode);
void IgnH_ChlSetEvtStop(const uint8 chl, const uint8 idx, const boolean doit);
void IgnH_ChlSetEvtPinlvl(const uint8 chl, const uint8 idx, const boolean lvl);
void IgnH_ChlSetEvtParEven(const uint8 chl, const uint8 idx, const uint32 par);
void IgnH_ChlSetEvtParOdd(const uint8 chl, const uint8 idx, const uint32 par);
void IgnH_ChlSetIAmax(const uint8 chl, const uint32 iamax);
void IgnH_ChlSetDwtLimit(const uint8 chl, const uint8 rdtmin, const uint8 rdtmax);
void IgnH_ChlSetDwTThd(const uint8 chl, const uint8 DwTThd);
void IgnH_DrvCheckMOT(void);
uint16 IgnH_ChlGetIgnCtr(const uint8 chl);
uint16 IgnH_DrvGetIgnCtr(void);
uint16 IgnH_DrvGetStartDwellCtr(void);
void IgnH_DrvSetDwtLimit(const uint8 rdtmin, const uint8 rdtmax);
void IgnH_DrvSetDwTThd( const uint8 DwTThd);
void IgnH_DrvSetMinOffT(const uint32 minoffti);
void IgnH_ChlStartATOM(const uint8 chl);
void IgnH_ChlResetATOM(const uint8 chl);
void IgnH_ChlStop(const uint8 chl);
void IgnH_DrvStop(void);
void IgnH_ChlStopImm(const uint8 chl);
uint8 IgnH_DecodeIR(void);
uint16 IgnH_DrvGetActFlag(void);
uint8 IgnH_DrvSetMode(const IgnH_DrvMode_t mode);
void IgnH_InitResourceTable(void);
void IgnH_Proc_Ini(void);
void IgnH_ChlStrtDwlIsr(const uint8 chl, const uint8 stIRCCU0_1);
void IgnH_ChlIsr(const uint8 chl);
void IgnH_ChlIgnCtrIsr(const uint8 chl);
void IgnH_ChlEndSeqIsr(const uint8 chl);
boolean IgnH_getLock(uint8 chl);
void IgnH_releaseLock(uint8 chl);
#endif
/* _IGNH_H */
