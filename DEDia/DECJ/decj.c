/*<RBHead>
 **************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 **************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 **************************************************************************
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
 **************************************************************************
</RBHead>*/

#define DECJ_ModId              /* module identifier */

/*
 * Includes
 */
#include SYSTEM_H               /* project specific header file     */
#include DFPMDEF_H              /* methods of fault path management */

/* DAMOS definitions and declarations */
#include <DECJ.d>

/* Component specific definitions and declarations */
#include <dps_tmp.h>
#include DSMDEF_H
#include <syc.h>
#include "epm.h"

/* process prototypes for DECJ_IMPL */
void DECJ_Proc_100ms(void);

struct EDGERISING_U8 {
    uint8   buffer;               /* min=0, max=1, Identity, limit=yes */
    uint8   oldSignal;            /* min=0, max=1, Identity, limit=yes */
};

struct B_DESEEHR_MSG_CLASS_IMPL {
    struct EDGERISING_U8 B_deseehr_msg_ER;
};

/* definition of classinstances */
static struct B_DESEEHR_MSG_CLASS_IMPL B_deseehr_msg_class;

/* method prototypes for B_DESEEHR_MSG_CLASS_IMPL */
static void B_DESEEHR_MSG_CLASS_IMPL_calc( void );

/* begin of code for DECJ_IMPL */
#define START_SECTION_Task_rProc_100ms
#include "pragma.h"
void DECJ_Proc_100ms( void )
{
    switch ( SyC_stSub )
    {
    case SYC_DRIVE:
        B_DESEEHR_MSG_CLASS_IMPL_calc();
        PUT_B_desee_msg( (GET_B_deseehr_msg) && ( Epm_nEngLRes >= NDECJ ));
        break;

    case SYC_POSTDRIVE:
        B_DESEEHR_MSG_CLASS_IMPL_calc();
        PUT_B_desee_msg( false );
        break;

    default:
        break;
    }
}
#define STOP_SECTION_Task_rProc_100ms
#include "pragma.h"
/* end of code for DECJ_IMPL */

/* begin of code for B_DESEEHR_MSG_CLASS_IMPL */
#define START_SECTION_Slow_Codemem
#include "pragma.h"
static void B_DESEEHR_MSG_CLASS_IMPL_calc( void )
{
    SfpType locSfp_UBR;

    SFP_IMPL_getSfp( locSfp_UBR, DFP_UBR );
    PUT_B_deseehr_msg(( UBCJMN < BattU_u ) && ( !GETSFPMAX_IMPL_getSfpMax( locSfp_UBR )));
    EDGERISING_U8_compute( &B_deseehr_msg_class.B_deseehr_msg_ER, (uint8) (GET_B_deseehr_msg) );
    PUT_B_PmdInit_msg( EDGERISING_U8_out( &B_deseehr_msg_class.B_deseehr_msg_ER ));
    if ( GET_B_PmdInit_msg )
    {
        DE_CLRERRTRACE_IMPL_compute();
    }
}
#define STOP_SECTION_Slow_Codemem
#include "pragma.h"

/* end of code for B_DESEEHR_MSG_CLASS_IMPL */
