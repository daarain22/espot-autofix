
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
/* PDU name: Klima_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_Klima_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_Klima_01) {

		/***************************************************************************/
		/* SignalName  : KL_Drehz_Anh */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_KL_Drehz_Anh_u8
						>= S_Minimum_NET_KL_Drehz_Anh_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KL_Drehz_Anh_u8
								<= S_Maximum_NET_KL_Drehz_Anh_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal KL_Drehz_Anh in Bit 1 of ReceiveApplicationPort Com_stAC*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAC, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_KL_Drehz_Anh_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_KL_Drehz_Anh_u8,
									S_Maximum_APP_KL_Drehz_Anh_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KL_Vorwarn_Komp_ein */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_KL_Vorwarn_Komp_ein_u8
						>= S_Minimum_NET_KL_Vorwarn_Komp_ein_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KL_Vorwarn_Komp_ein_u8
								<= S_Maximum_NET_KL_Vorwarn_Komp_ein_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal KL_Vorwarn_Komp_ein in Bit 5 of ReceiveApplicationPort Com_stAC*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAC, 5,

							rba_ComScl_Bound(
									S_Minimum_APP_KL_Vorwarn_Komp_ein_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_KL_Vorwarn_Komp_ein_u8,
									S_Maximum_APP_KL_Vorwarn_Komp_ein_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KL_Vorwarn_HHS_ein */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_KL_Vorwarn_HHS_ein_u8
						>= S_Minimum_NET_KL_Vorwarn_HHS_ein_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KL_Vorwarn_HHS_ein_u8
								<= S_Maximum_NET_KL_Vorwarn_HHS_ein_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal KL_Vorwarn_HHS_ein in Bit 3 of ReceiveApplicationPort Com_stAC*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAC, 3,

							rba_ComScl_Bound(
									S_Minimum_APP_KL_Vorwarn_HHS_ein_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_KL_Vorwarn_HHS_ein_u8,
									S_Maximum_APP_KL_Vorwarn_HHS_ein_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KL_Vorwarn_HFS_ein */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_KL_Vorwarn_HFS_ein_u8
						>= S_Minimum_NET_KL_Vorwarn_HFS_ein_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KL_Vorwarn_HFS_ein_u8
								<= S_Maximum_NET_KL_Vorwarn_HFS_ein_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal KL_Vorwarn_HFS_ein in Bit 4 of ReceiveApplicationPort Com_stAC*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAC, 4,

							rba_ComScl_Bound(
									S_Minimum_APP_KL_Vorwarn_HFS_ein_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_KL_Vorwarn_HFS_ein_u8,
									S_Maximum_APP_KL_Vorwarn_HFS_ein_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KL_Last_Kompr */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KL_Last_Kompr_u8
						>= S_Minimum_NET_KL_Last_Kompr_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KL_Last_Kompr_u8
								<= S_Maximum_NET_KL_Last_Kompr_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KL_Last_Kompr; SigMappingKey KL_Last_Kompr_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_trqACCmpr =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_KL_Last_Kompr_u8,
							KL_Last_Kompr_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KL_Anf_KL */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KL_Anf_KL_u8
						>= S_Minimum_NET_KL_Anf_KL_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KL_Anf_KL_u8
								<= S_Maximum_NET_KL_Anf_KL_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KL_Anf_KL; SigMappingKey KL_Anf_KL_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_rClgFan =

					rba_ComScl_ConvertIn2Out(rba_ComScl_RawSignal_KL_Anf_KL_u8,
							KL_Anf_KL_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KL_4_Zonen */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KL_4_Zonen_u8
						>= S_Minimum_NET_KL_4_Zonen_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KL_4_Zonen_u8
								<= S_Maximum_NET_KL_4_Zonen_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KL_4_Zonen; SigMappingKey KL_4_Zonen_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal KL_4_Zonen in Bit 7 of ReceiveApplicationPort Com_stAC*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAC, 7,

							rba_ComScl_Bound(
									S_Minimum_APP_KL_4_Zonen_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_KL_4_Zonen_u8,
									S_Maximum_APP_KL_4_Zonen_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KL_Zustand */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_KL_Zustand_u8
						>= S_Minimum_NET_KL_Zustand_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KL_Zustand_u8
								<= S_Maximum_NET_KL_Zustand_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal KL_Zustand in Bit 0 of ReceiveApplicationPort Com_stAC*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAC, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_KL_Zustand_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_KL_Zustand_u8,
									S_Maximum_APP_KL_Zustand_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KL_Thermomanagement */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KL_Thermomanagement_u8
						>= S_Minimum_NET_KL_Thermomanagement_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KL_Thermomanagement_u8
								<= S_Maximum_NET_KL_Thermomanagement_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KL_Thermomanagement; SigMappingKey KL_Thermomanagement_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stThmMng =

					rba_ComScl_Bound(
							S_Minimum_APP_KL_Thermomanagement_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_KL_Thermomanagement_u8,
							S_Maximum_APP_KL_Thermomanagement_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KL_StartStopp_Info */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KL_StartStopp_Info_u8
						>= S_Minimum_NET_KL_StartStopp_Info_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KL_StartStopp_Info_u8
								<= S_Maximum_NET_KL_StartStopp_Info_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KL_StartStopp_Info; SigMappingKey KL_StartStopp_Info_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stACStrtStop =

					rba_ComScl_Bound(
							S_Minimum_APP_KL_StartStopp_Info_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_KL_StartStopp_Info_u8,
							S_Maximum_APP_KL_StartStopp_Info_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KL_el_Zuheizer_Stufe */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KL_el_Zuheizer_Stufe_u8
						>= S_Minimum_NET_KL_el_Zuheizer_Stufe_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KL_el_Zuheizer_Stufe_u8
								<= S_Maximum_NET_KL_el_Zuheizer_Stufe_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KL_el_Zuheizer_Stufe; SigMappingKey KL_el_Zuheizer_Stufe_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stWtHtrStp =

					rba_ComScl_Bound(
							S_Minimum_APP_KL_el_Zuheizer_Stufe_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_KL_el_Zuheizer_Stufe_u8,
							S_Maximum_APP_KL_el_Zuheizer_Stufe_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KL_Diag_Absperrvent */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_KL_Diag_Absperrvent_u8
						>= S_Minimum_NET_KL_Diag_Absperrvent_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KL_Diag_Absperrvent_u8
								<= S_Maximum_NET_KL_Diag_Absperrvent_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					Com_stShOffVlvDiag =

					rba_ComScl_Bound(
							S_Minimum_APP_KL_Diag_Absperrvent_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_KL_Diag_Absperrvent_u8,
							S_Maximum_APP_KL_Diag_Absperrvent_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_Klima_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : KL_Drehz_Anh */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KL_Vorwarn_Komp_ein */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KL_Vorwarn_HHS_ein */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KL_Vorwarn_HFS_ein */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KL_Last_Kompr */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KL_Anf_KL */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KL_4_Zonen */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KL_Zustand */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KL_Thermomanagement */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KL_StartStopp_Info */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KL_el_Zuheizer_Stufe */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KL_Diag_Absperrvent */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_Klima_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

