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

#ifndef WDG_6_IFXUC1SAFETY_PBCFG_H
#define WDG_6_IFXUC1SAFETY_PBCFG_H

#include "rba_WdgIfx.h"

typedef struct
{
    WdgIf_ModeType                        WdgDefaultMode;
    const rba_WdgIfx_ModeSettings_tst     *PtrToWdgFastMode;
    const rba_WdgIfx_ModeSettings_tst     *PtrToWdgSlowMode;
} Wdg_6_IfxUc1Safety_ConfigType;

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define Wdg_6_IfxUc1Safety_Config                           Wdg_6_IfxUc1Safety_ConfigSet_4Cyl

extern  rba_WdgIfx_ModeSettings_tst Wdg_6_IfxUc1SafetyModeFast_4Cyl;
extern  rba_WdgIfx_ModeSettings_tst Wdg_6_IfxUc1SafetyModeSlow_4Cyl;
extern  Wdg_6_IfxUc1Safety_ConfigType Wdg_6_IfxUc1Safety_ConfigSet_4Cyl;


#endif
/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
