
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
/* PDU name: LWI_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_LWI_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_LWI_01) {

		/***************************************************************************/
		/* SignalName  : LWI_01_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_LWI_01_CHK_u8
						>= S_Minimum_NET_LWI_01_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LWI_01_CHK_u8
								<= S_Maximum_NET_LWI_01_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_LWI_01_CHK; SigMappingKey LWI_01_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_LWI01Chksum =

					rba_ComScl_Bound(S_Minimum_APP_LWI_01_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_LWI_01_CHK_u8,
							S_Maximum_APP_LWI_01_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LWI_01_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_LWI_01_BZ_u8
						>= S_Minimum_NET_LWI_01_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LWI_01_BZ_u8
								<= S_Maximum_NET_LWI_01_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_LWI_01_BZ; SigMappingKey LWI_01_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctLWI01MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_LWI_01_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_LWI_01_BZ_u8,
							S_Maximum_APP_LWI_01_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LWI_Sensorstatus */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_LWI_Sensorstatus_u8
						>= S_Minimum_NET_LWI_Sensorstatus_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LWI_Sensorstatus_u8
								<= S_Maximum_NET_LWI_Sensorstatus_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_LWI_Sensorstatus; SigMappingKey LWI_Sensorstatus_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stWhlSens =

					rba_ComScl_Bound(
							S_Minimum_APP_LWI_Sensorstatus_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_LWI_Sensorstatus_u8,
							S_Maximum_APP_LWI_Sensorstatus_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LWI_QBit_Lenkradwinkel */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_LWI_QBit_Lenkradwinkel_u8
						>= S_Minimum_NET_LWI_QBit_Lenkradwinkel_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LWI_QBit_Lenkradwinkel_u8
								<= S_Maximum_NET_LWI_QBit_Lenkradwinkel_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_LWI_QBit_Lenkradwinkel; SigMappingKey LWI_QBit_Lenkradwinkel_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stPhiWhl =

					rba_ComScl_Bound(
							S_Minimum_APP_LWI_QBit_Lenkradwinkel_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_LWI_QBit_Lenkradwinkel_u8,
							S_Maximum_APP_LWI_QBit_Lenkradwinkel_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LWI_Lenkradwinkel */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_LWI_Lenkradwinkel_u16
						>= S_Minimum_NET_LWI_Lenkradwinkel_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_LWI_Lenkradwinkel_u16
								<= S_Maximum_NET_LWI_Lenkradwinkel_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_LWI_Lenkradwinkel; SigMappingKey LWI_Lenkradwinkel_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_phiWhlAg =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_LWI_Lenkradwinkel_u16,
							LWI_Lenkradwinkel_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LWI_VZ_Lenkradwinkel */
		/***************************************************************************/
		{

			{
				/* NetworkRepresentations -> ApplicationRepresentation */

				if (

				(rba_ComScl_RawSignal_LWI_VZ_Lenkradwinkel_u8
						>= S_Minimum_NET_LWI_VZ_Lenkradwinkel_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LWI_VZ_Lenkradwinkel_u8
								<= S_Maximum_NET_LWI_VZ_Lenkradwinkel_SP0_SC0_u8_Rx))

						{

					// IN_DIRECT_OUT_DIRECT

					/****************************************************************************/
					/* Put ReceiveNetworkSignal LWI_VZ_Lenkradwinkel in Bit 0 of ReceiveApplicationPort Com_stPhiWhlSign*/
					/****************************************************************************/

					Bfx_PutBit_u8u8u8(&Com_stPhiWhlSign, 0,

							rba_ComScl_Bound(
									S_Minimum_APP_LWI_VZ_Lenkradwinkel_SP0_SC0_u8_Rx,
									rba_ComScl_RawSignal_LWI_VZ_Lenkradwinkel_u8,
									S_Maximum_APP_LWI_VZ_Lenkradwinkel_SP0_SC0_u8_Rx)

									);

				}

				else {
					/* the input value is not within the defined ranges: should not happen */
				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LWI_VZ_Lenkradw_Geschw */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_LWI_VZ_Lenkradw_Geschw_u8
						>= S_Minimum_NET_LWI_VZ_Lenkradw_Geschw_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_LWI_VZ_Lenkradw_Geschw_u8
								<= S_Maximum_NET_LWI_VZ_Lenkradw_Geschw_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_LWI_VZ_Lenkradw_Geschw; SigMappingKey LWI_VZ_Lenkradw_Geschw_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stWhlSpdSign =

					rba_ComScl_Bound(
							S_Minimum_APP_LWI_VZ_Lenkradw_Geschw_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_LWI_VZ_Lenkradw_Geschw_u8,
							S_Maximum_APP_LWI_VZ_Lenkradw_Geschw_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : LWI_Lenkradw_Geschw */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_LWI_Lenkradw_Geschw_u16
						>= S_Minimum_NET_LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_LWI_Lenkradw_Geschw_u16
								<= S_Maximum_NET_LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_LWI_Lenkradw_Geschw; SigMappingKey LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_dphiWhlSpd =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_LWI_Lenkradw_Geschw_u16,
							LWI_Lenkradw_Geschw_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_LWI_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : LWI_01_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LWI_01_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LWI_Sensorstatus */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LWI_QBit_Lenkradwinkel */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LWI_Lenkradwinkel */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LWI_VZ_Lenkradwinkel */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LWI_VZ_Lenkradw_Geschw */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : LWI_Lenkradw_Geschw */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_LWI_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

