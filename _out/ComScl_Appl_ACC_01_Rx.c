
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
/* PDU name: ACC_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_ACC_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_ACC_01) {

		/***************************************************************************/
		/* SignalName  : ACC_01_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ACC_01_CHK_u8
						>= S_Minimum_NET_ACC_01_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ACC_01_CHK_u8
								<= S_Maximum_NET_ACC_01_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ACC_01_CHK; SigMappingKey ACC_01_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ACC01Chksum =

					rba_ComScl_Bound(S_Minimum_APP_ACC_01_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ACC_01_CHK_u8,
							S_Maximum_APP_ACC_01_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ACC_01_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ACC_01_BZ_u8
						>= S_Minimum_NET_ACC_01_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ACC_01_BZ_u8
								<= S_Maximum_NET_ACC_01_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ACC_01_BZ; SigMappingKey ACC_01_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctACC01MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_ACC_01_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ACC_01_BZ_u8,
							S_Maximum_APP_ACC_01_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ACC_zul_Regelabw_unten */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ACC_zul_Regelabw_unten_u8
						>= S_Minimum_NET_ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ACC_zul_Regelabw_unten_u8
								<= S_Maximum_NET_ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ACC_zul_Regelabw_unten; SigMappingKey ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_aACCPtdDvtNgv =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_ACC_zul_Regelabw_unten_u8,
							ACC_zul_Regelabw_unten_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ACC_Sollbeschleunigung */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ACC_Sollbeschleunigung_u16
						>= S_Minimum_NET_ACC_Sollbeschleunigung_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_ACC_Sollbeschleunigung_u16
								<= S_Maximum_NET_ACC_Sollbeschleunigung_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ACC_Sollbeschleunigung; SigMappingKey ACC_Sollbeschleunigung_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_aACCDes =

					rba_ComScl_ConvertIn2Out_AB(
							rba_ComScl_RawSignal_ACC_Sollbeschleunigung_u16,
							ACC_Sollbeschleunigung_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ACC_zul_Regelabw_oben */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ACC_zul_Regelabw_oben_u8
						>= S_Minimum_NET_ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ACC_zul_Regelabw_oben_u8
								<= S_Maximum_NET_ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ACC_zul_Regelabw_oben; SigMappingKey ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_aACCPtdDvtPsv =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_ACC_zul_Regelabw_oben_u8,
							ACC_zul_Regelabw_oben_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ACC_neg_Sollbeschl_Grad */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ACC_neg_Sollbeschl_Grad_u8
						>= S_Minimum_NET_ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ACC_neg_Sollbeschl_Grad_u8
								<= S_Maximum_NET_ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ACC_neg_Sollbeschl_Grad; SigMappingKey ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_daACCNgvDes =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_ACC_neg_Sollbeschl_Grad_u8,
							ACC_neg_Sollbeschl_Grad_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ACC_pos_Sollbeschl_Grad */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ACC_pos_Sollbeschl_Grad_u8
						>= S_Minimum_NET_ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ACC_pos_Sollbeschl_Grad_u8
								<= S_Maximum_NET_ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ACC_pos_Sollbeschl_Grad; SigMappingKey ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_daACCPsvDes =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_ACC_pos_Sollbeschl_Grad_u8,
							ACC_pos_Sollbeschl_Grad_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ACC_Anhalten */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ACC_Anhalten_u8
						>= S_Minimum_NET_ACC_Anhalten_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ACC_Anhalten_u8
								<= S_Maximum_NET_ACC_Anhalten_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ACC_Anhalten; SigMappingKey ACC_Anhalten_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stACCStop =

					rba_ComScl_Bound(S_Minimum_APP_ACC_Anhalten_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ACC_Anhalten_u8,
							S_Maximum_APP_ACC_Anhalten_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ACC_Dynamik */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ACC_Dynamik_u8
						>= S_Minimum_NET_ACC_Dynamik_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ACC_Dynamik_u8
								<= S_Maximum_NET_ACC_Dynamik_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ACC_Dynamik; SigMappingKey ACC_Dynamik_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stACCDyn =

					rba_ComScl_Bound(S_Minimum_APP_ACC_Dynamik_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ACC_Dynamik_u8,
							S_Maximum_APP_ACC_Dynamik_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ACC_Status_ACC */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ACC_Status_ACC_u8
						>= S_Minimum_NET_ACC_Status_ACC_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ACC_Status_ACC_u8
								<= S_Maximum_NET_ACC_Status_ACC_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ACC_Status_ACC; SigMappingKey ACC_Status_ACC_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stACC =

					rba_ComScl_Bound(S_Minimum_APP_ACC_Status_ACC_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ACC_Status_ACC_u8,
							S_Maximum_APP_ACC_Status_ACC_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : ACC_Minimale_Bremsung */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_ACC_Minimale_Bremsung_u8
						>= S_Minimum_NET_ACC_Minimale_Bremsung_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_ACC_Minimale_Bremsung_u8
								<= S_Maximum_NET_ACC_Minimale_Bremsung_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_ACC_Minimale_Bremsung; SigMappingKey ACC_Minimale_Bremsung_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stACCBrkMin =

					rba_ComScl_Bound(
							S_Minimum_APP_ACC_Minimale_Bremsung_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_ACC_Minimale_Bremsung_u8,
							S_Maximum_APP_ACC_Minimale_Bremsung_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_ACC_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : ACC_01_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ACC_01_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ACC_zul_Regelabw_unten */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ACC_Sollbeschleunigung */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ACC_zul_Regelabw_oben */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ACC_neg_Sollbeschl_Grad */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ACC_pos_Sollbeschl_Grad */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ACC_Anhalten */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ACC_Dynamik */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ACC_Status_ACC */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : ACC_Minimale_Bremsung */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_ACC_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

