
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
/* PDU name: Kombi_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_Kombi_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_Kombi_01) {

		/***************************************************************************/
		/* SignalName  : KBI_Vorglueh_System_Lampe */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KBI_Vorglueh_System_Lampe_u8
						>= S_Minimum_NET_KBI_Vorglueh_System_Lampe_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KBI_Vorglueh_System_Lampe_u8
								<= S_Maximum_NET_KBI_Vorglueh_System_Lampe_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KBI_Vorglueh_System_Lampe; SigMappingKey KBI_Vorglueh_System_Lampe_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stPreGlwLmp =

							rba_ComScl_Bound(
									S_Minimum_APP_KBI_Vorglueh_System_Lampe_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_KBI_Vorglueh_System_Lampe_u8,
									S_Maximum_APP_KBI_Vorglueh_System_Lampe_SP0_SC0_u8_Rx)

									;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KBI_Tankwarnung */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KBI_Tankwarnung_u8
						>= S_Minimum_NET_KBI_Tankwarnung_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KBI_Tankwarnung_u8
								<= S_Maximum_NET_KBI_Tankwarnung_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KBI_Tankwarnung; SigMappingKey KBI_Tankwarnung_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stFlTnkWarn =

					rba_ComScl_Bound(
							S_Minimum_APP_KBI_Tankwarnung_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_KBI_Tankwarnung_u8,
							S_Maximum_APP_KBI_Tankwarnung_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KBI_MFA_v_Einheit_01 */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KBI_MFA_v_Einheit_01_u8
						>= S_Minimum_NET_KBI_MFA_v_Einheit_01_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KBI_MFA_v_Einheit_01_u8
								<= S_Maximum_NET_KBI_MFA_v_Einheit_01_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KBI_MFA_v_Einheit_01; SigMappingKey KBI_MFA_v_Einheit_01_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stVelInMilesDrvSel =

					rba_ComScl_Bound(
							S_Minimum_APP_KBI_MFA_v_Einheit_01_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_KBI_MFA_v_Einheit_01_u8,
							S_Maximum_APP_KBI_MFA_v_Einheit_01_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KBI_angez_Geschw */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KBI_angez_Geschw_u16
						>= S_Minimum_NET_KBI_angez_Geschw_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_KBI_angez_Geschw_u16
								<= S_Maximum_NET_KBI_angez_Geschw_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KBI_angez_Geschw; SigMappingKey KBI_angez_Geschw_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_vVehDspl =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_KBI_angez_Geschw_u16,
							KBI_angez_Geschw_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KBI_Einheit_Tacho */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KBI_Einheit_Tacho_u8
						>= S_Minimum_NET_KBI_Einheit_Tacho_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KBI_Einheit_Tacho_u8
								<= S_Maximum_NET_KBI_Einheit_Tacho_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KBI_Einheit_Tacho; SigMappingKey KBI_Einheit_Tacho_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stVelInMiles =

					rba_ComScl_Bound(
							S_Minimum_APP_KBI_Einheit_Tacho_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_KBI_Einheit_Tacho_u8,
							S_Maximum_APP_KBI_Einheit_Tacho_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : KBI_Fehler_Anzeige_ACC */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KBI_Fehler_Anzeige_ACC_u8
						>= S_Minimum_NET_KBI_Fehler_Anzeige_ACC_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_KBI_Fehler_Anzeige_ACC_u8
								<= S_Maximum_NET_KBI_Fehler_Anzeige_ACC_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KBI_Fehler_Anzeige_ACC; SigMappingKey KBI_Fehler_Anzeige_ACC_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stACCDsplErr =

					rba_ComScl_Bound(
							S_Minimum_APP_KBI_Fehler_Anzeige_ACC_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_KBI_Fehler_Anzeige_ACC_u8,
							S_Maximum_APP_KBI_Fehler_Anzeige_ACC_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_Kombi_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : KBI_Vorglueh_System_Lampe */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KBI_Tankwarnung */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KBI_MFA_v_Einheit_01 */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KBI_angez_Geschw */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KBI_Einheit_Tacho */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : KBI_Fehler_Anzeige_ACC */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_Kombi_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

