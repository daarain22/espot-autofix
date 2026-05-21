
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

/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */

/* USED_INTERFACES_END: */

/* REALIZED_INTERFACES:     */
/* REALIZED_INTERFACES_END: */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */

/******************************************************************************/
/* PDU name: Kombi_02 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_Kombi_02_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_Kombi_02) {

		/***************************************************************************/
		/* SignalName  : KBI_Standzeit */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KBI_Standzeit_u16
						>= S_Minimum_NET_KBI_Standzeit_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_KBI_Standzeit_u16
								<= S_Maximum_NET_KBI_Standzeit_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KBI_Standzeit; SigMappingKey KBI_Standzeit_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_tiT15Off =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_KBI_Standzeit_u16,
							KBI_Standzeit_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KBI_Reset_Standzeit */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KBI_Reset_Standzeit_u8
						>= S_Minimum_NET_KBI_Reset_Standzeit_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KBI_Reset_Standzeit_u8
								<= S_Maximum_NET_KBI_Reset_Standzeit_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KBI_Reset_Standzeit; SigMappingKey KBI_Reset_Standzeit_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stT15Off =

					rba_ComScl_Bound(
							S_Minimum_APP_KBI_Reset_Standzeit_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_KBI_Reset_Standzeit_u8,
							S_Maximum_APP_KBI_Reset_Standzeit_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KBI_Inhalt_Tank */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KBI_Inhalt_Tank_u8
						>= S_Minimum_NET_KBI_Inhalt_Tank_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KBI_Inhalt_Tank_u8
								<= S_Maximum_NET_KBI_Inhalt_Tank_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KBI_Inhalt_Tank; SigMappingKey KBI_Inhalt_Tank_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_volFlTnkQnt =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_KBI_Inhalt_Tank_u8,
							KBI_Inhalt_Tank_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KBI_FStatus_Tank */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KBI_FStatus_Tank_u8
						>= S_Minimum_NET_KBI_FStatus_Tank_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KBI_FStatus_Tank_u8
								<= S_Maximum_NET_KBI_FStatus_Tank_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KBI_FStatus_Tank; SigMappingKey KBI_FStatus_Tank_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stFlTnkErr =

					rba_ComScl_Bound(
							S_Minimum_APP_KBI_FStatus_Tank_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_KBI_FStatus_Tank_u8,
							S_Maximum_APP_KBI_FStatus_Tank_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KBI_QBit_Aussen_Temp_gef */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KBI_QBit_Aussen_Temp_gef_u8
						>= S_Minimum_NET_KBI_QBit_Aussen_Temp_gef_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KBI_QBit_Aussen_Temp_gef_u8
								<= S_Maximum_NET_KBI_QBit_Aussen_Temp_gef_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KBI_QBit_Aussen_Temp_gef; SigMappingKey KBI_QBit_Aussen_Temp_gef_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stEnvT =

							rba_ComScl_Bound(
									S_Minimum_APP_KBI_QBit_Aussen_Temp_gef_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_KBI_QBit_Aussen_Temp_gef_u8,
									S_Maximum_APP_KBI_QBit_Aussen_Temp_gef_SP0_SC0_u8_Rx)

									;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KBI_Aussen_Temp_gef */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KBI_Aussen_Temp_gef_u8
						>= S_Minimum_NET_KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KBI_Aussen_Temp_gef_u8
								<= S_Maximum_NET_KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KBI_Aussen_Temp_gef; SigMappingKey KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_tEnvT =

					rba_ComScl_ConvertIn2Out_AB(
							rba_ComScl_RawSignal_KBI_Aussen_Temp_gef_u8,
							KBI_Aussen_Temp_gef_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_Kombi_02_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : KBI_Standzeit */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KBI_Reset_Standzeit */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KBI_Inhalt_Tank */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KBI_FStatus_Tank */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KBI_QBit_Aussen_Temp_gef */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KBI_Aussen_Temp_gef */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_Kombi_02_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

