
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
/* PDU name: OBD_Tankgeber_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_OBD_Tankgeber_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_OBD_Tankgeber_01) {

		/***************************************************************************/
		/* SignalName  : OBD_TG_F_Status_1 */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_OBD_TG_F_Status_1_u8
						>= S_Minimum_NET_OBD_TG_F_Status_1_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_OBD_TG_F_Status_1_u8
								<= S_Maximum_NET_OBD_TG_F_Status_1_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_OBD_TG_F_Status_1; SigMappingKey OBD_TG_F_Status_1_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stFlSysErr1 =

					rba_ComScl_Bound(
							S_Minimum_APP_OBD_TG_F_Status_1_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_OBD_TG_F_Status_1_u8,
							S_Maximum_APP_OBD_TG_F_Status_1_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_TG_F_Status_2 */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_OBD_TG_F_Status_2_u8
						>= S_Minimum_NET_OBD_TG_F_Status_2_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_OBD_TG_F_Status_2_u8
								<= S_Maximum_NET_OBD_TG_F_Status_2_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_OBD_TG_F_Status_2; SigMappingKey OBD_TG_F_Status_2_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stFlSysErr2 =

					rba_ComScl_Bound(
							S_Minimum_APP_OBD_TG_F_Status_2_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_OBD_TG_F_Status_2_u8,
							S_Maximum_APP_OBD_TG_F_Status_2_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_TG_F_Status_3 */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_OBD_TG_F_Status_3_u8
						>= S_Minimum_NET_OBD_TG_F_Status_3_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_OBD_TG_F_Status_3_u8
								<= S_Maximum_NET_OBD_TG_F_Status_3_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_OBD_TG_F_Status_3; SigMappingKey OBD_TG_F_Status_3_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stFlSysErr3 =

					rba_ComScl_Bound(
							S_Minimum_APP_OBD_TG_F_Status_3_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_OBD_TG_F_Status_3_u8,
							S_Maximum_APP_OBD_TG_F_Status_3_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_TG_F_Status_4 */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_OBD_TG_F_Status_4_u8
						>= S_Minimum_NET_OBD_TG_F_Status_4_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_OBD_TG_F_Status_4_u8
								<= S_Maximum_NET_OBD_TG_F_Status_4_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_OBD_TG_F_Status_4; SigMappingKey OBD_TG_F_Status_4_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stFlSysErr4 =

					rba_ComScl_Bound(
							S_Minimum_APP_OBD_TG_F_Status_4_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_OBD_TG_F_Status_4_u8,
							S_Maximum_APP_OBD_TG_F_Status_4_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_TG_Sens_Rohwert_1 */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_1_u16
						>= S_Minimum_NET_OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_1_u16
								<= S_Maximum_NET_OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_OBD_TG_Sens_Rohwert_1; SigMappingKey OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_resFlSysRaw1 =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_1_u16,
							OBD_TG_Sens_Rohwert_1_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_TG_Sens_Rohwert_2 */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_2_u16
						>= S_Minimum_NET_OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_2_u16
								<= S_Maximum_NET_OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_OBD_TG_Sens_Rohwert_2; SigMappingKey OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_resFlSysRaw2 =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_2_u16,
							OBD_TG_Sens_Rohwert_2_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_TG_Sens_Rohwert_3 */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_3_u16
						>= S_Minimum_NET_OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_3_u16
								<= S_Maximum_NET_OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_OBD_TG_Sens_Rohwert_3; SigMappingKey OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_resFlSysRaw3 =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_3_u16,
							OBD_TG_Sens_Rohwert_3_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : OBD_TG_Sens_Rohwert_4 */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_4_u16
						>= S_Minimum_NET_OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx)
						&& (rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_4_u16
								<= S_Maximum_NET_OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_OBD_TG_Sens_Rohwert_4; SigMappingKey OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx*/

					// CALCULATED

					Com_resFlSysRaw4 =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_4_u16,
							OBD_TG_Sens_Rohwert_4_SP0_SC0_u16, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_OBD_Tankgeber_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : OBD_TG_F_Status_1 */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : OBD_TG_F_Status_2 */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : OBD_TG_F_Status_3 */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : OBD_TG_F_Status_4 */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : OBD_TG_Sens_Rohwert_1 */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : OBD_TG_Sens_Rohwert_2 */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : OBD_TG_Sens_Rohwert_3 */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : OBD_TG_Sens_Rohwert_4 */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_OBD_Tankgeber_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

