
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
/* PDU name: Getriebe_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_Getriebe_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_Getriebe_01) {

		/***************************************************************************/
		/* SignalName  : Getriebe_01_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_Getriebe_01_CHK_u8
						>= S_Minimum_NET_Getriebe_01_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Getriebe_01_CHK_u8
								<= S_Maximum_NET_Getriebe_01_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_Getriebe_01_CHK; SigMappingKey Getriebe_01_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_GBX01Chksum =

					rba_ComScl_Bound(
							S_Minimum_APP_Getriebe_01_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_Getriebe_01_CHK_u8,
							S_Maximum_APP_Getriebe_01_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : Getriebe_01_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_Getriebe_01_BZ_u8
						>= S_Minimum_NET_Getriebe_01_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Getriebe_01_BZ_u8
								<= S_Maximum_NET_Getriebe_01_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_Getriebe_01_BZ; SigMappingKey Getriebe_01_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctGBX01MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_Getriebe_01_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_Getriebe_01_BZ_u8,
							S_Maximum_APP_Getriebe_01_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Schaltvorgang */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Schaltvorgang_u8
						>= S_Minimum_NET_GE_Schaltvorgang_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Schaltvorgang_u8
								<= S_Maximum_NET_GE_Schaltvorgang_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Schaltvorgang; SigMappingKey GE_Schaltvorgang_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stGbx =

					rba_ComScl_Bound(
							S_Minimum_APP_GE_Schaltvorgang_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_GE_Schaltvorgang_u8,
							S_Maximum_APP_GE_Schaltvorgang_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Status_Kupplung */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Status_Kupplung_u8
						>= S_Minimum_NET_GE_Status_Kupplung_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Status_Kupplung_u8
								<= S_Maximum_NET_GE_Status_Kupplung_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Status_Kupplung; SigMappingKey GE_Status_Kupplung_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stConvClth =

					rba_ComScl_Bound(
							S_Minimum_APP_GE_Status_Kupplung_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_GE_Status_Kupplung_u8,
							S_Maximum_APP_GE_Status_Kupplung_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Verbot_Ausblendung */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_GE_Verbot_Ausblendung_u8
						>= S_Minimum_NET_GE_Verbot_Ausblendung_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Verbot_Ausblendung_u8
								<= S_Maximum_NET_GE_Verbot_Ausblendung_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal GE_Verbot_Ausblendung in Bit 0 of ReceiveApplicationPort Com_stGbxFadeOutPhd*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stGbxFadeOutPhd, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_GE_Verbot_Ausblendung_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_GE_Verbot_Ausblendung_u8,
									S_Maximum_APP_GE_Verbot_Ausblendung_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_MMom_Soll */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_MMom_Soll_u16
						>= S_Minimum_NET_GE_MMom_Soll_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_GE_MMom_Soll_u16
								<= S_Maximum_NET_GE_MMom_Soll_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_MMom_Soll; SigMappingKey GE_MMom_Soll_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_trqGbxIntv =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_GE_MMom_Soll_u16,
							GE_MMom_Soll_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_MMom_Status */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_MMom_Status_u8
						>= S_Minimum_NET_GE_MMom_Status_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_MMom_Status_u8
								<= S_Maximum_NET_GE_MMom_Status_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_MMom_Status; SigMappingKey GE_MMom_Status_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stGbxIntv =

					rba_ComScl_Bound(S_Minimum_APP_GE_MMom_Status_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_GE_MMom_Status_u8,
							S_Maximum_APP_GE_MMom_Status_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_MMom_Vorhalt */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_MMom_Vorhalt_u16
						>= S_Minimum_NET_GE_MMom_Vorhalt_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_GE_MMom_Vorhalt_u16
								<= S_Maximum_NET_GE_MMom_Vorhalt_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_MMom_Vorhalt; SigMappingKey GE_MMom_Vorhalt_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_trqGbxAdv =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_GE_MMom_Vorhalt_u16,
							GE_MMom_Vorhalt_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Freig_MMom_Vorhalt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_GE_Freig_MMom_Vorhalt_u8
						>= S_Minimum_NET_GE_Freig_MMom_Vorhalt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Freig_MMom_Vorhalt_u8
								<= S_Maximum_NET_GE_Freig_MMom_Vorhalt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal GE_Freig_MMom_Vorhalt in Bit 0 of ReceiveApplicationPort Com_stGbxTrqAdv*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stGbxTrqAdv, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_GE_Freig_MMom_Vorhalt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_GE_Freig_MMom_Vorhalt_u8,
									S_Maximum_APP_GE_Freig_MMom_Vorhalt_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_Getriebe_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : Getriebe_01_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : Getriebe_01_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Schaltvorgang */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Status_Kupplung */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Verbot_Ausblendung */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_MMom_Soll */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_MMom_Status */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_MMom_Vorhalt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Freig_MMom_Vorhalt */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_Getriebe_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

