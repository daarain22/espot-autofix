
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
#include "ComScl_Appl_MappingSignals_Rx.h"
#include "ComScl_Appl_RawSignals.h"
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
/* PDU name: ESP_02 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_ESP_02_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_ESP_02) {

		/***************************************************************************/
		/* SignalName  : ESP_02_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_02_CHK_u8
						>= S_Minimum_NET_ESP_02_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_02_CHK_u8
								<= S_Maximum_NET_ESP_02_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_02_CHK; SigMappingKey ESP_02_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ESP02Chksum =

					rba_ComScl_Bound(S_Minimum_APP_ESP_02_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_02_CHK_u8,
							S_Maximum_APP_ESP_02_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_02_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_02_BZ_u8
						>= S_Minimum_NET_ESP_02_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_02_BZ_u8
								<= S_Maximum_NET_ESP_02_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_02_BZ; SigMappingKey ESP_02_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctESP02MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_ESP_02_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_02_BZ_u8,
							S_Maximum_APP_ESP_02_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_QBit_Laengsbeschl */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_QBit_Laengsbeschl_u8
						>= S_Minimum_NET_ESP_QBit_Laengsbeschl_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_QBit_Laengsbeschl_u8
								<= S_Maximum_NET_ESP_QBit_Laengsbeschl_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_QBit_Laengsbeschl; SigMappingKey ESP_QBit_Laengsbeschl_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stALng =

					rba_ComScl_Bound(
							S_Minimum_APP_ESP_QBit_Laengsbeschl_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_QBit_Laengsbeschl_u8,
							S_Maximum_APP_ESP_QBit_Laengsbeschl_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_QBit_Querb */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_QBit_Querb_u8
						>= S_Minimum_NET_ESP_QBit_Querb_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_QBit_Querb_u8
								<= S_Maximum_NET_ESP_QBit_Querb_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_QBit_Querb; SigMappingKey ESP_QBit_Querb_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stTrnvrsAcc =

					rba_ComScl_Bound(S_Minimum_APP_ESP_QBit_Querb_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_QBit_Querb_u8,
							S_Maximum_APP_ESP_QBit_Querb_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Stillstandsflag */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_Stillstandsflag_u8
						>= S_Minimum_NET_ESP_Stillstandsflag_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Stillstandsflag_u8
								<= S_Maximum_NET_ESP_Stillstandsflag_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_Stillstandsflag in Bit 0 of ReceiveApplicationPort Com_stHalt*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stHalt, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_Stillstandsflag_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_Stillstandsflag_u8,
									S_Maximum_APP_ESP_Stillstandsflag_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Querbeschleunigung */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_Querbeschleunigung_u8
						>= S_Minimum_NET_ESP_Querbeschleunigung_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Querbeschleunigung_u8
								<= S_Maximum_NET_ESP_Querbeschleunigung_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_Querbeschleunigung; SigMappingKey ESP_Querbeschleunigung_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_aTrnvrs =

					rba_ComScl_ConvertIn2Out_AB(
							rba_ComScl_RawSignal_ESP_Querbeschleunigung_u8,
							ESP_Querbeschleunigung_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Laengsbeschl */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_Laengsbeschl_u16
						>= S_Minimum_NET_ESP_Laengsbeschl_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_ESP_Laengsbeschl_u16
								<= S_Maximum_NET_ESP_Laengsbeschl_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_Laengsbeschl; SigMappingKey ESP_Laengsbeschl_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_aLng =

					rba_ComScl_ConvertIn2Out_AB(
							rba_ComScl_RawSignal_ESP_Laengsbeschl_u16,
							ESP_Laengsbeschl_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_ESP_02_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : ESP_02_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_02_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_QBit_Laengsbeschl */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_QBit_Querb */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Stillstandsflag */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Querbeschleunigung */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Laengsbeschl */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_ESP_02_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

