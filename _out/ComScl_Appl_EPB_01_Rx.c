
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
/* PDU name: EPB_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_EPB_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_EPB_01) {

		/***************************************************************************/
		/* SignalName  : EPB_01_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_EPB_01_CHK_u8
						>= S_Minimum_NET_EPB_01_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EPB_01_CHK_u8
								<= S_Maximum_NET_EPB_01_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_EPB_01_CHK; SigMappingKey EPB_01_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_EPB01Chksum =

					rba_ComScl_Bound(S_Minimum_APP_EPB_01_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_EPB_01_CHK_u8,
							S_Maximum_APP_EPB_01_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : EPB_01_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_EPB_01_BZ_u8
						>= S_Minimum_NET_EPB_01_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EPB_01_BZ_u8
								<= S_Maximum_NET_EPB_01_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_EPB_01_BZ; SigMappingKey EPB_01_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctEPB01MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_EPB_01_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_EPB_01_BZ_u8,
							S_Maximum_APP_EPB_01_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : EPB_QBit_Laengsbeschleunigung */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_EPB_QBit_Laengsbeschleunigung_u8
						>= S_Minimum_NET_EPB_QBit_Laengsbeschleunigung_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EPB_QBit_Laengsbeschleunigung_u8
								<= S_Maximum_NET_EPB_QBit_Laengsbeschleunigung_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_EPB_QBit_Laengsbeschleunigung; SigMappingKey EPB_QBit_Laengsbeschleunigung_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stPhiSlp =

							rba_ComScl_Bound(
									S_Minimum_APP_EPB_QBit_Laengsbeschleunigung_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_EPB_QBit_Laengsbeschleunigung_u8,
									S_Maximum_APP_EPB_QBit_Laengsbeschleunigung_SP0_SC0_u8_Rx)

									;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : EPB_QBit_Pedalweg_Kuppl */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_EPB_QBit_Pedalweg_Kuppl_u8
						>= S_Minimum_NET_EPB_QBit_Pedalweg_Kuppl_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EPB_QBit_Pedalweg_Kuppl_u8
								<= S_Maximum_NET_EPB_QBit_Pedalweg_Kuppl_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_EPB_QBit_Pedalweg_Kuppl; SigMappingKey EPB_QBit_Pedalweg_Kuppl_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stClthPos =

					rba_ComScl_Bound(
							S_Minimum_APP_EPB_QBit_Pedalweg_Kuppl_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_EPB_QBit_Pedalweg_Kuppl_u8,
							S_Maximum_APP_EPB_QBit_Pedalweg_Kuppl_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : EPB_Freig_Verzoeg_Anf */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_EPB_Freig_Verzoeg_Anf_u8
						>= S_Minimum_NET_EPB_Freig_Verzoeg_Anf_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EPB_Freig_Verzoeg_Anf_u8
								<= S_Maximum_NET_EPB_Freig_Verzoeg_Anf_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal EPB_Freig_Verzoeg_Anf in Bit 1 of ReceiveApplicationPort Com_stEmgcyDeclDem*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stEmgcyDeclDem, 1,

							rba_ComScl_Bound(
									S_Minimum_APP_EPB_Freig_Verzoeg_Anf_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_EPB_Freig_Verzoeg_Anf_u8,
									S_Maximum_APP_EPB_Freig_Verzoeg_Anf_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : EPB_Laengsbeschleunigung */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_EPB_Laengsbeschleunigung_u8
						>= S_Minimum_NET_EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EPB_Laengsbeschleunigung_u8
								<= S_Maximum_NET_EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_EPB_Laengsbeschleunigung; SigMappingKey EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_aPhiSlp =

					rba_ComScl_ConvertIn2Out_AB(
							rba_ComScl_RawSignal_EPB_Laengsbeschleunigung_u8,
							EPB_Laengsbeschleunigung_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : EPB_Pedalweg_Kuppl */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_EPB_Pedalweg_Kuppl_u8
						>= S_Minimum_NET_EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EPB_Pedalweg_Kuppl_u8
								<= S_Maximum_NET_EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_EPB_Pedalweg_Kuppl; SigMappingKey EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_rClthPos =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_EPB_Pedalweg_Kuppl_u8,
							EPB_Pedalweg_Kuppl_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : EPB_Fehlerstatus */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_EPB_Fehlerstatus_u8
						>= S_Minimum_NET_EPB_Fehlerstatus_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EPB_Fehlerstatus_u8
								<= S_Maximum_NET_EPB_Fehlerstatus_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_EPB_Fehlerstatus; SigMappingKey EPB_Fehlerstatus_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stEPBErr =

					rba_ComScl_Bound(
							S_Minimum_APP_EPB_Fehlerstatus_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_EPB_Fehlerstatus_u8,
							S_Maximum_APP_EPB_Fehlerstatus_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : EPB_Schalterposition */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_EPB_Schalterposition_u8
						>= S_Minimum_NET_EPB_Schalterposition_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EPB_Schalterposition_u8
								<= S_Maximum_NET_EPB_Schalterposition_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_EPB_Schalterposition; SigMappingKey EPB_Schalterposition_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stEPBDem =

					rba_ComScl_Bound(
							S_Minimum_APP_EPB_Schalterposition_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_EPB_Schalterposition_u8,
							S_Maximum_APP_EPB_Schalterposition_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}
		/***************************************************************************/
		/* SignalName  : EPB_Schalterposition */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_EPB_Schalterposition_u8
						>= S_Minimum_NET_EPB_Schalterposition_SP1_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EPB_Schalterposition_u8
								<= S_Maximum_NET_EPB_Schalterposition_SP1_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal EPB_Schalterposition in Bit 0 of ReceiveApplicationPort Com_stEPBDem*/
					/****************************************************************************/

					Bfx_PutBits_u8u8u8u8(&Com_stEPBDem, 0, 2,

							rba_ComScl_Bound(
									S_Minimum_APP_EPB_Schalterposition_SP1_SC0_u8_Rx,
									rba_ComScl_RawSignal_EPB_Schalterposition_u8,
									S_Maximum_APP_EPB_Schalterposition_SP1_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : EPB_QBit_Schalterpos */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_EPB_QBit_Schalterpos_u8
						>= S_Minimum_NET_EPB_QBit_Schalterpos_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EPB_QBit_Schalterpos_u8
								<= S_Maximum_NET_EPB_QBit_Schalterpos_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal EPB_QBit_Schalterpos in Bit 2 of ReceiveApplicationPort Com_stEPBDem*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stEPBDem, 2,

							rba_ComScl_Bound(
									S_Minimum_APP_EPB_QBit_Schalterpos_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_EPB_QBit_Schalterpos_u8,
									S_Maximum_APP_EPB_QBit_Schalterpos_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : EPB_Status */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_EPB_Status_u8
						>= S_Minimum_NET_EPB_Status_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_EPB_Status_u8
								<= S_Maximum_NET_EPB_Status_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_EPB_Status; SigMappingKey EPB_Status_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stEPB =

					rba_ComScl_Bound(S_Minimum_APP_EPB_Status_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_EPB_Status_u8,
							S_Maximum_APP_EPB_Status_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_EPB_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : EPB_01_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : EPB_01_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : EPB_QBit_Laengsbeschleunigung */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : EPB_QBit_Pedalweg_Kuppl */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : EPB_Freig_Verzoeg_Anf */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : EPB_Laengsbeschleunigung */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : EPB_Pedalweg_Kuppl */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : EPB_Fehlerstatus */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : EPB_Schalterposition */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : EPB_Schalterposition */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : EPB_QBit_Schalterpos */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : EPB_Status */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_EPB_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

