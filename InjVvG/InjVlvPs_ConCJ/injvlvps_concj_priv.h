
#ifndef INJVLVPS_CONCJ_PRIV_H
#define INJVLVPS_CONCJ_PRIV_H

#include "injvlvps_msg.h"

#define INJVLVPS_CURRDSETSEL_MSK	0x0000000F

#define INJVLVPS_NUM_DSET			3

#if (INJVLV_ENDC_SY == 1)
/* Activation state of all the DC-DC converters */
#define INJVLVPS_DCDC_ON            (sint32)0xFF
#define INJVLVPS_DCDC_OFF           (sint32)0x00
#endif

typedef enum
{
	INJVLVPS_STATE_GETDSET		        = 0u,
	INJVLVPS_STATE_GETDSETSEL	        = 1u,
	INJVLVPS_STATE_GETDCDCCHRGCURL      = 2u,
	INJVLVPS_STATE_GETDCDCCHRGCURH      = 3u,
    INJVLVPS_STATE_GETDCDCSETPNTVOLT    = 4u
}InjVlvPs_State_GetData_t;


typedef struct
{
	sint32  iDcdcChrgMin_s32; /* Dcdc min chargecurrent in mA */
	sint32  iDcdcChrgMax_s32; /* Dcdc max chargecurrent in mA */
}InjVlvPs_Dcdc_Dset_t;

#endif   /* INJVLVPS_CONCJ_PRIV_H */

