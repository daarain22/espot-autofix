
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
/* PDU name: ESP_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_ESP_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_ESP_01) {

		/***************************************************************************/
		/* SignalName  : ESP_01_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_01_CHK_u8
						>= S_Minimum_NET_ESP_01_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_01_CHK_u8
								<= S_Maximum_NET_ESP_01_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_01_CHK; SigMappingKey ESP_01_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ESP01Chksum =

					rba_ComScl_Bound(S_Minimum_APP_ESP_01_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_01_CHK_u8,
							S_Maximum_APP_ESP_01_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_01_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_01_BZ_u8
						>= S_Minimum_NET_ESP_01_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_01_BZ_u8
								<= S_Maximum_NET_ESP_01_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_01_BZ; SigMappingKey ESP_01_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctESP01MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_ESP_01_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_01_BZ_u8,
							S_Maximum_APP_ESP_01_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ASR_Moment_langsam */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ASR_Moment_langsam_u16
						>= S_Minimum_NET_ASR_Moment_langsam_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_ASR_Moment_langsam_u16
								<= S_Maximum_NET_ASR_Moment_langsam_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ASR_Moment_langsam; SigMappingKey ASR_Moment_langsam_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_trqInrTCSLead =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_ASR_Moment_langsam_u16,
							ASR_Moment_langsam_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ASR_MSR_Moment_schnell */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ASR_MSR_Moment_schnell_u16
						>= S_Minimum_NET_ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_ASR_MSR_Moment_schnell_u16
								<= S_Maximum_NET_ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ASR_MSR_Moment_schnell; SigMappingKey ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_trqInrTCSDCSDes =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_ASR_MSR_Moment_schnell_u16,
							ASR_MSR_Moment_schnell_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_v_Signal */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_v_Signal_u16
						>= S_Minimum_NET_ESP_v_Signal_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_ESP_v_Signal_u16
								<= S_Maximum_NET_ESP_v_Signal_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_v_Signal; SigMappingKey ESP_v_Signal_SP0_SC0_u16_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_vVeh =

					rba_ComScl_Bound(S_Minimum_APP_ESP_v_Signal_SP0_SC0_u16_Rx,
							rba_ComScl_RawSignal_ESP_v_Signal_u16,
							S_Maximum_APP_ESP_v_Signal_SP0_SC0_u16_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ASR_Tastung_passiv */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ASR_Tastung_passiv_u8
						>= S_Minimum_NET_ASR_Tastung_passiv_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ASR_Tastung_passiv_u8
								<= S_Maximum_NET_ASR_Tastung_passiv_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ASR_Tastung_passiv in Bit 8 of ReceiveApplicationPort Com_stBrk*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stBrk, 8,

							rba_ComScl_Bound(
									S_Minimum_APP_ASR_Tastung_passiv_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ASR_Tastung_passiv_u8,
									S_Maximum_APP_ASR_Tastung_passiv_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Tastung_passiv */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_Tastung_passiv_u8
						>= S_Minimum_NET_ESP_Tastung_passiv_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Tastung_passiv_u8
								<= S_Maximum_NET_ESP_Tastung_passiv_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_Tastung_passiv in Bit 9 of ReceiveApplicationPort Com_stBrk*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stBrk, 9,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_Tastung_passiv_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_Tastung_passiv_u8,
									S_Maximum_APP_ESP_Tastung_passiv_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Systemstatus */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_Systemstatus_u8
						>= S_Minimum_NET_ESP_Systemstatus_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Systemstatus_u8
								<= S_Maximum_NET_ESP_Systemstatus_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_Systemstatus in Bit 6 of ReceiveApplicationPort Com_stBrk*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stBrk, 6,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_Systemstatus_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_Systemstatus_u8,
									S_Maximum_APP_ESP_Systemstatus_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_Schlechtweg */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_OBD_Schlechtweg_u8
						>= S_Minimum_NET_OBD_Schlechtweg_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_OBD_Schlechtweg_u8
								<= S_Maximum_NET_OBD_Schlechtweg_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal OBD_Schlechtweg in Bit 0 of ReceiveApplicationPort Com_stWhlAccLim*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stWhlAccLim, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_OBD_Schlechtweg_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_OBD_Schlechtweg_u8,
									S_Maximum_APP_OBD_Schlechtweg_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_QBit_Schlechtweg */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_OBD_QBit_Schlechtweg_u8
						>= S_Minimum_NET_OBD_QBit_Schlechtweg_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_OBD_QBit_Schlechtweg_u8
								<= S_Maximum_NET_OBD_QBit_Schlechtweg_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal OBD_QBit_Schlechtweg in Bit 1 of ReceiveApplicationPort Com_stWhlAccLim*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stWhlAccLim, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_OBD_QBit_Schlechtweg_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_OBD_QBit_Schlechtweg_u8,
									S_Maximum_APP_OBD_QBit_Schlechtweg_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_QBit_v_Signal */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_QBit_v_Signal_u8
						>= S_Minimum_NET_ESP_QBit_v_Signal_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_QBit_v_Signal_u8
								<= S_Maximum_NET_ESP_QBit_v_Signal_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_QBit_v_Signal; SigMappingKey ESP_QBit_v_Signal_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stVehVErr =

					rba_ComScl_Bound(
							S_Minimum_APP_ESP_QBit_v_Signal_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_QBit_v_Signal_u8,
							S_Maximum_APP_ESP_QBit_v_Signal_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ABS_Bremsung */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ABS_Bremsung_u8
						>= S_Minimum_NET_ABS_Bremsung_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ABS_Bremsung_u8
								<= S_Maximum_NET_ABS_Bremsung_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ABS_Bremsung in Bit 2 of ReceiveApplicationPort Com_stBrk*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stBrk, 2,

							rba_ComScl_Bound(
									S_Minimum_APP_ABS_Bremsung_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ABS_Bremsung_u8,
									S_Maximum_APP_ABS_Bremsung_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ASR_Anf */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ASR_Anf_u8
						>= S_Minimum_NET_ASR_Anf_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ASR_Anf_u8
								<= S_Maximum_NET_ASR_Anf_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ASR_Anf in Bit 0 of ReceiveApplicationPort Com_stESPDem*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stESPDem, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_ASR_Anf_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ASR_Anf_u8,
									S_Maximum_APP_ASR_Anf_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : MSR_Anf */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_MSR_Anf_u8
						>= S_Minimum_NET_MSR_Anf_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_MSR_Anf_u8
								<= S_Maximum_NET_MSR_Anf_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal MSR_Anf in Bit 1 of ReceiveApplicationPort Com_stESPDem*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stESPDem, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_MSR_Anf_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_MSR_Anf_u8,
									S_Maximum_APP_MSR_Anf_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : EBV_Eingriff */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_EBV_Eingriff_u8
						>= S_Minimum_NET_EBV_Eingriff_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EBV_Eingriff_u8
								<= S_Maximum_NET_EBV_Eingriff_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal EBV_Eingriff in Bit 7 of ReceiveApplicationPort Com_stBrk*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stBrk, 7,

							rba_ComScl_Bound(
									S_Minimum_APP_EBV_Eingriff_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_EBV_Eingriff_u8,
									S_Maximum_APP_EBV_Eingriff_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : EDS_Eingriff */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_EDS_Eingriff_u8
						>= S_Minimum_NET_EDS_Eingriff_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EDS_Eingriff_u8
								<= S_Maximum_NET_EDS_Eingriff_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal EDS_Eingriff in Bit 3 of ReceiveApplicationPort Com_stBrk*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stBrk, 3,

							rba_ComScl_Bound(
									S_Minimum_APP_EDS_Eingriff_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_EDS_Eingriff_u8,
									S_Maximum_APP_EDS_Eingriff_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_Eingriff */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_Eingriff_u8
						>= S_Minimum_NET_ESP_Eingriff_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_Eingriff_u8
								<= S_Maximum_NET_ESP_Eingriff_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_Eingriff in Bit 4 of ReceiveApplicationPort Com_stBrk*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stBrk, 4,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_Eingriff_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_Eingriff_u8,
									S_Maximum_APP_ESP_Eingriff_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_ASP */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_ASP_u8
						>= S_Minimum_NET_ESP_ASP_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_ASP_u8
								<= S_Maximum_NET_ESP_ASP_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_ASP; SigMappingKey ESP_ASP_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stASPActv =

					rba_ComScl_Bound(S_Minimum_APP_ESP_ASP_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_ASP_u8,
							S_Maximum_APP_ESP_ASP_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_ESP_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : ESP_01_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_01_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ASR_Moment_langsam */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ASR_MSR_Moment_schnell */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_v_Signal */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ASR_Tastung_passiv */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Tastung_passiv */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Systemstatus */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : OBD_Schlechtweg */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : OBD_QBit_Schlechtweg */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_QBit_v_Signal */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ABS_Bremsung */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ASR_Anf */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : MSR_Anf */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : EBV_Eingriff */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : EDS_Eingriff */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_Eingriff */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_ASP */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_ESP_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

