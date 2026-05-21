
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

#include "Bfx.h"

/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */

/* USED_INTERFACES_END: */

/* REALIZED_INTERFACES:     */
/* REALIZED_INTERFACES_END: */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */

/******************************************************************************/
/* PDU name: OBD_01 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_OBD_01_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_OBD_01_TX)) {

		/***************************************************************************/
		/* SignalName  : OBD_Eng_Cool_Temp */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_dEngCT >= S_Minimum_APP_OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx)
						&& (Com_dEngCT
								<= S_Maximum_APP_OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_OBD_Eng_Cool_Temp; SigMappingKey OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_AB_Tx(Com_dEngCT,
							OBD_Eng_Cool_Temp_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_OBD_Eng_Cool_Temp((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_Minimum_Trip */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stOBDMinTrp
						>= S_Minimum_APP_OBD_Minimum_Trip_SP0_SC0_u8_Tx)
						&& (Com_stOBDMinTrp
								<= S_Maximum_APP_OBD_Minimum_Trip_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_OBD_Minimum_Trip; SigMappingKey OBD_Minimum_Trip_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_OBD_Minimum_Trip_SP0_SC0_u8_Tx,
							Com_stOBDMinTrp,
							S_Maximum_NET_OBD_Minimum_Trip_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_OBD_Minimum_Trip((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_Driving_Cycle */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal OBD_Driving_Cycle in Bit1 from TransmitApplicationPort Com_stCycl*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Com_stCycl, 1);

				/* SignalConversions */

				if (

				(AppPortBits >= S_Minimum_APP_OBD_Driving_Cycle_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_OBD_Driving_Cycle_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_OBD_Driving_Cycle_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_OBD_Driving_Cycle_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_OBD_Driving_Cycle((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_Warm_Up_Cycle */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal OBD_Warm_Up_Cycle in Bit0 from TransmitApplicationPort Com_stCycl*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Com_stCycl, 0);

				/* SignalConversions */

				if (

				(AppPortBits >= S_Minimum_APP_OBD_Warm_Up_Cycle_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_OBD_Warm_Up_Cycle_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_OBD_Warm_Up_Cycle_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_OBD_Warm_Up_Cycle_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_OBD_Warm_Up_Cycle((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_Normed_Trip */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal OBD_Normed_Trip in Bit2 from TransmitApplicationPort Com_stCycl*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Com_stCycl, 2);

				/* SignalConversions */

				if (

				(AppPortBits >= S_Minimum_APP_OBD_Normed_Trip_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_OBD_Normed_Trip_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_OBD_Normed_Trip_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_OBD_Normed_Trip_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_OBD_Normed_Trip((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_Abs_Throttle_Pos */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				(Com_dThrPosAbs
						>= S_Minimum_APP_OBD_Abs_Throttle_Pos_SP0_SC0_u8_Tx)
						&& (Com_dThrPosAbs
								<= S_Maximum_APP_OBD_Abs_Throttle_Pos_SP0_SC0_u8_Tx))

						{

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_dThrPosAbs,
							OBD_Abs_Throttle_Pos_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_OBD_Abs_Throttle_Pos((uint8) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_OBD_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

