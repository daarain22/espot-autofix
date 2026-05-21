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
 * $Namespace_:\Comp\rba_EcuSecu$
 * $Class_____:HT$
 * $Name______:rba_EcuSecu_Cfg$
 * $Variant___:AR40.2.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_ECUSECU_CFG_H
#define RBA_ECUSECU_CFG_H

#ifndef LINK_RUN
//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

// swb environments
#define RBA_ECUSECU_CFG_SWB_ASW     0
#define RBA_ECUSECU_CFG_SWB_SRV     1
#define RBA_ECUSECU_CFG_SWB_HSM     2
 
#define RBA_ECUSECU_CFG_SWB RBA_ECUSECU_CFG_SWB_ASW

#define RBA_ECUSECU_CFG_HSM_CRC32 0x3BA04846
#define RBA_ECUSECU_CFG_SRV_CRC32 0x2F0BC026

#endif



#endif
