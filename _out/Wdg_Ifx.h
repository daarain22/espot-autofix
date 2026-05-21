/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef WDGIFX_H
#define WDGIFX_H

#include "rba_WdgIfx.h"
#include "Mcu.h"
#include "Wdg_6_IfxUc1Cpu0.h"
#include "Wdg_6_IfxUc1Cpu1.h"
#include "Wdg_6_IfxUc1Cpu2.h"
#include "Wdg_6_IfxUc1Safety.h"



#define  RBA_WDGIFX_START_SEC_DEFAULT_CONST_UNSPECIFIED
#include RBA_WDGIFX_MEMMAP_H

typedef struct
{
    Wdg_6_IfxUc1Cpu0_ConfigType *Wdg_6_IfxUc1Cpu0_CfgPtr;
    Wdg_6_IfxUc1Cpu1_ConfigType *Wdg_6_IfxUc1Cpu1_CfgPtr;
    Wdg_6_IfxUc1Cpu2_ConfigType *Wdg_6_IfxUc1Cpu2_CfgPtr;
    Wdg_6_IfxUc1Safety_ConfigType *Wdg_6_IfxUc1Safety_CfgPtr;
} Wdg_ConfigType;

#define Wdg_Config                                          WdgSettingsConfig_4Cyl

extern Wdg_ConfigType const WdgSettingsConfig_4Cyl;


#define  RBA_WDGIFX_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
#include RBA_WDGIFX_MEMMAP_H

#define  RBA_WDGIFX_START_SEC_CODE
#include RBA_WDGIFX_MEMMAP_H

extern void Wdg_Init(const Wdg_ConfigType* config );
extern void rba_Wdg_TurnOffWdt(void);
extern void rba_Wdg_IndicateShutdown(void);
extern void rba_Wdg_SetHwTimeOut(uint16 timeout);
extern void rba_Wdg_ServiceWDT(void);
extern void rba_Wdg_PeriodicService(void);

#define  RBA_WDGIFX_STOP_SEC_CODE
#include RBA_WDGIFX_MEMMAP_H

#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
