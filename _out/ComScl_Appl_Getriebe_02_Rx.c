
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
/* PDU name: Getriebe_02 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_Getriebe_02_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_Getriebe_02) {

		/***************************************************************************/
		/* SignalName  : Getriebe_02_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_Getriebe_02_CHK_u8
						>= S_Minimum_NET_Getriebe_02_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Getriebe_02_CHK_u8
								<= S_Maximum_NET_Getriebe_02_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_Getriebe_02_CHK; SigMappingKey Getriebe_02_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_GBX02Chksum =

					rba_ComScl_Bound(
							S_Minimum_APP_Getriebe_02_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_Getriebe_02_CHK_u8,
							S_Maximum_APP_Getriebe_02_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : Getriebe_02_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_Getriebe_02_BZ_u8
						>= S_Minimum_NET_Getriebe_02_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Getriebe_02_BZ_u8
								<= S_Maximum_NET_Getriebe_02_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_Getriebe_02_BZ; SigMappingKey Getriebe_02_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctGBX02MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_Getriebe_02_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_Getriebe_02_BZ_u8,
							S_Maximum_APP_Getriebe_02_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Synchro_Wunschdrehz */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Synchro_Wunschdrehz_u16
						>= S_Minimum_NET_GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_GE_Synchro_Wunschdrehz_u16
								<= S_Maximum_NET_GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Synchro_Wunschdrehz; SigMappingKey GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_nASTDes =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_GE_Synchro_Wunschdrehz_u16,
							GE_Synchro_Wunschdrehz_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Synchro_Zeit */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Synchro_Zeit_u8
						>= S_Minimum_NET_GE_Synchro_Zeit_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Synchro_Zeit_u8
								<= S_Maximum_NET_GE_Synchro_Zeit_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Synchro_Zeit; SigMappingKey GE_Synchro_Zeit_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_tiASTDes =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_GE_Synchro_Zeit_u8,
							GE_Synchro_Zeit_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Mom_Begr_Gradient */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Mom_Begr_Gradient_u8
						>= S_Minimum_NET_GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Mom_Begr_Gradient_u8
								<= S_Maximum_NET_GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Mom_Begr_Gradient; SigMappingKey GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_dtrqTSCLim =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_GE_Mom_Begr_Gradient_u8,
							GE_Mom_Begr_Gradient_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Anheb_Solldrehz_Leerlauf */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Anheb_Solldrehz_Leerlauf_u8
						>= S_Minimum_NET_GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Anheb_Solldrehz_Leerlauf_u8
								<= S_Maximum_NET_GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Anheb_Solldrehz_Leerlauf; SigMappingKey GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_nIdlDes =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_GE_Anheb_Solldrehz_Leerlauf_u8,
							GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Vorsteuermoment */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Vorsteuermoment_u16
						>= S_Minimum_NET_GE_Vorsteuermoment_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_GE_Vorsteuermoment_u16
								<= S_Maximum_NET_GE_Vorsteuermoment_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Vorsteuermoment; SigMappingKey GE_Vorsteuermoment_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_trqPreCtl =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_GE_Vorsteuermoment_u16,
							GE_Vorsteuermoment_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Drehzahlmesser_Daempfung */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Drehzahlmesser_Daempfung_u8
						>= S_Minimum_NET_GE_Drehzahlmesser_Daempfung_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Drehzahlmesser_Daempfung_u8
								<= S_Maximum_NET_GE_Drehzahlmesser_Daempfung_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Drehzahlmesser_Daempfung; SigMappingKey GE_Drehzahlmesser_Daempfung_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stNDynReq =

							rba_ComScl_Bound(
									S_Minimum_APP_GE_Drehzahlmesser_Daempfung_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_GE_Drehzahlmesser_Daempfung_u8,
									S_Maximum_APP_GE_Drehzahlmesser_Daempfung_SP0_SC0_u8_Rx)

									;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Schubabschalt_Unt */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Schubabschalt_Unt_u8
						>= S_Minimum_NET_GE_Schubabschalt_Unt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Schubabschalt_Unt_u8
								<= S_Maximum_NET_GE_Schubabschalt_Unt_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Schubabschalt_Unt; SigMappingKey GE_Schubabschalt_Unt_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stOvrRstrtActv =

					rba_ComScl_Bound(
							S_Minimum_APP_GE_Schubabschalt_Unt_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_GE_Schubabschalt_Unt_u8,
							S_Maximum_APP_GE_Schubabschalt_Unt_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Freigabe_Synchro */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Freigabe_Synchro_u8
						>= S_Minimum_NET_GE_Freigabe_Synchro_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Freigabe_Synchro_u8
								<= S_Maximum_NET_GE_Freigabe_Synchro_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Freigabe_Synchro; SigMappingKey GE_Freigabe_Synchro_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stAST =

					rba_ComScl_Bound(
							S_Minimum_APP_GE_Freigabe_Synchro_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_GE_Freigabe_Synchro_u8,
							S_Maximum_APP_GE_Freigabe_Synchro_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_HYB_DZ_Eingriff */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_HYB_DZ_Eingriff_u8
						>= S_Minimum_NET_GE_HYB_DZ_Eingriff_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_HYB_DZ_Eingriff_u8
								<= S_Maximum_NET_GE_HYB_DZ_Eingriff_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_HYB_DZ_Eingriff; SigMappingKey GE_HYB_DZ_Eingriff_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stSlipStrtSpdIntv =

					rba_ComScl_Bound(
							S_Minimum_APP_GE_HYB_DZ_Eingriff_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_GE_HYB_DZ_Eingriff_u8,
							S_Maximum_APP_GE_HYB_DZ_Eingriff_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_Getriebe_02_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : Getriebe_02_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : Getriebe_02_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Synchro_Wunschdrehz */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Synchro_Zeit */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Mom_Begr_Gradient */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Anheb_Solldrehz_Leerlauf */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Vorsteuermoment */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Drehzahlmesser_Daempfung */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Schubabschalt_Unt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Freigabe_Synchro */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_HYB_DZ_Eingriff */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_Getriebe_02_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

