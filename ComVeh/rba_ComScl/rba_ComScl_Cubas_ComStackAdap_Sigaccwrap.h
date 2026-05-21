/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_ComScl$
 * $Class_____:H$
 * $Name______:rba_ComScl_Cubas_ComStackAdap_Sigaccwrap$
 * $Variant___:AR40.16.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/
#ifndef __CUBAS_COMSTACKADAPTER_SIGNALACCESSWRAPPER_COMMON_H_
#define __CUBAS_COMSTACKADAPTER_SIGNALACCESSWRAPPER_COMMON_H_

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
//#include CUBAS_COMSTACKADAPTER_UTILS_COMMON_H
#include <rba_ComScl_Cubas_ComStackAdapter_Utils.h>
/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* #define                          M_SetBitIntel */
/* #define                          M_SetBitMotorola */
/* #define                          M_GetBitIntel */
/* #define                          M_GetBitMotorola */
#define rba_ComScl_DecodeSignal_UB  (uint8)rba_ComScl_UnPackSignal
#define rba_ComScl_EncodeSignalUB_V rba_ComScl_PackSignal
#define rba_ComScl_EncodeSignalSB_V rba_ComScl_PackSignal
#define rba_ComScl_DecodeSignal_UW  (uint16)rba_ComScl_UnPackSignal
#define rba_ComScl_EncodeSignalUW_V rba_ComScl_PackSignal
#define rba_ComScl_DecodeBytes_V    rba_ComScl_GetBytes_V
#define rba_ComScl_EncodeBytes_V    rba_ComScl_SetBytes_V
/* #define                          rba_ComScl_CalcParityUB_UB */

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

#endif /* __CUBAS_COMSTACKADAPTER_SIGNALACCESSWRAPPER_COMMON_H_ */

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.16.0.0; 0     13.01.2015 BSH4KOR
 *   CSCRM00755955	[ComStd][rba_Nds]AEEE-Pro 2014.2.0 tool compatibility changes
 *    required in ComStd modules
 *   CSCRM00766259	[ComStd]Integrate rba_Nds and rba_ComScl components into 
 *   PAC:ComStd AR40.16.0.0
 *   CSCRM00769996	[ComVeh] - Make BSW able to be processed with EcuWorX2014.2.1
 * 
 * AR40.2.0.2; 0     07.10.2014 BSH4KOR
 *   CSCRM00717786	[rba_ComScl][rba_Nds] Missing information in Delivery note
 *   CSCRM00723108	[ComStd]Integration activities for AR40.14.0.2
 * 
 * AR40.2.0.1; 0     22.08.2014 BSH4KOR
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_ComScl_Cubas_ComStackAdap_Sigaccwrap$
 **********************************************************************************************************************
</BASDKey>*/
