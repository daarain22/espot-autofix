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
 * $Class_____:C$
 * $Name______:BswPfAdp_ComAdapt$
 * $Variant___:13.03.00_IFX3A_LQFP$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#include "Com.h"
#include "ComM.h"


void BswPfAdp_StartAllIpduGroups(void);
void BswPfAdp_Init(void);

void BswPfAdp_StartAllIpduGroups(void)
{
    Com_IpduGroupVector OsHook_IPduGrpVctr_au8;

    Com_ClearIpduGroupVector(OsHook_IPduGrpVctr_au8);

	
    Com_SetIpduGroup(OsHook_IPduGrpVctr_au8, ComIPduGroup_Default_CanChannel_TX, TRUE);
    Com_SetIpduGroup(OsHook_IPduGrpVctr_au8, ComIPduGroup_Default_CanChannel_RX, TRUE);	

    Com_IpduGroupControl(OsHook_IPduGrpVctr_au8, TRUE);
}

void BswPfAdp_Init(void)
{
    BswPfAdp_StartAllIpduGroups();
}

