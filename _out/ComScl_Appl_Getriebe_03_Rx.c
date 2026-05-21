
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
/* PDU name: Getriebe_03 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_Getriebe_03_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_Getriebe_03) {

		/***************************************************************************/
		/* SignalName  : Getriebe_03_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_Getriebe_03_CHK_u8
						>= S_Minimum_NET_Getriebe_03_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Getriebe_03_CHK_u8
								<= S_Maximum_NET_Getriebe_03_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_Getriebe_03_CHK; SigMappingKey Getriebe_03_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_GBX03Chksum =

					rba_ComScl_Bound(
							S_Minimum_APP_Getriebe_03_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_Getriebe_03_CHK_u8,
							S_Maximum_APP_Getriebe_03_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : Getriebe_03_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_Getriebe_03_BZ_u8
						>= S_Minimum_NET_Getriebe_03_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Getriebe_03_BZ_u8
								<= S_Maximum_NET_Getriebe_03_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_Getriebe_03_BZ; SigMappingKey Getriebe_03_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctGBX03MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_Getriebe_03_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_Getriebe_03_BZ_u8,
							S_Maximum_APP_Getriebe_03_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Freig_Langfr_Schutzmom */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Freig_Langfr_Schutzmom_u8
						>= S_Minimum_NET_GE_Freig_Langfr_Schutzmom_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Freig_Langfr_Schutzmom_u8
								<= S_Maximum_NET_GE_Freig_Langfr_Schutzmom_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Freig_Langfr_Schutzmom; SigMappingKey GE_Freig_Langfr_Schutzmom_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal GE_Freig_Langfr_Schutzmom in Bit 1 of ReceiveApplicationPort Com_stTraPrt*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stTraPrt, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_GE_Freig_Langfr_Schutzmom_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_GE_Freig_Langfr_Schutzmom_u8,
									S_Maximum_APP_GE_Freig_Langfr_Schutzmom_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Uefkt */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Uefkt_u16
						>= S_Minimum_NET_GE_Uefkt_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_GE_Uefkt_u16
								<= S_Maximum_NET_GE_Uefkt_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Uefkt; SigMappingKey GE_Uefkt_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_rTra =

					rba_ComScl_ConvertIn2Out(rba_ComScl_RawSignal_GE_Uefkt_u16,
							GE_Uefkt_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Zielgang */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Zielgang_u8
						>= S_Minimum_NET_GE_Zielgang_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Zielgang_u8
								<= S_Maximum_NET_GE_Zielgang_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Zielgang; SigMappingKey GE_Zielgang_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stGear =

					rba_ComScl_Bound(S_Minimum_APP_GE_Zielgang_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_GE_Zielgang_u8,
							S_Maximum_APP_GE_Zielgang_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_StartStopp_Info */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_StartStopp_Info_u8
						>= S_Minimum_NET_GE_StartStopp_Info_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_StartStopp_Info_u8
								<= S_Maximum_NET_GE_StartStopp_Info_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_StartStopp_Info; SigMappingKey GE_StartStopp_Info_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stGbxStrtStop =

					rba_ComScl_Bound(
							S_Minimum_APP_GE_StartStopp_Info_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_GE_StartStopp_Info_u8,
							S_Maximum_APP_GE_StartStopp_Info_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Langfr_Schutzmom */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Langfr_Schutzmom_u16
						>= S_Minimum_NET_GE_Langfr_Schutzmom_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_GE_Langfr_Schutzmom_u16
								<= S_Maximum_NET_GE_Langfr_Schutzmom_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Langfr_Schutzmom; SigMappingKey GE_Langfr_Schutzmom_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_trqPrt =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_GE_Langfr_Schutzmom_u16,
							GE_Langfr_Schutzmom_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Waehlhebel */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Waehlhebel_u8
						>= S_Minimum_NET_GE_Waehlhebel_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Waehlhebel_u8
								<= S_Maximum_NET_GE_Waehlhebel_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Waehlhebel; SigMappingKey GE_Waehlhebel_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stGearLvr =

					rba_ComScl_Bound(S_Minimum_APP_GE_Waehlhebel_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_GE_Waehlhebel_u8,
							S_Maximum_APP_GE_Waehlhebel_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Eingangsdrehz */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Eingangsdrehz_u16
						>= S_Minimum_NET_GE_Eingangsdrehz_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_GE_Eingangsdrehz_u16
								<= S_Maximum_NET_GE_Eingangsdrehz_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Eingangsdrehz; SigMappingKey GE_Eingangsdrehz_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_nTrbn =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_GE_Eingangsdrehz_u16,
							GE_Eingangsdrehz_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Notlauf */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Notlauf_u8
						>= S_Minimum_NET_GE_Notlauf_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Notlauf_u8
								<= S_Maximum_NET_GE_Notlauf_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Notlauf; SigMappingKey GE_Notlauf_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal GE_Notlauf in Bit 5 of ReceiveApplicationPort Com_stTSC1*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stTSC1, 5,

							rba_ComScl_Bound(
									S_Minimum_APP_GE_Notlauf_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_GE_Notlauf_u8,
									S_Maximum_APP_GE_Notlauf_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_Getriebe_03_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : Getriebe_03_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : Getriebe_03_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Freig_Langfr_Schutzmom */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Uefkt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Zielgang */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_StartStopp_Info */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Langfr_Schutzmom */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Waehlhebel */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Eingangsdrehz */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Notlauf */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_Getriebe_03_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

