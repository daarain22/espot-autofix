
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
/* PDU name: Airbag_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_Airbag_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_Airbag_01) {

		/***************************************************************************/
		/* SignalName  : Airbag_01_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_Airbag_01_CHK_u8
						>= S_Minimum_NET_Airbag_01_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Airbag_01_CHK_u8
								<= S_Maximum_NET_Airbag_01_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_Airbag_01_CHK; SigMappingKey Airbag_01_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_AIRBG01Chksum =

					rba_ComScl_Bound(S_Minimum_APP_Airbag_01_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_Airbag_01_CHK_u8,
							S_Maximum_APP_Airbag_01_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : Airbag_01_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_Airbag_01_BZ_u8
						>= S_Minimum_NET_Airbag_01_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_Airbag_01_BZ_u8
								<= S_Maximum_NET_Airbag_01_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_Airbag_01_BZ; SigMappingKey Airbag_01_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctAIRBG01MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_Airbag_01_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_Airbag_01_BZ_u8,
							S_Maximum_APP_Airbag_01_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : AB_Front_Crash */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_AB_Front_Crash_u8
						>= S_Minimum_NET_AB_Front_Crash_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_AB_Front_Crash_u8
								<= S_Maximum_NET_AB_Front_Crash_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal AB_Front_Crash in Bit 0 of ReceiveApplicationPort Com_stAirBg*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAirBg, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_AB_Front_Crash_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_AB_Front_Crash_u8,
									S_Maximum_APP_AB_Front_Crash_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : AB_Heck_Crash */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_AB_Heck_Crash_u8
						>= S_Minimum_NET_AB_Heck_Crash_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_AB_Heck_Crash_u8
								<= S_Maximum_NET_AB_Heck_Crash_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal AB_Heck_Crash in Bit 1 of ReceiveApplicationPort Com_stAirBg*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAirBg, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_AB_Heck_Crash_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_AB_Heck_Crash_u8,
									S_Maximum_APP_AB_Heck_Crash_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : AB_SF_Crash */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_AB_SF_Crash_u8
						>= S_Minimum_NET_AB_SF_Crash_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_AB_SF_Crash_u8
								<= S_Maximum_NET_AB_SF_Crash_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal AB_SF_Crash in Bit 2 of ReceiveApplicationPort Com_stAirBg*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAirBg, 2,

							rba_ComScl_Bound(
									S_Minimum_APP_AB_SF_Crash_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_AB_SF_Crash_u8,
									S_Maximum_APP_AB_SF_Crash_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : AB_SB_Crash */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_AB_SB_Crash_u8
						>= S_Minimum_NET_AB_SB_Crash_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_AB_SB_Crash_u8
								<= S_Maximum_NET_AB_SB_Crash_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal AB_SB_Crash in Bit 3 of ReceiveApplicationPort Com_stAirBg*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAirBg, 3,

							rba_ComScl_Bound(
									S_Minimum_APP_AB_SB_Crash_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_AB_SB_Crash_u8,
									S_Maximum_APP_AB_SB_Crash_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : AB_Rollover_Crash */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_AB_Rollover_Crash_u8
						>= S_Minimum_NET_AB_Rollover_Crash_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_AB_Rollover_Crash_u8
								<= S_Maximum_NET_AB_Rollover_Crash_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal AB_Rollover_Crash in Bit 4 of ReceiveApplicationPort Com_stAirBg*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAirBg, 4,

							rba_ComScl_Bound(
									S_Minimum_APP_AB_Rollover_Crash_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_AB_Rollover_Crash_u8,
									S_Maximum_APP_AB_Rollover_Crash_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : AB_Crash_Int */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_AB_Crash_Int_u8
						>= S_Minimum_NET_AB_Crash_Int_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_AB_Crash_Int_u8
								<= S_Maximum_NET_AB_Crash_Int_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_AB_Crash_Int; SigMappingKey AB_Crash_Int_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stCrshIntsty =

					rba_ComScl_Bound(S_Minimum_APP_AB_Crash_Int_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_AB_Crash_Int_u8,
							S_Maximum_APP_AB_Crash_Int_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : AB_Stellgliedtest */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_AB_Stellgliedtest_u8
						>= S_Minimum_NET_AB_Stellgliedtest_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_AB_Stellgliedtest_u8
								<= S_Maximum_NET_AB_Stellgliedtest_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal AB_Stellgliedtest in Bit 5 of ReceiveApplicationPort Com_stAirBg*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stAirBg, 5,

							rba_ComScl_Bound(
									S_Minimum_APP_AB_Stellgliedtest_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_AB_Stellgliedtest_u8,
									S_Maximum_APP_AB_Stellgliedtest_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_Airbag_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : Airbag_01_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : Airbag_01_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : AB_Front_Crash */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : AB_Heck_Crash */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : AB_SF_Crash */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : AB_SB_Crash */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : AB_Rollover_Crash */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : AB_Crash_Int */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : AB_Stellgliedtest */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_Airbag_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

