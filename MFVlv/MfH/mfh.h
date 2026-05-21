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
#ifndef _MFH_H
#define _MFH_H
#define MFH_DEBUG 0
#include "mfh_conf.h"

#define MFH_MSV0 0
#define MFH_MSV1 1

void Mfh_setDataCurrentControlled(uint8 chl, uint16 pumpTDCs[MFH_NUM_MSV][MFH_MAX_CAMNMSV], uint32 timeFirstImpulse,
        uint32 deliveryAngle, sint32 endAngleRelTDC);
void Mfh_setDataRecur(uint8 chl, uint16 pumpTDCs[MFH_NUM_MSV][MFH_MAX_CAMNMSV], enum Mfh_NVH_e nvhMode,
         uint32 timeFirstImpulse, uint32 timeOpen, uint32 timePhase1,
 #if (MFVLV_NVHTYP_SC==2)
         uint32 timePhase3,
 #endif
 #if (MFVLV_NVHTYP_SC==3)
         sint32 endAnglePhase3, sint32 endAnglePhase3b,
 #endif
#if((MFVLV_VAR_SY == 22) && ( MFVLV_NVHTYP_SC == 4 ))
         uint32 startangle_decl, uint32 endAngle_decl,
#endif
         uint32 deliveryAngle, sint32 endAngleRelTDC);
void Mfh_startChannelTime( uint8 chl, uint32 timeFirstImpulse, uint32 contrTime);
void Mfh_init(void);
void Mfh_InitATOMS(void);
void Mfh_startChannel(uint8 chl);
void Mfh_stopChannelHard(uint8 chl);
void Mfh_ChlInit(uint8 chl);
boolean Mfh_isRunning(uint8 chl);

uint32 MfDD_CnvCamsftAg2CrksftAg(uint8 chl, uint16 agRefPosn);

#if(MFVLV_VAR_SY == 22)
uint16 Mfh_getCntStrt(uint8 chl);
uint16 Mfh_getCntEnd(uint8 chl);
uint32 Mfh_getDeliveryAngle(uint8 chl);
void MfH_resetPulseCounters(uint8 chl);
void mfdd_setBackVal(uint8 chl, uint32 deliveryAngleTicks, uint16 cntStart, uint16 cntEnd);
#endif

void mfdd_resetRequestAsync(void);

void MfH_Msv0Chl0_ISR(void);
void MfH_Msv0Chl1_ISR(void);
#if(MFH_NUM_MSV>1)
void MfH_Msv1Chl0_ISR(void);
void MfH_Msv1Chl1_ISR(void);
#endif

#endif

