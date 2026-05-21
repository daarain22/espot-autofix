
/*
 ********************************************************************************************************************** 
 *
 * COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ********************************************************************************************************************** 
 */
/*<VersionHead>
 * This File is generated using BCT Tool (automatically filled in) as listed below.
 *
 * $Generator__: rba_ComScl / AR40.16.0.0 	Module Package Version
 * $Editor_____: Editor version can not be generated! 		Tool Version
 * $Model______: 1.0.0.0 					ECU Parameter Definition Version
 *
 </VersionHead>*/
#ifndef COMSCL_APPL_SCLSUBSYSTEMPROC_H
#define COMSCL_APPL_SCLSUBSYSTEMPROC_H
/* MANDATORY_INTERFACES:      */
#include "rba_Nds_CommonSettings.h"
/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */
#include "rba_ComScl_InitProc.h"

#include "ComScl_Appl_SclRx.h"
#include "ComScl_Appl_SclTx.h"

/* USED_INTERFACES_END: */

/* REALIZED_INTERFACES:     */
/* REALIZED_INTERFACES_END: */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */

extern void ComScl_Appl_Rx_Proc_10ms(void);

extern void ComScl_Appl_Tx_Proc_10ms(void);

extern void ComScl_Appl_Proc_Init(void);

/* PROC_SECTION_END:  */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/
#endif

