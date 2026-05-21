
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
/* PDU name: Gateway_11 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_Gateway_11_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_Gateway_11) {

		/***************************************************************************/
		/* SignalName  : SMLS_01_alt */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_SMLS_01_alt_u8
						>= S_Minimum_NET_SMLS_01_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_SMLS_01_alt_u8
								<= S_Maximum_NET_SMLS_01_alt_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_SMLS_01_alt; SigMappingKey SMLS_01_alt_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stSMLS01FrmTO =

					rba_ComScl_Bound(S_Minimum_APP_SMLS_01_alt_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_SMLS_01_alt_u8,
							S_Maximum_APP_SMLS_01_alt_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BCM1_02_alt_Gateway_11 */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_BCM1_02_alt_Gateway_11_u8
						>= S_Minimum_NET_BCM1_02_alt_Gateway_11_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM1_02_alt_Gateway_11_u8
								<= S_Maximum_NET_BCM1_02_alt_Gateway_11_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal BCM1_02_alt_Gateway_11 in Bit 7 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 7,

							rba_ComScl_Bound(
									S_Minimum_APP_BCM1_02_alt_Gateway_11_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_BCM1_02_alt_Gateway_11_u8,
									S_Maximum_APP_BCM1_02_alt_Gateway_11_SP0_SC0_u8_Rx)

									);

				}

				// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
				//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

				else

				if (

				(rba_ComScl_RawSignal_BCM1_02_alt_Gateway_11_u8
						>= S_Minimum_NET_BCM1_02_alt_Gateway_11_SP0_SC1_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM1_02_alt_Gateway_11_u8
								<= S_Maximum_NET_BCM1_02_alt_Gateway_11_SP0_SC1_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal BCM1_02_alt_Gateway_11 in Bit 7 of ReceiveApplicationPort Com_stRtdFrmTO*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stRtdFrmTO, 7,

							rba_ComScl_Bound(
									S_Minimum_APP_BCM1_02_alt_Gateway_11_SP0_SC1_u8_Rx,
									rba_ComScl_RawSignal_BCM1_02_alt_Gateway_11_u8,
									S_Maximum_APP_BCM1_02_alt_Gateway_11_SP0_SC1_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BCM2_02_alt */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_BCM2_02_alt_u8
						>= S_Minimum_NET_BCM2_02_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM2_02_alt_u8
								<= S_Maximum_NET_BCM2_02_alt_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal BCM2_02_alt in Bit 3 of ReceiveApplicationPort Com_stBCMFrmTOut*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stBCMFrmTOut, 3,

							rba_ComScl_Bound(
									S_Minimum_APP_BCM2_02_alt_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_BCM2_02_alt_u8,
									S_Maximum_APP_BCM2_02_alt_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : HYB_Anf_E_Mode_alt */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_HYB_Anf_E_Mode_alt_u8
						>= S_Minimum_NET_HYB_Anf_E_Mode_alt_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_HYB_Anf_E_Mode_alt_u8
								<= S_Maximum_NET_HYB_Anf_E_Mode_alt_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_HYB_Anf_E_Mode_alt; SigMappingKey HYB_Anf_E_Mode_alt_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stElecDrvReqTOut =

					rba_ComScl_Bound(
							S_Minimum_APP_HYB_Anf_E_Mode_alt_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_HYB_Anf_E_Mode_alt_u8,
							S_Maximum_APP_HYB_Anf_E_Mode_alt_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BH_Blinker_li */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_BH_Blinker_li_u8
						>= S_Minimum_NET_BH_Blinker_li_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BH_Blinker_li_u8
								<= S_Maximum_NET_BH_Blinker_li_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal BH_Blinker_li in Bit 0 of ReceiveApplicationPort Com_stDirInd*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stDirInd, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_BH_Blinker_li_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_BH_Blinker_li_u8,
									S_Maximum_APP_BH_Blinker_li_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BH_Blinker_re */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_BH_Blinker_re_u8
						>= S_Minimum_NET_BH_Blinker_re_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BH_Blinker_re_u8
								<= S_Maximum_NET_BH_Blinker_re_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal BH_Blinker_re in Bit 1 of ReceiveApplicationPort Com_stDirInd*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stDirInd, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_BH_Blinker_re_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_BH_Blinker_re_u8,
									S_Maximum_APP_BH_Blinker_re_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BCM1_MH_Schalter */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_BCM1_MH_Schalter_u8
						>= S_Minimum_NET_BCM1_MH_Schalter_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BCM1_MH_Schalter_u8
								<= S_Maximum_NET_BCM1_MH_Schalter_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal BCM1_MH_Schalter in Bit 1 of ReceiveApplicationPort Com_stHood*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stHood, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_BCM1_MH_Schalter_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_BCM1_MH_Schalter_u8,
									S_Maximum_APP_BCM1_MH_Schalter_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : HYB_Anf_E_Mode */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_HYB_Anf_E_Mode_u8
						>= S_Minimum_NET_HYB_Anf_E_Mode_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_HYB_Anf_E_Mode_u8
								<= S_Maximum_NET_HYB_Anf_E_Mode_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_HYB_Anf_E_Mode; SigMappingKey HYB_Anf_E_Mode_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stElecDrvReq =

					rba_ComScl_Bound(S_Minimum_APP_HYB_Anf_E_Mode_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_HYB_Anf_E_Mode_u8,
							S_Maximum_APP_HYB_Anf_E_Mode_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_Gateway_11_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : SMLS_01_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BCM1_02_alt_Gateway_11 */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BCM2_02_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : HYB_Anf_E_Mode_alt */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BH_Blinker_li */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BH_Blinker_re */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BCM1_MH_Schalter */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : HYB_Anf_E_Mode */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_Gateway_11_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

