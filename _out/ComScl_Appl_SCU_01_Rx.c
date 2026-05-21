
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
/* PDU name: SCU_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_SCU_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_SCU_01) {

		/***************************************************************************/
		/* SignalName  : SCU_01_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_SCU_01_CHK_u8
						>= S_Minimum_NET_SCU_01_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_SCU_01_CHK_u8
								<= S_Maximum_NET_SCU_01_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_SCU_01_CHK; SigMappingKey SCU_01_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_SCU01Chksum =

					rba_ComScl_Bound(S_Minimum_APP_SCU_01_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_SCU_01_CHK_u8,
							S_Maximum_APP_SCU_01_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : SCU_01_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_SCU_01_BZ_u8
						>= S_Minimum_NET_SCU_01_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_SCU_01_BZ_u8
								<= S_Maximum_NET_SCU_01_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_SCU_01_BZ; SigMappingKey SCU_01_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctSCU01MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_SCU_01_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_SCU_01_BZ_u8,
							S_Maximum_APP_SCU_01_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : SCU_Ue_Winkel_ADS */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_SCU_Ue_Winkel_ADS_u16
						>= S_Minimum_NET_SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_SCU_Ue_Winkel_ADS_u16
								<= S_Maximum_NET_SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_SCU_Ue_Winkel_ADS; SigMappingKey SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_phiWhlAgADS =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_SCU_Ue_Winkel_ADS_u16,
							SCU_Ue_Winkel_ADS_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : SCU_VZ_Ue_Winkel_ADS */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_SCU_VZ_Ue_Winkel_ADS_u8
						>= S_Minimum_NET_SCU_VZ_Ue_Winkel_ADS_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_SCU_VZ_Ue_Winkel_ADS_u8
								<= S_Maximum_NET_SCU_VZ_Ue_Winkel_ADS_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal SCU_VZ_Ue_Winkel_ADS in Bit 0 of ReceiveApplicationPort Com_stPhiWhlSignADS*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stPhiWhlSignADS, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_SCU_VZ_Ue_Winkel_ADS_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_SCU_VZ_Ue_Winkel_ADS_u8,
									S_Maximum_APP_SCU_VZ_Ue_Winkel_ADS_SP0_SC0_u8_Rx)

									);

				}

				// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
				//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

				else

				if (

				(rba_ComScl_RawSignal_SCU_VZ_Ue_Winkel_ADS_u8
						>= S_Minimum_NET_SCU_VZ_Ue_Winkel_ADS_SP0_SC1_u8_Rx)
						&& (rba_ComScl_RawSignal_SCU_VZ_Ue_Winkel_ADS_u8
								<= S_Maximum_NET_SCU_VZ_Ue_Winkel_ADS_SP0_SC1_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal SCU_VZ_Ue_Winkel_ADS in Bit 0 of ReceiveApplicationPort Com_stPhiWhlSignADS*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stPhiWhlSignADS, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_SCU_VZ_Ue_Winkel_ADS_SP0_SC1_u8_Rx,
									rba_ComScl_RawSignal_SCU_VZ_Ue_Winkel_ADS_u8,
									S_Maximum_APP_SCU_VZ_Ue_Winkel_ADS_SP0_SC1_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_SCU_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : SCU_01_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : SCU_01_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : SCU_Ue_Winkel_ADS */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : SCU_VZ_Ue_Winkel_ADS */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_SCU_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

