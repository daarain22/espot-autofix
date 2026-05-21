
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
/* PDU name: Getriebe_04 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_Getriebe_04_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_Getriebe_04) {

		/***************************************************************************/
		/* SignalName  : GE_Index_Fahrwid */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Index_Fahrwid_u8
						>= S_Minimum_NET_GE_Index_Fahrwid_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Index_Fahrwid_u8
								<= S_Maximum_NET_GE_Index_Fahrwid_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Index_Fahrwid; SigMappingKey GE_Index_Fahrwid_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_rDrvRstn =

					rba_ComScl_ConvertIn2Out_AB(
							rba_ComScl_RawSignal_GE_Index_Fahrwid_u8,
							GE_Index_Fahrwid_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Heizwunsch */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Heizwunsch_u8
						>= S_Minimum_NET_GE_Heizwunsch_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Heizwunsch_u8
								<= S_Maximum_NET_GE_Heizwunsch_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Heizwunsch; SigMappingKey GE_Heizwunsch_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stGbxHtgReq =

					rba_ComScl_Bound(S_Minimum_APP_GE_Heizwunsch_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_GE_Heizwunsch_u8,
							S_Maximum_APP_GE_Heizwunsch_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_OBD_Status */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_OBD_Status_u8
						>= S_Minimum_NET_GE_OBD_Status_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_OBD_Status_u8
								<= S_Maximum_NET_GE_OBD_Status_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_OBD_Status; SigMappingKey GE_OBD_Status_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stMILReq =

					rba_ComScl_Bound(S_Minimum_APP_GE_OBD_Status_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_GE_OBD_Status_u8,
							S_Maximum_APP_GE_OBD_Status_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_LFR_Adaption */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_LFR_Adaption_u8
						>= S_Minimum_NET_GE_LFR_Adaption_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_LFR_Adaption_u8
								<= S_Maximum_NET_GE_LFR_Adaption_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_LFR_Adaption; SigMappingKey GE_LFR_Adaption_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stTrqFrcAdap =

					rba_ComScl_Bound(
							S_Minimum_APP_GE_LFR_Adaption_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_GE_LFR_Adaption_u8,
							S_Maximum_APP_GE_LFR_Adaption_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_OBD_AbsperrVent */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_OBD_AbsperrVent_u8
						>= S_Minimum_NET_GE_OBD_AbsperrVent_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_OBD_AbsperrVent_u8
								<= S_Maximum_NET_GE_OBD_AbsperrVent_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_OBD_AbsperrVent; SigMappingKey GE_OBD_AbsperrVent_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stGbxOBDCutOffVlv =

					rba_ComScl_Bound(
							S_Minimum_APP_GE_OBD_AbsperrVent_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_GE_OBD_AbsperrVent_u8,
							S_Maximum_APP_GE_OBD_AbsperrVent_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Verlustmoment */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Verlustmoment_u8
						>= S_Minimum_NET_GE_Verlustmoment_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Verlustmoment_u8
								<= S_Maximum_NET_GE_Verlustmoment_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Verlustmoment; SigMappingKey GE_Verlustmoment_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_trqConvLos =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_GE_Verlustmoment_u8,
							GE_Verlustmoment_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_amax_moeglich */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_amax_moeglich_u16
						>= S_Minimum_NET_GE_amax_moeglich_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_GE_amax_moeglich_u16
								<= S_Maximum_NET_GE_amax_moeglich_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_amax_moeglich; SigMappingKey GE_amax_moeglich_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_aGbxMax =

					rba_ComScl_ConvertIn2Out_AB(
							rba_ComScl_RawSignal_GE_amax_moeglich_u16,
							GE_amax_moeglich_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : GE_Sumpftemperatur */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_GE_Sumpftemperatur_u8
						>= S_Minimum_NET_GE_Sumpftemperatur_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_GE_Sumpftemperatur_u8
								<= S_Maximum_NET_GE_Sumpftemperatur_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_GE_Sumpftemperatur; SigMappingKey GE_Sumpftemperatur_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_tGbx =

					rba_ComScl_ConvertIn2Out_AB(
							rba_ComScl_RawSignal_GE_Sumpftemperatur_u8,
							GE_Sumpftemperatur_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_Getriebe_04_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : GE_Index_Fahrwid */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Heizwunsch */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_OBD_Status */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_LFR_Adaption */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_OBD_AbsperrVent */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Verlustmoment */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_amax_moeglich */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : GE_Sumpftemperatur */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_Getriebe_04_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

