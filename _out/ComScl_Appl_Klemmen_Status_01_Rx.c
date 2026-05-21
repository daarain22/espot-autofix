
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
/* PDU name: Klemmen_Status_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_Klemmen_Status_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_Klemmen_Status_01) {

		/***************************************************************************/
		/* SignalName  : Klemmen_Status_01_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_Klemmen_Status_01_CHK_u8
						>= S_Minimum_NET_Klemmen_Status_01_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Klemmen_Status_01_CHK_u8
								<= S_Maximum_NET_Klemmen_Status_01_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_Klemmen_Status_01_CHK; SigMappingKey Klemmen_Status_01_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_STIGN01Chksum =

					rba_ComScl_Bound(
							S_Minimum_APP_Klemmen_Status_01_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_Klemmen_Status_01_CHK_u8,
							S_Maximum_APP_Klemmen_Status_01_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : Klemmen_Status_01_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_Klemmen_Status_01_BZ_u8
						>= S_Minimum_NET_Klemmen_Status_01_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Klemmen_Status_01_BZ_u8
								<= S_Maximum_NET_Klemmen_Status_01_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_Klemmen_Status_01_BZ; SigMappingKey Klemmen_Status_01_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctSTIGN01MsgCnt =

					rba_ComScl_Bound(
							S_Minimum_APP_Klemmen_Status_01_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_Klemmen_Status_01_BZ_u8,
							S_Maximum_APP_Klemmen_Status_01_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ZAS_Kl_15 */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ZAS_Kl_15_u8
						>= S_Minimum_NET_ZAS_Kl_15_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ZAS_Kl_15_u8
								<= S_Maximum_NET_ZAS_Kl_15_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ZAS_Kl_15 in Bit 0 of ReceiveApplicationPort Com_stIgn*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stIgn, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_ZAS_Kl_15_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ZAS_Kl_15_u8,
									S_Maximum_APP_ZAS_Kl_15_SP0_SC0_u8_Rx)

									);

				}

				// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
				//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

				else

				if (

				(rba_ComScl_RawSignal_ZAS_Kl_15_u8
						>= S_Minimum_NET_ZAS_Kl_15_SP0_SC1_u8_Rx)
						&& (rba_ComScl_RawSignal_ZAS_Kl_15_u8
								<= S_Maximum_NET_ZAS_Kl_15_SP0_SC1_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ZAS_Kl_15 in Bit 0 of ReceiveApplicationPort Com_stIgn*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stIgn, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_ZAS_Kl_15_SP0_SC1_u8_Rx,
									rba_ComScl_RawSignal_ZAS_Kl_15_u8,
									S_Maximum_APP_ZAS_Kl_15_SP0_SC1_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ZAS_Kl_50 */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ZAS_Kl_50_u8
						>= S_Minimum_NET_ZAS_Kl_50_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ZAS_Kl_50_u8
								<= S_Maximum_NET_ZAS_Kl_50_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ZAS_Kl_50 in Bit 1 of ReceiveApplicationPort Com_stIgn*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stIgn, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_ZAS_Kl_50_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ZAS_Kl_50_u8,
									S_Maximum_APP_ZAS_Kl_50_SP0_SC0_u8_Rx)

									);

				}

				// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
				//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

				else

				if (

				(rba_ComScl_RawSignal_ZAS_Kl_50_u8
						>= S_Minimum_NET_ZAS_Kl_50_SP0_SC1_u8_Rx)
						&& (rba_ComScl_RawSignal_ZAS_Kl_50_u8
								<= S_Maximum_NET_ZAS_Kl_50_SP0_SC1_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ZAS_Kl_50 in Bit 1 of ReceiveApplicationPort Com_stIgn*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stIgn, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_ZAS_Kl_50_SP0_SC1_u8_Rx,
									rba_ComScl_RawSignal_ZAS_Kl_50_u8,
									S_Maximum_APP_ZAS_Kl_50_SP0_SC1_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_Klemmen_Status_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : Klemmen_Status_01_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : Klemmen_Status_01_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ZAS_Kl_15 */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ZAS_Kl_50 */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_Klemmen_Status_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

