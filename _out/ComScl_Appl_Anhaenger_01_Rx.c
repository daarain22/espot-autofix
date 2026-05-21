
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
/* PDU name: Anhaenger_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_Anhaenger_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_Anhaenger_01) {

		/***************************************************************************/
		/* SignalName  : AAG_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_AAG_BZ_u8
						>= S_Minimum_NET_AAG_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_AAG_BZ_u8
								<= S_Maximum_NET_AAG_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_AAG_BZ; SigMappingKey AAG_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctTRLR01MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_AAG_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_AAG_BZ_u8,
							S_Maximum_APP_AAG_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : AAG_Bremsl_durch_ECD */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_AAG_Bremsl_durch_ECD_u8
						>= S_Minimum_NET_AAG_Bremsl_durch_ECD_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_AAG_Bremsl_durch_ECD_u8
								<= S_Maximum_NET_AAG_Bremsl_durch_ECD_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal AAG_Bremsl_durch_ECD in Bit 0 of ReceiveApplicationPort Com_stTrlr*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stTrlr, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_AAG_Bremsl_durch_ECD_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_AAG_Bremsl_durch_ECD_u8,
									S_Maximum_APP_AAG_Bremsl_durch_ECD_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : AAG_Anhaenger_erkannt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_AAG_Anhaenger_erkannt_u8
						>= S_Minimum_NET_AAG_Anhaenger_erkannt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_AAG_Anhaenger_erkannt_u8
								<= S_Maximum_NET_AAG_Anhaenger_erkannt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal AAG_Anhaenger_erkannt in Bit 1 of ReceiveApplicationPort Com_stTrlr*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stTrlr, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_AAG_Anhaenger_erkannt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_AAG_Anhaenger_erkannt_u8,
									S_Maximum_APP_AAG_Anhaenger_erkannt_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : AAG_Bremslicht_H_def */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_AAG_Bremslicht_H_def_u8
						>= S_Minimum_NET_AAG_Bremslicht_H_def_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_AAG_Bremslicht_H_def_u8
								<= S_Maximum_NET_AAG_Bremslicht_H_def_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal AAG_Bremslicht_H_def in Bit 2 of ReceiveApplicationPort Com_stTrlr*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stTrlr, 2,

							rba_ComScl_Bound(
									S_Minimum_APP_AAG_Bremslicht_H_def_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_AAG_Bremslicht_H_def_u8,
									S_Maximum_APP_AAG_Bremslicht_H_def_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_Anhaenger_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : AAG_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : AAG_Bremsl_durch_ECD */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : AAG_Anhaenger_erkannt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : AAG_Bremslicht_H_def */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_Anhaenger_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

