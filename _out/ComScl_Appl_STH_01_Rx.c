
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
/* PDU name: STH_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_STH_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_STH_01) {

		/***************************************************************************/
		/* SignalName  : STH_LED */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_STH_LED_u8
						>= S_Minimum_NET_STH_LED_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_STH_LED_u8
								<= S_Maximum_NET_STH_LED_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal STH_LED in Bit 2 of ReceiveApplicationPort Com_stAuxHtg*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAuxHtg, 2,

							rba_ComScl_Bound(
									S_Minimum_APP_STH_LED_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_STH_LED_u8,
									S_Maximum_APP_STH_LED_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : STH_EKP_Anst */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_STH_EKP_Anst_u8
						>= S_Minimum_NET_STH_EKP_Anst_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_STH_EKP_Anst_u8
								<= S_Maximum_NET_STH_EKP_Anst_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_STH_EKP_Anst; SigMappingKey STH_EKP_Anst_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stFlPmpReq =

					rba_ComScl_Bound(S_Minimum_APP_STH_EKP_Anst_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_STH_EKP_Anst_u8,
							S_Maximum_APP_STH_EKP_Anst_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : STH_Motorvorwaermung */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_STH_Motorvorwaermung_u8
						>= S_Minimum_NET_STH_Motorvorwaermung_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_STH_Motorvorwaermung_u8
								<= S_Maximum_NET_STH_Motorvorwaermung_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal STH_Motorvorwaermung in Bit 1 of ReceiveApplicationPort Com_stAuxHtg*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAuxHtg, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_STH_Motorvorwaermung_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_STH_Motorvorwaermung_u8,
									S_Maximum_APP_STH_Motorvorwaermung_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : STH_war_aktiv */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_STH_war_aktiv_u8
						>= S_Minimum_NET_STH_war_aktiv_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_STH_war_aktiv_u8
								<= S_Maximum_NET_STH_war_aktiv_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal STH_war_aktiv in Bit 0 of ReceiveApplicationPort Com_stAuxHtg*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAuxHtg, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_STH_war_aktiv_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_STH_war_aktiv_u8,
									S_Maximum_APP_STH_war_aktiv_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_STH_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : STH_LED */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : STH_EKP_Anst */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : STH_Motorvorwaermung */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : STH_war_aktiv */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_STH_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

