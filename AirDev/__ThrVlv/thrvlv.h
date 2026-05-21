#ifndef _THRVLV_H
#define _THRVLV_H


/*
 ***************************************************************************************************
 * FCT Section: include all atomic components inside the structural component
 ***************************************************************************************************
 */
   
#if (!HBR_SC)
#include "hwdef.h" /* coupling common names to CORE names       */
#endif

#include "syc.h"  
	
#if (ECU_GENR_SY != 6)
#if (THRVLV_SENTENA_SC == 1)
#include "pcsi.h"
#elif (PCSI_SY > 0)
#include "pcsi.h"
#else
/* Added as dummy for the build */
typedef struct
{
uint32 xData; 
uint32 xStatus; 
uint8 DataNibbles_au8[6]; 
uint16 Channel1Val_u16; 
uint16 Channel2Val_u16; 
uint8 Ctr_u8; 
uint8 InvMsn_u8; 
uint8 MsgStat_u8; 
uint8 Crc_u8; 
} Sent_stSens_t;
#endif
#endif


#if (ECU_GENR_SY == 6)
#if (THRVLV_SENTENA_SC == 1)
#include "rba_SentAdapt.h" 
#elif (PCSI_SY > 0)
#include "rba_SentAdapt.h" 
#else
/* Added as dummy for the build */
typedef struct
{
uint32 xData; 
uint32 xStatus; 
uint8 DataNibbles_au8[6]; 
uint16 Channel1Val_u16; 
uint16 Channel2Val_u16; 
uint8 Ctr_u8; 
uint8 InvMsn_u8; 
uint8 MsgStat_u8; 
uint8 Crc_u8; 
} Sent_stSens_t;
#endif
#endif


    #define SENT_STSENS_T_IMPL const Sent_stSens_t
    #include "thrvlv_sens_pub.h"
    #include "thrvlv_offslrn_pub.h"
    #include "thrvlv_psif_pub.h"
    #include "thrvlv_posnctrl_pub.h"
    #include "thrvlv_adpn_pub.h"
    #include "thrvlv_mon_pub.h"

#endif
