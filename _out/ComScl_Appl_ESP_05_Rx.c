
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
/* PDU name: ESP_05 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_ESP_05_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_ESP_05) {

		/***************************************************************************/
		/* SignalName  : ESP_05_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_05_CHK_u8
						>= S_Minimum_NET_ESP_05_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_05_CHK_u8
								<= S_Maximum_NET_ESP_05_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_05_CHK; SigMappingKey ESP_05_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ESP05Chksum =

					rba_ComScl_Bound(S_Minimum_APP_ESP_05_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_05_CHK_u8,
							S_Maximum_APP_ESP_05_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_05_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_05_BZ_u8
						>= S_Minimum_NET_ESP_05_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_05_BZ_u8
								<= S_Maximum_NET_ESP_05_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_05_BZ; SigMappingKey ESP_05_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctESP05MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_ESP_05_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_05_BZ_u8,
							S_Maximum_APP_ESP_05_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_QBit_Bremsdruck */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_QBit_Bremsdruck_u8
						>= S_Minimum_NET_ESP_QBit_Bremsdruck_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_QBit_Bremsdruck_u8
								<= S_Maximum_NET_ESP_QBit_Bremsdruck_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_QBit_Bremsdruck; SigMappingKey ESP_QBit_Bremsdruck_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stPBrk =

					rba_ComScl_Bound(
							S_Minimum_APP_ESP_QBit_Bremsdruck_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_QBit_Bremsdruck_u8,
							S_Maximum_APP_ESP_QBit_Bremsdruck_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_QBit_Fahrer_bremst */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_QBit_Fahrer_bremst_u8
						>= S_Minimum_NET_ESP_QBit_Fahrer_bremst_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_QBit_Fahrer_bremst_u8
								<= S_Maximum_NET_ESP_QBit_Fahrer_bremst_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_QBit_Fahrer_bremst in Bit 7 of ReceiveApplicationPort Com_stECD*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stECD, 7,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_QBit_Fahrer_bremst_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_QBit_Fahrer_bremst_u8,
									S_Maximum_APP_ESP_QBit_Fahrer_bremst_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Schwelle_Unterdruck */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_Schwelle_Unterdruck_u8
						>= S_Minimum_NET_ESP_Schwelle_Unterdruck_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Schwelle_Unterdruck_u8
								<= S_Maximum_NET_ESP_Schwelle_Unterdruck_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_Schwelle_Unterdruck; SigMappingKey ESP_Schwelle_Unterdruck_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stBrkBstLP =

					rba_ComScl_Bound(
							S_Minimum_APP_ESP_Schwelle_Unterdruck_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_Schwelle_Unterdruck_u8,
							S_Maximum_APP_ESP_Schwelle_Unterdruck_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Bremsdruck */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_Bremsdruck_u16
						>= S_Minimum_NET_ESP_Bremsdruck_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_ESP_Bremsdruck_u16
								<= S_Maximum_NET_ESP_Bremsdruck_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_Bremsdruck; SigMappingKey ESP_Bremsdruck_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_pBrkWiSign =

					rba_ComScl_ConvertIn2Out_AB(
							rba_ComScl_RawSignal_ESP_Bremsdruck_u16,
							ESP_Bremsdruck_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Fahrer_bremst */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_Fahrer_bremst_u8
						>= S_Minimum_NET_ESP_Fahrer_bremst_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Fahrer_bremst_u8
								<= S_Maximum_NET_ESP_Fahrer_bremst_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_Fahrer_bremst in Bit 3 of ReceiveApplicationPort Com_stECD*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stECD, 3,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_Fahrer_bremst_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_Fahrer_bremst_u8,
									S_Maximum_APP_ESP_Fahrer_bremst_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Verz_TSK_aktiv */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_Verz_TSK_aktiv_u8
						>= S_Minimum_NET_ESP_Verz_TSK_aktiv_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Verz_TSK_aktiv_u8
								<= S_Maximum_NET_ESP_Verz_TSK_aktiv_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_Verz_TSK_aktiv in Bit 0 of ReceiveApplicationPort Com_stECD*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stECD, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_Verz_TSK_aktiv_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_Verz_TSK_aktiv_u8,
									S_Maximum_APP_ESP_Verz_TSK_aktiv_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Lenkeingriff_ADS */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_Lenkeingriff_ADS_u8
						>= S_Minimum_NET_ESP_Lenkeingriff_ADS_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Lenkeingriff_ADS_u8
								<= S_Maximum_NET_ESP_Lenkeingriff_ADS_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_Lenkeingriff_ADS; SigMappingKey ESP_Lenkeingriff_ADS_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stADSActv =

					rba_ComScl_Bound(
							S_Minimum_APP_ESP_Lenkeingriff_ADS_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_Lenkeingriff_ADS_u8,
							S_Maximum_APP_ESP_Lenkeingriff_ADS_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Konsistenz_TSK */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_Konsistenz_TSK_u8
						>= S_Minimum_NET_ESP_Konsistenz_TSK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Konsistenz_TSK_u8
								<= S_Maximum_NET_ESP_Konsistenz_TSK_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_Konsistenz_TSK in Bit 4 of ReceiveApplicationPort Com_stECD*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stECD, 4,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_Konsistenz_TSK_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_Konsistenz_TSK_u8,
									S_Maximum_APP_ESP_Konsistenz_TSK_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Bremsruck_AWV2 */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_Bremsruck_AWV2_u8
						>= S_Minimum_NET_ESP_Bremsruck_AWV2_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Bremsruck_AWV2_u8
								<= S_Maximum_NET_ESP_Bremsruck_AWV2_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_Bremsruck_AWV2; SigMappingKey ESP_Bremsruck_AWV2_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stAWV2Actv =

					rba_ComScl_Bound(
							S_Minimum_APP_ESP_Bremsruck_AWV2_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_Bremsruck_AWV2_u8,
							S_Maximum_APP_ESP_Bremsruck_AWV2_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ECD_Fehler */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ECD_Fehler_u8
						>= S_Minimum_NET_ECD_Fehler_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ECD_Fehler_u8
								<= S_Maximum_NET_ECD_Fehler_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ECD_Fehler in Bit 6 of ReceiveApplicationPort Com_stECD*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stECD, 6,

							rba_ComScl_Bound(
									S_Minimum_APP_ECD_Fehler_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ECD_Fehler_u8,
									S_Maximum_APP_ECD_Fehler_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ECD_nicht_verfuegbar */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ECD_nicht_verfuegbar_u8
						>= S_Minimum_NET_ECD_nicht_verfuegbar_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ECD_nicht_verfuegbar_u8
								<= S_Maximum_NET_ECD_nicht_verfuegbar_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ECD_nicht_verfuegbar in Bit 5 of ReceiveApplicationPort Com_stECD*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stECD, 5,

							rba_ComScl_Bound(
									S_Minimum_APP_ECD_nicht_verfuegbar_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ECD_nicht_verfuegbar_u8,
									S_Maximum_APP_ECD_nicht_verfuegbar_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Status_Bremsentemp */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_Status_Bremsentemp_u8
						>= S_Minimum_NET_ESP_Status_Bremsentemp_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Status_Bremsentemp_u8
								<= S_Maximum_NET_ESP_Status_Bremsentemp_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_Status_Bremsentemp in Bit 1 of ReceiveApplicationPort Com_stECD*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stECD, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_Status_Bremsentemp_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_Status_Bremsentemp_u8,
									S_Maximum_APP_ESP_Status_Bremsentemp_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_HDC_Standby */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_HDC_Standby_u8
						>= S_Minimum_NET_ESP_HDC_Standby_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_HDC_Standby_u8
								<= S_Maximum_NET_ESP_HDC_Standby_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_HDC_Standby; SigMappingKey ESP_HDC_Standby_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stHDCActv =

					rba_ComScl_Bound(
							S_Minimum_APP_ESP_HDC_Standby_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_HDC_Standby_u8,
							S_Maximum_APP_ESP_HDC_Standby_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Rueckwaertsfahrt_erkannt */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_Rueckwaertsfahrt_erkannt_u8
						>= S_Minimum_NET_ESP_Rueckwaertsfahrt_erkannt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Rueckwaertsfahrt_erkannt_u8
								<= S_Maximum_NET_ESP_Rueckwaertsfahrt_erkannt_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_Rueckwaertsfahrt_erkannt; SigMappingKey ESP_Rueckwaertsfahrt_erkannt_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stRevDrv =

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_Rueckwaertsfahrt_erkannt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_Rueckwaertsfahrt_erkannt_u8,
									S_Maximum_APP_ESP_Rueckwaertsfahrt_erkannt_SP0_SC0_u8_Rx)

									;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_StartStopp_Info */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_StartStopp_Info_u8
						>= S_Minimum_NET_ESP_StartStopp_Info_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_StartStopp_Info_u8
								<= S_Maximum_NET_ESP_StartStopp_Info_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_StartStopp_Info; SigMappingKey ESP_StartStopp_Info_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stBrkStrtStop =

					rba_ComScl_Bound(
							S_Minimum_APP_ESP_StartStopp_Info_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_StartStopp_Info_u8,
							S_Maximum_APP_ESP_StartStopp_Info_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_BKV_Unterdruck */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_BKV_Unterdruck_u8
						>= S_Minimum_NET_ESP_BKV_Unterdruck_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_BKV_Unterdruck_u8
								<= S_Maximum_NET_ESP_BKV_Unterdruck_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_BKV_Unterdruck; SigMappingKey ESP_BKV_Unterdruck_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_pBrkBstLP =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_ESP_BKV_Unterdruck_u8,
							ESP_BKV_Unterdruck_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Autohold_aktiv */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_Autohold_aktiv_u8
						>= S_Minimum_NET_ESP_Autohold_aktiv_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Autohold_aktiv_u8
								<= S_Maximum_NET_ESP_Autohold_aktiv_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_Autohold_aktiv; SigMappingKey ESP_Autohold_aktiv_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stHydAutoHld =

					rba_ComScl_Bound(
							S_Minimum_APP_ESP_Autohold_aktiv_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_Autohold_aktiv_u8,
							S_Maximum_APP_ESP_Autohold_aktiv_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ECD_Bremslicht */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ECD_Bremslicht_u8
						>= S_Minimum_NET_ECD_Bremslicht_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ECD_Bremslicht_u8
								<= S_Maximum_NET_ECD_Bremslicht_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ECD_Bremslicht; SigMappingKey ECD_Bremslicht_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stECDBrkLght =

					rba_ComScl_Bound(S_Minimum_APP_ECD_Bremslicht_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ECD_Bremslicht_u8,
							S_Maximum_APP_ECD_Bremslicht_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Status_Bremsdruck */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_Status_Bremsdruck_u8
						>= S_Minimum_NET_ESP_Status_Bremsdruck_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Status_Bremsdruck_u8
								<= S_Maximum_NET_ESP_Status_Bremsdruck_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_Status_Bremsdruck in Bit 2 of ReceiveApplicationPort Com_stECD*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stECD, 2,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_Status_Bremsdruck_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_Status_Bremsdruck_u8,
									S_Maximum_APP_ESP_Status_Bremsdruck_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_ESP_05_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : ESP_05_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_05_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_QBit_Bremsdruck */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_QBit_Fahrer_bremst */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Schwelle_Unterdruck */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Bremsdruck */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Fahrer_bremst */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Verz_TSK_aktiv */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Lenkeingriff_ADS */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Konsistenz_TSK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Bremsruck_AWV2 */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ECD_Fehler */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ECD_nicht_verfuegbar */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Status_Bremsentemp */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_HDC_Standby */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Rueckwaertsfahrt_erkannt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_StartStopp_Info */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_BKV_Unterdruck */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Autohold_aktiv */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ECD_Bremslicht */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Status_Bremsdruck */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_ESP_05_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

