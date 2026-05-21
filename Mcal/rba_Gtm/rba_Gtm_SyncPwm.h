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

#ifndef RBA_GTM_SYNCPWM_H
#define RBA_GTM_SYNCPWM_H

#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
extern Std_ReturnType rba_Gtm_SyncPwm_ClrIrq (rba_Gtm_SyncPwm_Id_ten      const idGroup_cen);
extern Std_ReturnType rba_Gtm_SyncPwm_EnblIrq(rba_Gtm_SyncPwm_Id_ten      const idGroup_cen);
extern Std_ReturnType rba_Gtm_SyncPwm_EnblChNotif(rba_Gtm_SyncPwm_Id_ten      const idGroup_cen,
                                                  rba_Gtm_SyncPwm_OutId_ten   const idOut_cen,
                                                  rba_Gtm_SyncPwm_ChNotif_ten const swtEdge_cen);
extern Std_ReturnType rba_Gtm_SyncPwm_DsblIrq(rba_Gtm_SyncPwm_Id_ten      const idGroup_cen);
extern Std_ReturnType rba_Gtm_SyncPwm_SetChDly(rba_Gtm_SyncPwm_Id_ten     const idGroup_cen,
                                               rba_Gtm_SyncPwm_OutId_ten  const idOut_cen,
                                               uint32                           tiDlyUs_u32);
extern Std_ReturnType rba_Gtm_SyncPwm_SetChPls(rba_Gtm_SyncPwm_Id_ten     const idGroup_cen,
                                               rba_Gtm_SyncPwm_OutId_ten  const idOut_cen,
                                               uint32                     const tiPlsUs_cu32);
extern Std_ReturnType rba_Gtm_SyncPwm_SetChPer(rba_Gtm_SyncPwm_Id_ten     const idGroup_cen,
                                               rba_Gtm_SyncPwm_OutId_ten  const idOut_cen,
                                               uint32                     const tiPerUs_cu32);
extern Std_ReturnType rba_Gtm_SyncPwm_SetSyncIntPer(rba_Gtm_SyncPwm_Id_ten const idGroup_cen,
                                                    uint32                       tiPerUs_u32);
extern Std_ReturnType rba_Gtm_SyncPwm_GetGroupTimeStamp(rba_Gtm_SyncPwm_Id_ten const idGroup_cen,
                                                        uint32 *               const tiStamp0_pu32,
                                                        uint32 *               const tiStamp1_pu32);
extern Std_ReturnType rba_Gtm_SyncPwm_GetChSpan(rba_Gtm_SyncPwm_Id_ten    const idGroup_cen,
                                                rba_Gtm_SyncPwm_OutId_ten const idOut_cen,
                                                uint8 *                   const numSpan_cpu8);
extern Std_ReturnType rba_Gtm_SyncPwm_SetChMode(rba_Gtm_SyncPwm_Id_ten    const idGroup_cen,
                                                rba_Gtm_SyncPwm_OutId_ten const idOut_cen,
                                                rba_Gtm_SyncPwm_Mode_ten  const swtMode_cen);
extern Std_ReturnType rba_Gtm_SyncPwm_SetGroupMode(rba_Gtm_SyncPwm_Id_ten   const idGroup_cen,
                                                   rba_Gtm_SyncPwm_Mode_ten const swtMode_cen);
#define RBA_GTM_STOP_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CODE_SLOW
#include "rba_Gtm_MemMap.h"
extern void           rba_Gtm_SyncPwm_ProcIni(void);
#define RBA_GTM_STOP_SEC_CODE_SLOW
#include "rba_Gtm_MemMap.h"

/* RBA_GTM_SYNCPWM_H */
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
