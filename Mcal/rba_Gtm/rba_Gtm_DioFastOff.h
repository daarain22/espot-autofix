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
</RBHead>*/

#ifndef RBA_GTM_DIOFASTOFF_H
#define RBA_GTM_DIOFASTOFF_H


#define RBA_GTM_DIOFASTOFF_MODE_FOLLOWER 0
#define RBA_GTM_DIOFASTOFF_MODE_SHUNT    1


// Type for the 'Set' and 'Get' interface functions
typedef enum
{
    rba_Gtm_DioFastOff_stIdle_e   = STD_IDLE,
    rba_Gtm_DioFastOff_stActive_e = STD_ACTIVE
} rba_Gtm_DioFastOff_stSignal_ten;



/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */
#define RBA_GTM_START_SEC_CODE_SLOW
#include "rba_Gtm_MemMap.h"
extern void           rba_Gtm_DioFastOff_ProcIni(void);
#define RBA_GTM_STOP_SEC_CODE_SLOW
#include "rba_Gtm_MemMap.h"
#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
extern Std_ReturnType rba_Gtm_DioFastOff_Get   (rba_Gtm_DioFastOff_Id_ten        idChannel_en,
                                                rba_Gtm_DioFastOff_stSignal_ten* stOut_pen);
extern Std_ReturnType rba_Gtm_DioFastOff_GetErr(rba_Gtm_DioFastOff_Id_ten        idChannel_en,
                                                boolean*                         stErr_pb);
extern Std_ReturnType rba_Gtm_DioFastOff_Set   (rba_Gtm_DioFastOff_Id_ten        idChannel_en,
                                                rba_Gtm_DioFastOff_stSignal_ten  stOut_en);
#define RBA_GTM_STOP_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"


/* RBA_GTM_DIOFASTOFF_H */
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
