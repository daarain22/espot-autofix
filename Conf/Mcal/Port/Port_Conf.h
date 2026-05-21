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
 * $Domain____:BASD$
 * $Namespace_:\Deliveries\DGS_MDG1$
 * $Class_____:H$
 * $Name______:Port_Conf$
 * $Variant___:13.11.00$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef PORT_CONF_H
#define PORT_CONF_H

#include "Mcu.h"
#include "rba_Reg.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_PORT_H

LOCAL_INLINE void Port_Prv_CfgInit(void)
{
    /*** BEGIN of Hardcoded register initialisation ***/

    // reset end init protection to configure protected registers
    //Mcu_Rb_ResetEndInit();

    // Register access

    // set end init protection
    //Mcu_Rb_SetEndInit();

    /*** END of Hardcoded register initialisation ***/
}
// #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include RBA_REG_SIUL2_H

LOCAL_INLINE void Port_Prv_CfgInit(void)
{
    // Register access
}

// #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#endif


#endif // PORT_CONF_H

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * 13.11.00; 1     26.11.2013 PBR4KOR
 *   GIT Synchronization:
 *   Tag: BASD_TRANSFER_13.11.00_2
 *   SHA1 Id:  d8b8512618fd76bae32fb38cbf616f5e1114d6e2
 * 
 * 13.11.00; 0     24.10.2013 PBR4KOR
 *   Git Synchronization:
 *   Tag : BASD_TRANSFER_13.11.00_1 
 *   SHA1 Id : 46494b4bad67a38260061c998bb6dc763c925a0f
 *   
 * 
 * 13.05.00_COMMON; 0     05.06.2013 PBR4KOR
 *   Git Synchronization of the May 2013 delivery
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/
