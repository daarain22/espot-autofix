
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
/* PDU name: LS_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_LS_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_LS_01) {

		/***************************************************************************/
		/* SignalName  : LS_01_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_LS_01_CHK_u8
						>= S_Minimum_NET_LS_01_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_01_CHK_u8
								<= S_Maximum_NET_LS_01_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_LS_01_CHK; SigMappingKey LS_01_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_LS01Chksum =

					rba_ComScl_Bound(S_Minimum_APP_LS_01_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_LS_01_CHK_u8,
							S_Maximum_APP_LS_01_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LS_01_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_LS_01_BZ_u8
						>= S_Minimum_NET_LS_01_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_01_BZ_u8
								<= S_Maximum_NET_LS_01_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_LS_01_BZ; SigMappingKey LS_01_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctLS01MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_LS_01_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_LS_01_BZ_u8,
							S_Maximum_APP_LS_01_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LS_Hauptschalter */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_LS_Hauptschalter_u8
						>= S_Minimum_NET_LS_Hauptschalter_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_Hauptschalter_u8
								<= S_Maximum_NET_LS_Hauptschalter_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal LS_Hauptschalter in Bit 0 of ReceiveApplicationPort Com_stCrCtlPan*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stCrCtlPan, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_LS_Hauptschalter_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_LS_Hauptschalter_u8,
									S_Maximum_APP_LS_Hauptschalter_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LS_Abbrechen */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_LS_Abbrechen_u8
						>= S_Minimum_NET_LS_Abbrechen_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_Abbrechen_u8
								<= S_Maximum_NET_LS_Abbrechen_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal LS_Abbrechen in Bit 1 of ReceiveApplicationPort Com_stCrCtlPan*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stCrCtlPan, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_LS_Abbrechen_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_LS_Abbrechen_u8,
									S_Maximum_APP_LS_Abbrechen_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LS_Typ_Hauptschalter */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_LS_Typ_Hauptschalter_u8
						>= S_Minimum_NET_LS_Typ_Hauptschalter_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_Typ_Hauptschalter_u8
								<= S_Maximum_NET_LS_Typ_Hauptschalter_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal LS_Typ_Hauptschalter in Bit 14 of ReceiveApplicationPort Com_stCrCtlPan*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stCrCtlPan, 14,

							rba_ComScl_Bound(
									S_Minimum_APP_LS_Typ_Hauptschalter_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_LS_Typ_Hauptschalter_u8,
									S_Maximum_APP_LS_Typ_Hauptschalter_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LS_Limiter */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_LS_Limiter_u8
						>= S_Minimum_NET_LS_Limiter_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_Limiter_u8
								<= S_Maximum_NET_LS_Limiter_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal LS_Limiter in Bit 12 of ReceiveApplicationPort Com_stCrCtlPan*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stCrCtlPan, 12,

							rba_ComScl_Bound(
									S_Minimum_APP_LS_Limiter_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_LS_Limiter_u8,
									S_Maximum_APP_LS_Limiter_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LS_Tip_Setzen */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_LS_Tip_Setzen_u8
						>= S_Minimum_NET_LS_Tip_Setzen_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_Tip_Setzen_u8
								<= S_Maximum_NET_LS_Tip_Setzen_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal LS_Tip_Setzen in Bit 6 of ReceiveApplicationPort Com_stCrCtlPan*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stCrCtlPan, 6,

							rba_ComScl_Bound(
									S_Minimum_APP_LS_Tip_Setzen_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_LS_Tip_Setzen_u8,
									S_Maximum_APP_LS_Tip_Setzen_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LS_Tip_Hoch */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_LS_Tip_Hoch_u8
						>= S_Minimum_NET_LS_Tip_Hoch_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_Tip_Hoch_u8
								<= S_Maximum_NET_LS_Tip_Hoch_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal LS_Tip_Hoch in Bit 3 of ReceiveApplicationPort Com_stCrCtlPan*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stCrCtlPan, 3,

							rba_ComScl_Bound(
									S_Minimum_APP_LS_Tip_Hoch_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_LS_Tip_Hoch_u8,
									S_Maximum_APP_LS_Tip_Hoch_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LS_Tip_Runter */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_LS_Tip_Runter_u8
						>= S_Minimum_NET_LS_Tip_Runter_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_Tip_Runter_u8
								<= S_Maximum_NET_LS_Tip_Runter_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal LS_Tip_Runter in Bit 2 of ReceiveApplicationPort Com_stCrCtlPan*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stCrCtlPan, 2,

							rba_ComScl_Bound(
									S_Minimum_APP_LS_Tip_Runter_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_LS_Tip_Runter_u8,
									S_Maximum_APP_LS_Tip_Runter_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LS_Tip_Wiederaufnahme */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_LS_Tip_Wiederaufnahme_u8
						>= S_Minimum_NET_LS_Tip_Wiederaufnahme_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_Tip_Wiederaufnahme_u8
								<= S_Maximum_NET_LS_Tip_Wiederaufnahme_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal LS_Tip_Wiederaufnahme in Bit 7 of ReceiveApplicationPort Com_stCrCtlPan*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stCrCtlPan, 7,

							rba_ComScl_Bound(
									S_Minimum_APP_LS_Tip_Wiederaufnahme_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_LS_Tip_Wiederaufnahme_u8,
									S_Maximum_APP_LS_Tip_Wiederaufnahme_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LS_Fehler */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_LS_Fehler_u8
						>= S_Minimum_NET_LS_Fehler_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_Fehler_u8
								<= S_Maximum_NET_LS_Fehler_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal LS_Fehler in Bit 13 of ReceiveApplicationPort Com_stCrCtlPan*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stCrCtlPan, 13,

							rba_ComScl_Bound(
									S_Minimum_APP_LS_Fehler_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_LS_Fehler_u8,
									S_Maximum_APP_LS_Fehler_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LS_Codierung */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_LS_Codierung_u8
						>= S_Minimum_NET_LS_Codierung_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_Codierung_u8
								<= S_Maximum_NET_LS_Codierung_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_LS_Codierung; SigMappingKey LS_Codierung_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stCrCtlPanCod =

					rba_ComScl_Bound(S_Minimum_APP_LS_Codierung_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_LS_Codierung_u8,
							S_Maximum_APP_LS_Codierung_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LS_Tip_Stufe_2 */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_LS_Tip_Stufe_2_u8
						>= S_Minimum_NET_LS_Tip_Stufe_2_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_Tip_Stufe_2_u8
								<= S_Maximum_NET_LS_Tip_Stufe_2_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal LS_Tip_Stufe_2 in Bit 11 of ReceiveApplicationPort Com_stCrCtlPan*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stCrCtlPan, 11,

							rba_ComScl_Bound(
									S_Minimum_APP_LS_Tip_Stufe_2_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_LS_Tip_Stufe_2_u8,
									S_Maximum_APP_LS_Tip_Stufe_2_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LS_GRA_ACC_2stufig */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_LS_GRA_ACC_2stufig_u8
						>= S_Minimum_NET_LS_GRA_ACC_2stufig_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LS_GRA_ACC_2stufig_u8
								<= S_Maximum_NET_LS_GRA_ACC_2stufig_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal LS_GRA_ACC_2stufig in Bit 10 of ReceiveApplicationPort Com_stCrCtlPan*/
					/****************************************************************************/

					Bfx_PutBit_u16u8u8(&Com_stCrCtlPan, 10,

							rba_ComScl_Bound(
									S_Minimum_APP_LS_GRA_ACC_2stufig_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_LS_GRA_ACC_2stufig_u8,
									S_Maximum_APP_LS_GRA_ACC_2stufig_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_LS_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : LS_01_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LS_01_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LS_Hauptschalter */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LS_Abbrechen */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LS_Typ_Hauptschalter */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LS_Limiter */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LS_Tip_Setzen */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LS_Tip_Hoch */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LS_Tip_Runter */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LS_Tip_Wiederaufnahme */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LS_Fehler */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LS_Codierung */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LS_Tip_Stufe_2 */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LS_GRA_ACC_2stufig */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_LS_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

