/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/

#ifndef _TRBCH_H
#define _TRBCH_H


/*
 ***************************************************************************************************
 * FCT Section: include all atomic components inside the structural component
 ***************************************************************************************************
 */

#if (!HBR_SC)
#include "hwdef.h" /* coupling common names to CORE names       */
#endif

#include "syc.h"

#if (TRBCH_SENTENA_SC == 1)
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

    #define SENT_STSENS_T_IMPL const Sent_stSens_t

    #include "trbch_sens_pub.h"
    #include "trbch_offslrn_pub.h"
    #include "trbch_psif_pub.h"
    #include "trbch_posnctrl_pub.h"
    #include "trbch_adpn_pub.h"
    #include "trbch_mon_pub.h"



#endif
