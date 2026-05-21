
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
/* PDU name: ESP_03 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_ESP_03_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_ESP_03) {

		/***************************************************************************/
		/* SignalName  : ESP_03_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_03_CHK_u8
						>= S_Minimum_NET_ESP_03_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_03_CHK_u8
								<= S_Maximum_NET_ESP_03_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_03_CHK; SigMappingKey ESP_03_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ESP03Chksum =

					rba_ComScl_Bound(S_Minimum_APP_ESP_03_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_03_CHK_u8,
							S_Maximum_APP_ESP_03_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_03_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_03_BZ_u8
						>= S_Minimum_NET_ESP_03_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_03_BZ_u8
								<= S_Maximum_NET_ESP_03_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_03_BZ; SigMappingKey ESP_03_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctESP03MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_ESP_03_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ESP_03_BZ_u8,
							S_Maximum_APP_ESP_03_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_VL_FR */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_VL_FR_u8
						>= S_Minimum_NET_ESP_VL_FR_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_VL_FR_u8
								<= S_Maximum_NET_ESP_VL_FR_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_VL_FR in Bit 0 of ReceiveApplicationPort Com_stWhlDir*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stWhlDir, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_VL_FR_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_VL_FR_u8,
									S_Maximum_APP_ESP_VL_FR_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_VR_FR */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_VR_FR_u8
						>= S_Minimum_NET_ESP_VR_FR_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_VR_FR_u8
								<= S_Maximum_NET_ESP_VR_FR_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_VR_FR in Bit 1 of ReceiveApplicationPort Com_stWhlDir*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stWhlDir, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_VR_FR_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_VR_FR_u8,
									S_Maximum_APP_ESP_VR_FR_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_HL_FR */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_HL_FR_u8
						>= S_Minimum_NET_ESP_HL_FR_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_HL_FR_u8
								<= S_Maximum_NET_ESP_HL_FR_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_HL_FR in Bit 2 of ReceiveApplicationPort Com_stWhlDir*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stWhlDir, 2,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_HL_FR_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_HL_FR_u8,
									S_Maximum_APP_ESP_HL_FR_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_HR_FR */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_ESP_HR_FR_u8
						>= S_Minimum_NET_ESP_HR_FR_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ESP_HR_FR_u8
								<= S_Maximum_NET_ESP_HR_FR_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal ESP_HR_FR in Bit 3 of ReceiveApplicationPort Com_stWhlDir*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stWhlDir, 3,

							rba_ComScl_Bound(
									S_Minimum_APP_ESP_HR_FR_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_ESP_HR_FR_u8,
									S_Maximum_APP_ESP_HR_FR_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_VL_Radgeschw */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_VL_Radgeschw_u16
						>= S_Minimum_NET_ESP_VL_Radgeschw_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_ESP_VL_Radgeschw_u16
								<= S_Maximum_NET_ESP_VL_Radgeschw_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_VL_Radgeschw; SigMappingKey ESP_VL_Radgeschw_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_vWhlFrtL =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_ESP_VL_Radgeschw_u16,
							ESP_VL_Radgeschw_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_VR_Radgeschw */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_VR_Radgeschw_u16
						>= S_Minimum_NET_ESP_VR_Radgeschw_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_ESP_VR_Radgeschw_u16
								<= S_Maximum_NET_ESP_VR_Radgeschw_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_VR_Radgeschw; SigMappingKey ESP_VR_Radgeschw_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_vWhlFrtR =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_ESP_VR_Radgeschw_u16,
							ESP_VR_Radgeschw_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_HL_Radgeschw */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_HL_Radgeschw_u16
						>= S_Minimum_NET_ESP_HL_Radgeschw_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_ESP_HL_Radgeschw_u16
								<= S_Maximum_NET_ESP_HL_Radgeschw_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_HL_Radgeschw; SigMappingKey ESP_HL_Radgeschw_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_vWhlRrL =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_ESP_HL_Radgeschw_u16,
							ESP_HL_Radgeschw_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ESP_HR_Radgeschw */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ESP_HR_Radgeschw_u16
						>= S_Minimum_NET_ESP_HR_Radgeschw_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_ESP_HR_Radgeschw_u16
								<= S_Maximum_NET_ESP_HR_Radgeschw_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ESP_HR_Radgeschw; SigMappingKey ESP_HR_Radgeschw_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_vWhlRrR =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_ESP_HR_Radgeschw_u16,
							ESP_HR_Radgeschw_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_ESP_03_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : ESP_03_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_03_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_VL_FR */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_VR_FR */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_HL_FR */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_HR_FR */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_VL_Radgeschw */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_VR_Radgeschw */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_HL_Radgeschw */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ESP_HR_Radgeschw */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_ESP_03_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

