/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:$
* $Namespace_:$
* $Class_____:$
* $Name______:$
* $Variant___:$
* $Revision__:$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_BOOTCTRL_TARGET_H
#define RBA_BOOTCTRL_TARGET_H


//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "Std_Types.h"

typedef enum
{
    NO_PROZ_E,
    IFX_DEV1_E,
    IFX_DEV2_E,
    IFX_DEV3_E,
    IFX_DEV3_PRE_E,
    IFX_DEV4_E,
    JDP_DEV1_E,
    JDP_DEV2_E,
    JDP_DEV3_E,
    JDP_DEV4_E,
    IFX_DEV3_B_E
} Target_CPUType_ten;

/* Structure for detection of target init */
typedef struct
{
    uint32               fSysFreq_u32;                           /* System frequency in kHz            */
} Target_Info_tst;

RBA_BOOTCTRL_USE_FIXRAM(extern Target_Info_tst, Target_Info_st);

#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/
