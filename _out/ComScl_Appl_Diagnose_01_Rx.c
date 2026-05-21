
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
/* PDU name: Diagnose_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_Diagnose_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_Diagnose_01) {

		/***************************************************************************/
		/* SignalName  : KBI_Kilometerstand_Diagnose_01 */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_KBI_Kilometerstand_Diagnose_01_u32
						>= S_Minimum_NET_KBI_Kilometerstand_Diagnose_01_SP0_SC0_u32_Rx)
						&& (rba_ComScl_RawSignal_KBI_Kilometerstand_Diagnose_01_u32
								<= S_Maximum_NET_KBI_Kilometerstand_Diagnose_01_SP0_SC0_u32_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_KBI_Kilometerstand_Diagnose_01; SigMappingKey KBI_Kilometerstand_Diagnose_01_SP0_SC0_u32_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_lMlgDIA =

							rba_ComScl_Bound(
									S_Minimum_APP_KBI_Kilometerstand_Diagnose_01_SP0_SC0_u32_Rx,
									rba_ComScl_RawSignal_KBI_Kilometerstand_Diagnose_01_u32,
									S_Maximum_APP_KBI_Kilometerstand_Diagnose_01_SP0_SC0_u32_Rx)

									;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : UH_Jahr */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_UH_Jahr_u8
						>= S_Minimum_NET_UH_Jahr_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_UH_Jahr_u8
								<= S_Maximum_NET_UH_Jahr_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_UH_Jahr; SigMappingKey UH_Jahr_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_tiYear =

					rba_ComScl_ConvertIn2Out_AB(rba_ComScl_RawSignal_UH_Jahr_u8,
							UH_Jahr_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : UH_Monat */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_UH_Monat_u8
						>= S_Minimum_NET_UH_Monat_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_UH_Monat_u8
								<= S_Maximum_NET_UH_Monat_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_UH_Monat; SigMappingKey UH_Monat_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_tiMonth =

					rba_ComScl_Bound(S_Minimum_APP_UH_Monat_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_UH_Monat_u8,
							S_Maximum_APP_UH_Monat_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : UH_Tag */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_UH_Tag_u8
						>= S_Minimum_NET_UH_Tag_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_UH_Tag_u8
								<= S_Maximum_NET_UH_Tag_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_UH_Tag; SigMappingKey UH_Tag_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_tiDay =

					rba_ComScl_Bound(S_Minimum_APP_UH_Tag_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_UH_Tag_u8,
							S_Maximum_APP_UH_Tag_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : UH_Stunde */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_UH_Stunde_u8
						>= S_Minimum_NET_UH_Stunde_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_UH_Stunde_u8
								<= S_Maximum_NET_UH_Stunde_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_UH_Stunde; SigMappingKey UH_Stunde_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_tiHour =

					rba_ComScl_Bound(S_Minimum_APP_UH_Stunde_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_UH_Stunde_u8,
							S_Maximum_APP_UH_Stunde_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : UH_Minute */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_UH_Minute_u8
						>= S_Minimum_NET_UH_Minute_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_UH_Minute_u8
								<= S_Maximum_NET_UH_Minute_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_UH_Minute; SigMappingKey UH_Minute_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_tiMinute =

					rba_ComScl_Bound(S_Minimum_APP_UH_Minute_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_UH_Minute_u8,
							S_Maximum_APP_UH_Minute_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : UH_Sekunde */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_UH_Sekunde_u8
						>= S_Minimum_NET_UH_Sekunde_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_UH_Sekunde_u8
								<= S_Maximum_NET_UH_Sekunde_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_UH_Sekunde; SigMappingKey UH_Sekunde_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_tiScnd =

					rba_ComScl_Bound(S_Minimum_APP_UH_Sekunde_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_UH_Sekunde_u8,
							S_Maximum_APP_UH_Sekunde_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_Diagnose_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : KBI_Kilometerstand_Diagnose_01 */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : UH_Jahr */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : UH_Monat */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : UH_Tag */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : UH_Stunde */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : UH_Minute */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : UH_Sekunde */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_Diagnose_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

