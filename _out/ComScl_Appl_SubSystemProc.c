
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

#include "ComScl_Appl_Flags.h"

#include "ComScl_Appl_SubSystemProc.h"

/* Proc for Initialisation of Application Ports*/
void ComScl_Appl_Proc_Init(void) {

	rba_ComScl_Scl_Init();

}

/* Process: ComScl_Appl_Rx_Proc_10ms */
void ComScl_Appl_Rx_Proc_10ms(void) {

	ComScl_Appl_Rx_Proc_10ms_RxCpy();

	// Scl

	rba_ComScl_Scl_Rx_ACC_01_V();

	rba_ComScl_Scl_Rx_Airbag_01_V();

	rba_ComScl_Scl_Rx_Airbag_02_V();

	rba_ComScl_Scl_Rx_Anhaenger_01_V();

	rba_ComScl_Scl_Rx_BEM_01_V();

	rba_ComScl_Scl_Rx_Charisma_01_V();

	rba_ComScl_Scl_Rx_Diagnose_01_V();

	rba_ComScl_Scl_Rx_EPB_01_V();

	rba_ComScl_Scl_Rx_ESP_01_V();

	rba_ComScl_Scl_Rx_ESP_02_V();

	rba_ComScl_Scl_Rx_ESP_03_V();

	rba_ComScl_Scl_Rx_ESP_05_V();

	rba_ComScl_Scl_Rx_Einheiten_01_V();

	rba_ComScl_Scl_Rx_Gateway_05_V();

	rba_ComScl_Scl_Rx_Gateway_11_V();

	rba_ComScl_Scl_Rx_Getriebe_01_V();

	rba_ComScl_Scl_Rx_Getriebe_02_V();

	rba_ComScl_Scl_Rx_Getriebe_03_V();

	rba_ComScl_Scl_Rx_Getriebe_04_V();

	rba_ComScl_Scl_Rx_Kessy_02_V();

	rba_ComScl_Scl_Rx_Klemmen_Status_01_V();

	rba_ComScl_Scl_Rx_Klima_01_V();

	rba_ComScl_Scl_Rx_Kombi_01_V();

	rba_ComScl_Scl_Rx_Kombi_02_V();

	rba_ComScl_Scl_Rx_LS_01_V();

	rba_ComScl_Scl_Rx_LWI_01_V();

	rba_ComScl_Scl_Rx_Licht_hinten_01_V();

	rba_ComScl_Scl_Rx_OBD_Tankgeber_01_V();

	rba_ComScl_Scl_Rx_SCU_01_V();

	rba_ComScl_Scl_Rx_STH_01_V();

}

/* Process: ComScl_Appl_Tx_Proc_10ms */
void ComScl_Appl_Tx_Proc_10ms(void) {

	rba_ComScl_Scl_Tx_Motor_01_V();

	rba_ComScl_Scl_Tx_Motor_02_V();

	rba_ComScl_Scl_Tx_Motor_03_V();

	rba_ComScl_Scl_Tx_Motor_04_V();

	rba_ComScl_Scl_Tx_Motor_05_V();

	rba_ComScl_Scl_Tx_Motor_07_V();

	rba_ComScl_Scl_Tx_Motor_08_V();

	rba_ComScl_Scl_Tx_Motor_Code_01_V();

	rba_ComScl_Scl_Tx_OBD_01_V();

	rba_ComScl_Scl_Tx_TSK_01_V();

	rba_ComScl_Scl_Tx_TSK_02_V();

	rba_ComScl_Scl_Tx_TSK_03_V();

	rba_ComScl_Scl_Tx_TSK_04_V();

	rba_ComScl_Scl_Tx_WIV_01_V();

}

