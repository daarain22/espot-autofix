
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
/* PDU name: Gateway_05 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_Gateway_05_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_Gateway_05) {

		/***************************************************************************/
		/* SignalName  : BCM1_02_alt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_BCM1_02_alt_u8
						>= S_Minimum_NET_BCM1_02_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM1_02_alt_u8
								<= S_Maximum_NET_BCM1_02_alt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal BCM1_02_alt in Bit 0 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_BCM1_02_alt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_BCM1_02_alt_u8,
									S_Maximum_APP_BCM1_02_alt_SP0_SC0_u8_Rx)

									);

				}

				// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
				//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

				else

				if (

				(rba_ComScl_RawSignal_BCM1_02_alt_u8
						>= S_Minimum_NET_BCM1_02_alt_SP0_SC1_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM1_02_alt_u8
								<= S_Maximum_NET_BCM1_02_alt_SP0_SC1_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal BCM1_02_alt in Bit 0 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_BCM1_02_alt_SP0_SC1_u8_Rx,
									rba_ComScl_RawSignal_BCM1_02_alt_u8,
									S_Maximum_APP_BCM1_02_alt_SP0_SC1_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : Wischer_01_alt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_Wischer_01_alt_u8
						>= S_Minimum_NET_Wischer_01_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Wischer_01_alt_u8
								<= S_Maximum_NET_Wischer_01_alt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal Wischer_01_alt in Bit 3 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 3,

							rba_ComScl_Bound(
									S_Minimum_APP_Wischer_01_alt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_Wischer_01_alt_u8,
									S_Maximum_APP_Wischer_01_alt_SP0_SC0_u8_Rx)

									);

				}

				// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
				//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

				else

				if (

				(rba_ComScl_RawSignal_Wischer_01_alt_u8
						>= S_Minimum_NET_Wischer_01_alt_SP0_SC1_u8_Rx)
						&& (rba_ComScl_RawSignal_Wischer_01_alt_u8
								<= S_Maximum_NET_Wischer_01_alt_SP0_SC1_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal Wischer_01_alt in Bit 3 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 3,

							rba_ComScl_Bound(
									S_Minimum_APP_Wischer_01_alt_SP0_SC1_u8_Rx,
									rba_ComScl_RawSignal_Wischer_01_alt_u8,
									S_Maximum_APP_Wischer_01_alt_SP0_SC1_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BCM1_01_alt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_BCM1_01_alt_u8
						>= S_Minimum_NET_BCM1_01_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM1_01_alt_u8
								<= S_Maximum_NET_BCM1_01_alt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal BCM1_01_alt in Bit 5 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 5,

							rba_ComScl_Bound(
									S_Minimum_APP_BCM1_01_alt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_BCM1_01_alt_u8,
									S_Maximum_APP_BCM1_01_alt_SP0_SC0_u8_Rx)

									);

				}

				// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
				//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

				else

				if (

				(rba_ComScl_RawSignal_BCM1_01_alt_u8
						>= S_Minimum_NET_BCM1_01_alt_SP0_SC1_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM1_01_alt_u8
								<= S_Maximum_NET_BCM1_01_alt_SP0_SC1_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal BCM1_01_alt in Bit 5 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 5,

							rba_ComScl_Bound(
									S_Minimum_APP_BCM1_01_alt_SP0_SC1_u8_Rx,
									rba_ComScl_RawSignal_BCM1_01_alt_u8,
									S_Maximum_APP_BCM1_01_alt_SP0_SC1_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_07_alt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_07_alt_u8
						>= S_Minimum_NET_ESP_07_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_07_alt_u8
								<= S_Maximum_NET_ESP_07_alt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_07_alt in Bit 4 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 4,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_07_alt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_07_alt_u8,
									S_Maximum_APP_ESP_07_alt_SP0_SC0_u8_Rx)

									);

				}

				// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
				//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

				else

				if (

				(rba_ComScl_RawSignal_ESP_07_alt_u8
						>= S_Minimum_NET_ESP_07_alt_SP0_SC1_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_07_alt_u8
								<= S_Maximum_NET_ESP_07_alt_SP0_SC1_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_07_alt in Bit 4 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 4,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_07_alt_SP0_SC1_u8_Rx,
									rba_ComScl_RawSignal_ESP_07_alt_u8,
									S_Maximum_APP_ESP_07_alt_SP0_SC1_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : TSG_BT_1_alt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_TSG_BT_1_alt_u8
						>= S_Minimum_NET_TSG_BT_1_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_TSG_BT_1_alt_u8
								<= S_Maximum_NET_TSG_BT_1_alt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal TSG_BT_1_alt in Bit 0 of ReceiveApplicationPort Com_stTSGTOut*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stTSGTOut, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_TSG_BT_1_alt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_TSG_BT_1_alt_u8,
									S_Maximum_APP_TSG_BT_1_alt_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : TSG_HL_1_alt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_TSG_HL_1_alt_u8
						>= S_Minimum_NET_TSG_HL_1_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_TSG_HL_1_alt_u8
								<= S_Maximum_NET_TSG_HL_1_alt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal TSG_HL_1_alt in Bit 1 of ReceiveApplicationPort Com_stTSGTOut*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stTSGTOut, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_TSG_HL_1_alt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_TSG_HL_1_alt_u8,
									S_Maximum_APP_TSG_HL_1_alt_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : TSG_HR_1_alt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_TSG_HR_1_alt_u8
						>= S_Minimum_NET_TSG_HR_1_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_TSG_HR_1_alt_u8
								<= S_Maximum_NET_TSG_HR_1_alt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal TSG_HR_1_alt in Bit 2 of ReceiveApplicationPort Com_stTSGTOut*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stTSGTOut, 2,

							rba_ComScl_Bound(
									S_Minimum_APP_TSG_HR_1_alt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_TSG_HR_1_alt_u8,
									S_Maximum_APP_TSG_HR_1_alt_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : Klima_Sensor_02_alt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_Klima_Sensor_02_alt_u8
						>= S_Minimum_NET_Klima_Sensor_02_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Klima_Sensor_02_alt_u8
								<= S_Maximum_NET_Klima_Sensor_02_alt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal Klima_Sensor_02_alt in Bit 1 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_Klima_Sensor_02_alt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_Klima_Sensor_02_alt_u8,
									S_Maximum_APP_Klima_Sensor_02_alt_SP0_SC0_u8_Rx)

									);

				}

				// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
				//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

				else

				if (

				(rba_ComScl_RawSignal_Klima_Sensor_02_alt_u8
						>= S_Minimum_NET_Klima_Sensor_02_alt_SP0_SC1_u8_Rx)
						&& (rba_ComScl_RawSignal_Klima_Sensor_02_alt_u8
								<= S_Maximum_NET_Klima_Sensor_02_alt_SP0_SC1_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal Klima_Sensor_02_alt in Bit 1 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_Klima_Sensor_02_alt_SP0_SC1_u8_Rx,
									rba_ComScl_RawSignal_Klima_Sensor_02_alt_u8,
									S_Maximum_APP_Klima_Sensor_02_alt_SP0_SC1_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : TSG_FT_1_alt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_TSG_FT_1_alt_u8
						>= S_Minimum_NET_TSG_FT_1_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_TSG_FT_1_alt_u8
								<= S_Maximum_NET_TSG_FT_1_alt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal TSG_FT_1_alt in Bit 2 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 2,

							rba_ComScl_Bound(
									S_Minimum_APP_TSG_FT_1_alt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_TSG_FT_1_alt_u8,
									S_Maximum_APP_TSG_FT_1_alt_SP0_SC0_u8_Rx)

									);

				}

				// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
				//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

				else

				if (

				(rba_ComScl_RawSignal_TSG_FT_1_alt_u8
						>= S_Minimum_NET_TSG_FT_1_alt_SP0_SC1_u8_Rx)
						&& (rba_ComScl_RawSignal_TSG_FT_1_alt_u8
								<= S_Maximum_NET_TSG_FT_1_alt_SP0_SC1_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal TSG_FT_1_alt in Bit 2 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 2,

							rba_ComScl_Bound(
									S_Minimum_APP_TSG_FT_1_alt_SP0_SC1_u8_Rx,
									rba_ComScl_RawSignal_TSG_FT_1_alt_u8,
									S_Maximum_APP_TSG_FT_1_alt_SP0_SC1_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : QSP_01_alt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_QSP_01_alt_u8
						>= S_Minimum_NET_QSP_01_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_QSP_01_alt_u8
								<= S_Maximum_NET_QSP_01_alt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal QSP_01_alt in Bit 0 of ReceiveApplicationPort Com_stQSPTOut*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stQSPTOut, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_QSP_01_alt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_QSP_01_alt_u8,
									S_Maximum_APP_QSP_01_alt_SP0_SC0_u8_Rx)

									);

				}

				// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
				//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

				else

				if (

				(rba_ComScl_RawSignal_QSP_01_alt_u8
						>= S_Minimum_NET_QSP_01_alt_SP0_SC1_u8_Rx)
						&& (rba_ComScl_RawSignal_QSP_01_alt_u8
								<= S_Maximum_NET_QSP_01_alt_SP0_SC1_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal QSP_01_alt in Bit 0 of ReceiveApplicationPort Com_stQSPTOut*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stQSPTOut, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_QSP_01_alt_SP0_SC1_u8_Rx,
									rba_ComScl_RawSignal_QSP_01_alt_u8,
									S_Maximum_APP_QSP_01_alt_SP0_SC1_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : Parkhilfe_01_alt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_Parkhilfe_01_alt_u8
						>= S_Minimum_NET_Parkhilfe_01_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Parkhilfe_01_alt_u8
								<= S_Maximum_NET_Parkhilfe_01_alt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal Parkhilfe_01_alt in Bit 6 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 6,

							rba_ComScl_Bound(
									S_Minimum_APP_Parkhilfe_01_alt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_Parkhilfe_01_alt_u8,
									S_Maximum_APP_Parkhilfe_01_alt_SP0_SC0_u8_Rx)

									);

				}

				// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
				//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

				else

				if (

				(rba_ComScl_RawSignal_Parkhilfe_01_alt_u8
						>= S_Minimum_NET_Parkhilfe_01_alt_SP0_SC1_u8_Rx)
						&& (rba_ComScl_RawSignal_Parkhilfe_01_alt_u8
								<= S_Maximum_NET_Parkhilfe_01_alt_SP0_SC1_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal Parkhilfe_01_alt in Bit 6 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 6,

							rba_ComScl_Bound(
									S_Minimum_APP_Parkhilfe_01_alt_SP0_SC1_u8_Rx,
									rba_ComScl_RawSignal_Parkhilfe_01_alt_u8,
									S_Maximum_APP_Parkhilfe_01_alt_SP0_SC1_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : Fahrwerk_02_alt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_Fahrwerk_02_alt_u8
						>= S_Minimum_NET_Fahrwerk_02_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Fahrwerk_02_alt_u8
								<= S_Maximum_NET_Fahrwerk_02_alt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal Fahrwerk_02_alt in Bit 1 of ReceiveApplicationPort Com_stFATOut*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stFATOut, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_Fahrwerk_02_alt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_Fahrwerk_02_alt_u8,
									S_Maximum_APP_Fahrwerk_02_alt_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BCM1_MH_WIV_Schalter */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_BCM1_MH_WIV_Schalter_u8
						>= S_Minimum_NET_BCM1_MH_WIV_Schalter_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM1_MH_WIV_Schalter_u8
								<= S_Maximum_NET_BCM1_MH_WIV_Schalter_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal BCM1_MH_WIV_Schalter in Bit 0 of ReceiveApplicationPort Com_stHood*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stHood, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_BCM1_MH_WIV_Schalter_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_BCM1_MH_WIV_Schalter_u8,
									S_Maximum_APP_BCM1_MH_WIV_Schalter_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : Wischer_vorne_aktiv */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_Wischer_vorne_aktiv_u8
						>= S_Minimum_NET_Wischer_vorne_aktiv_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Wischer_vorne_aktiv_u8
								<= S_Maximum_NET_Wischer_vorne_aktiv_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					Com_stWiper =

					rba_ComScl_Bound(
							S_Minimum_APP_Wischer_vorne_aktiv_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_Wischer_vorne_aktiv_u8,
							S_Maximum_APP_Wischer_vorne_aktiv_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BCM1_Rueckfahrlicht_Schalter */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_BCM1_Rueckfahrlicht_Schalter_u8
						>= S_Minimum_NET_BCM1_Rueckfahrlicht_Schalter_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM1_Rueckfahrlicht_Schalter_u8
								<= S_Maximum_NET_BCM1_Rueckfahrlicht_Schalter_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_BCM1_Rueckfahrlicht_Schalter; SigMappingKey BCM1_Rueckfahrlicht_Schalter_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stGearRvs =

							rba_ComScl_Bound(
									S_Minimum_APP_BCM1_Rueckfahrlicht_Schalter_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_BCM1_Rueckfahrlicht_Schalter_u8,
									S_Maximum_APP_BCM1_Rueckfahrlicht_Schalter_SP0_SC0_u8_Rx)

									;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Codierung_ADS */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_Codierung_ADS_u8
						>= S_Minimum_NET_ESP_Codierung_ADS_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Codierung_ADS_u8
								<= S_Maximum_NET_ESP_Codierung_ADS_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_Codierung_ADS; SigMappingKey ESP_Codierung_ADS_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stADS =

					rba_ComScl_Bound(
							S_Minimum_APP_ESP_Codierung_ADS_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_Codierung_ADS_u8,
							S_Maximum_APP_ESP_Codierung_ADS_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : QSP_StartStopp_Info */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_QSP_StartStopp_Info_u8
						>= S_Minimum_NET_QSP_StartStopp_Info_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_QSP_StartStopp_Info_u8
								<= S_Maximum_NET_QSP_StartStopp_Info_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_QSP_StartStopp_Info; SigMappingKey QSP_StartStopp_Info_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stQSPStrtStop =

					rba_ComScl_Bound(
							S_Minimum_APP_QSP_StartStopp_Info_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_QSP_StartStopp_Info_u8,
							S_Maximum_APP_QSP_StartStopp_Info_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : FA_StartStopp_Info */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_FA_StartStopp_Info_u8
						>= S_Minimum_NET_FA_StartStopp_Info_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_FA_StartStopp_Info_u8
								<= S_Maximum_NET_FA_StartStopp_Info_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_FA_StartStopp_Info; SigMappingKey FA_StartStopp_Info_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stFAStrtStop =

					rba_ComScl_Bound(
							S_Minimum_APP_FA_StartStopp_Info_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_FA_StartStopp_Info_u8,
							S_Maximum_APP_FA_StartStopp_Info_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : PH_StartStopp_Info */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_PH_StartStopp_Info_u8
						>= S_Minimum_NET_PH_StartStopp_Info_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_PH_StartStopp_Info_u8
								<= S_Maximum_NET_PH_StartStopp_Info_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_PH_StartStopp_Info; SigMappingKey PH_StartStopp_Info_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stParkAsstStrtStop =

					rba_ComScl_Bound(
							S_Minimum_APP_PH_StartStopp_Info_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_PH_StartStopp_Info_u8,
							S_Maximum_APP_PH_StartStopp_Info_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : FT_Tuer_geoeffnet */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_FT_Tuer_geoeffnet_u8
						>= S_Minimum_NET_FT_Tuer_geoeffnet_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_FT_Tuer_geoeffnet_u8
								<= S_Maximum_NET_FT_Tuer_geoeffnet_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal FT_Tuer_geoeffnet in Bit 0 of ReceiveApplicationPort Com_stDoor*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stDoor, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_FT_Tuer_geoeffnet_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_FT_Tuer_geoeffnet_u8,
									S_Maximum_APP_FT_Tuer_geoeffnet_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : FT_Sperrklinke */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_FT_Sperrklinke_u8
						>= S_Minimum_NET_FT_Sperrklinke_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_FT_Sperrklinke_u8
								<= S_Maximum_NET_FT_Sperrklinke_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal FT_Sperrklinke in Bit 0 of ReceiveApplicationPort Com_stDoorLckDrv*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stDoorLckDrv, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_FT_Sperrklinke_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_FT_Sperrklinke_u8,
									S_Maximum_APP_FT_Sperrklinke_SP0_SC0_u8_Rx)

									);

				}

				// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
				//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

				else

				if (

				(rba_ComScl_RawSignal_FT_Sperrklinke_u8
						>= S_Minimum_NET_FT_Sperrklinke_SP0_SC1_u8_Rx)
						&& (rba_ComScl_RawSignal_FT_Sperrklinke_u8
								<= S_Maximum_NET_FT_Sperrklinke_SP0_SC1_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal FT_Sperrklinke in Bit 0 of ReceiveApplicationPort Com_stDoorLckDrv*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stDoorLckDrv, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_FT_Sperrklinke_SP0_SC1_u8_Rx,
									rba_ComScl_RawSignal_FT_Sperrklinke_u8,
									S_Maximum_APP_FT_Sperrklinke_SP0_SC1_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BCM1_OBD_FStatus_ATemp */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_BCM1_OBD_FStatus_ATemp_u8
						>= S_Minimum_NET_BCM1_OBD_FStatus_ATemp_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM1_OBD_FStatus_ATemp_u8
								<= S_Maximum_NET_BCM1_OBD_FStatus_ATemp_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_BCM1_OBD_FStatus_ATemp; SigMappingKey BCM1_OBD_FStatus_ATemp_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stEnvTErr =

					rba_ComScl_Bound(
							S_Minimum_APP_BCM1_OBD_FStatus_ATemp_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_BCM1_OBD_FStatus_ATemp_u8,
							S_Maximum_APP_BCM1_OBD_FStatus_ATemp_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BCM1_Aussen_Temp_ungef */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_BCM1_Aussen_Temp_ungef_u8
						>= S_Minimum_NET_BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM1_Aussen_Temp_ungef_u8
								<= S_Maximum_NET_BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_BCM1_Aussen_Temp_ungef; SigMappingKey BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_tEnvTUnFlt =

					rba_ComScl_ConvertIn2Out_AB(
							rba_ComScl_RawSignal_BCM1_Aussen_Temp_ungef_u8,
							BCM1_Aussen_Temp_ungef_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BCM1_Oeldruck_Schalter */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_BCM1_Oeldruck_Schalter_u8
						>= S_Minimum_NET_BCM1_Oeldruck_Schalter_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM1_Oeldruck_Schalter_u8
								<= S_Maximum_NET_BCM1_Oeldruck_Schalter_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal BCM1_Oeldruck_Schalter in Bit 1 of ReceiveApplicationPort Com_stOilPres*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stOilPres, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_BCM1_Oeldruck_Schalter_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_BCM1_Oeldruck_Schalter_u8,
									S_Maximum_APP_BCM1_Oeldruck_Schalter_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BT_Tuer_geoeffnet */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_BT_Tuer_geoeffnet_u8
						>= S_Minimum_NET_BT_Tuer_geoeffnet_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BT_Tuer_geoeffnet_u8
								<= S_Maximum_NET_BT_Tuer_geoeffnet_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal BT_Tuer_geoeffnet in Bit 1 of ReceiveApplicationPort Com_stDoor*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stDoor, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_BT_Tuer_geoeffnet_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_BT_Tuer_geoeffnet_u8,
									S_Maximum_APP_BT_Tuer_geoeffnet_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : HL_Tuer_geoeffnet */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_HL_Tuer_geoeffnet_u8
						>= S_Minimum_NET_HL_Tuer_geoeffnet_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_HL_Tuer_geoeffnet_u8
								<= S_Maximum_NET_HL_Tuer_geoeffnet_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal HL_Tuer_geoeffnet in Bit 2 of ReceiveApplicationPort Com_stDoor*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stDoor, 2,

							rba_ComScl_Bound(
									S_Minimum_APP_HL_Tuer_geoeffnet_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_HL_Tuer_geoeffnet_u8,
									S_Maximum_APP_HL_Tuer_geoeffnet_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : HR_Tuer_geoeffnet */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_HR_Tuer_geoeffnet_u8
						>= S_Minimum_NET_HR_Tuer_geoeffnet_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_HR_Tuer_geoeffnet_u8
								<= S_Maximum_NET_HR_Tuer_geoeffnet_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal HR_Tuer_geoeffnet in Bit 3 of ReceiveApplicationPort Com_stDoor*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stDoor, 3,

							rba_ComScl_Bound(
									S_Minimum_APP_HR_Tuer_geoeffnet_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_HR_Tuer_geoeffnet_u8,
									S_Maximum_APP_HR_Tuer_geoeffnet_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BCM1_Schalter_StartStopp */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_BCM1_Schalter_StartStopp_u8
						>= S_Minimum_NET_BCM1_Schalter_StartStopp_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM1_Schalter_StartStopp_u8
								<= S_Maximum_NET_BCM1_Schalter_StartStopp_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_BCM1_Schalter_StartStopp; SigMappingKey BCM1_Schalter_StartStopp_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stStrtStopSwt =

							rba_ComScl_Bound(
									S_Minimum_APP_BCM1_Schalter_StartStopp_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_BCM1_Schalter_StartStopp_u8,
									S_Maximum_APP_BCM1_Schalter_StartStopp_SP0_SC0_u8_Rx)

									;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_Gateway_05_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : BCM1_02_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : Wischer_01_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BCM1_01_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_07_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : TSG_BT_1_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : TSG_HL_1_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : TSG_HR_1_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : Klima_Sensor_02_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : TSG_FT_1_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : QSP_01_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : Parkhilfe_01_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : Fahrwerk_02_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BCM1_MH_WIV_Schalter */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : Wischer_vorne_aktiv */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BCM1_Rueckfahrlicht_Schalter */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Codierung_ADS */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : QSP_StartStopp_Info */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : FA_StartStopp_Info */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : PH_StartStopp_Info */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : FT_Tuer_geoeffnet */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : FT_Sperrklinke */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BCM1_OBD_FStatus_ATemp */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BCM1_Aussen_Temp_ungef */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BCM1_Oeldruck_Schalter */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BT_Tuer_geoeffnet */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : HL_Tuer_geoeffnet */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : HR_Tuer_geoeffnet */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BCM1_Schalter_StartStopp */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_Gateway_05_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

