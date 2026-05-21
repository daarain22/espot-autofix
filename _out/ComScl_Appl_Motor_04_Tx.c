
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
/* MANDATORY_INTERFACES:      */
#include "rba_ComScl_FixedPointArth.h"
#include "rba_Nds_CommonSettings.h"
#include "ComScl_Appl_MappingSignals_Tx.h"
#include "ComScl_Appl_TxSignalCopy.h"
#include "ComScl_Appl_Macros.h"
#include "ComScl_Appl_Flags.h"

/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */

/* USED_INTERFACES_END: */

/* REALIZED_INTERFACES:     */
/* REALIZED_INTERFACES_END: */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */

/******************************************************************************/
/* PDU name: Motor_04 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_Motor_04_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_Motor_04_TX)) {

		/***************************************************************************/
		/* SignalName  : MO_Anzeigedrehz */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((NEngInd_nOpt >= S_Minimum_APP_MO_Anzeigedrehz_SP0_SC0_u16_Tx)
						&& (NEngInd_nOpt
								<= S_Maximum_APP_MO_Anzeigedrehz_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Anzeigedrehz; SigMappingKey MO_Anzeigedrehz_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(NEngInd_nOpt,
							MO_Anzeigedrehz_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Anzeigedrehz((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Ladedruck */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_pCACDs >= S_Minimum_APP_MO_Ladedruck_SP0_SC0_u16_Tx)
						&& (Com_pCACDs
								<= S_Maximum_APP_MO_Ladedruck_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Ladedruck; SigMappingKey MO_Ladedruck_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_pCACDs,
							MO_Ladedruck_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Ladedruck((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_KVS */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((FlSys_volFlConsDspl >= S_Minimum_APP_MO_KVS_SP0_SC0_u16_Tx)
						&& (FlSys_volFlConsDspl
								<= S_Maximum_APP_MO_KVS_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_KVS; SigMappingKey MO_KVS_SP0_SC0_u16_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_KVS_SP0_SC0_u16_Tx,
							FlSys_volFlConsDspl,
							S_Maximum_NET_MO_KVS_SP0_SC0_u16_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_KVS((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_KVS_Ueberlauf */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stFlConsOvrFlw
						>= S_Minimum_APP_MO_KVS_Ueberlauf_SP0_SC0_u8_Tx)
						&& (Com_stFlConsOvrFlw
								<= S_Maximum_APP_MO_KVS_Ueberlauf_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_KVS_Ueberlauf; SigMappingKey MO_KVS_Ueberlauf_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_KVS_Ueberlauf_SP0_SC0_u8_Tx,
							Com_stFlConsOvrFlw,
							S_Maximum_NET_MO_KVS_Ueberlauf_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_KVS_Ueberlauf((boolean) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_Motor_04_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

