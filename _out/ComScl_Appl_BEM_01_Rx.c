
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
/* PDU name: BEM_01 */
/******************************************************************************/
void rba_ComScl_Scl_Rx_BEM_01_V(void) {

	/***************************/
	/* Generic PDU information */
	/* runtime optimized       */
	/***************************/
	/* Indication Flag for Pdu */
	if (ComScl_IsRxPduIndication_BEM_01) {

		/***************************************************************************/
		/* SignalName  : BEM_01_CHK */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_BEM_01_CHK_u8
						>= S_Minimum_NET_BEM_01_CHK_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BEM_01_CHK_u8
								<= S_Maximum_NET_BEM_01_CHK_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_BEM_01_CHK; SigMappingKey BEM_01_CHK_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_BEM01Chksum =

					rba_ComScl_Bound(S_Minimum_APP_BEM_01_CHK_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_BEM_01_CHK_u8,
							S_Maximum_APP_BEM_01_CHK_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BEM_01_BZ */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_BEM_01_BZ_u8
						>= S_Minimum_NET_BEM_01_BZ_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BEM_01_BZ_u8
								<= S_Maximum_NET_BEM_01_BZ_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_BEM_01_BZ; SigMappingKey BEM_01_BZ_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_ctBEM01MsgCnt =

					rba_ComScl_Bound(S_Minimum_APP_BEM_01_BZ_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_BEM_01_BZ_u8,
							S_Maximum_APP_BEM_01_BZ_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BEM_P_Generator */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_BEM_P_Generator_u8
						>= S_Minimum_NET_BEM_P_Generator_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BEM_P_Generator_u8
								<= S_Maximum_NET_BEM_P_Generator_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_BEM_P_Generator; SigMappingKey BEM_P_Generator_SP0_SC0_u8_Rx*/

					// CALCULATED

					Com_pwrAltDes =

					rba_ComScl_ConvertIn2Out(
							rba_ComScl_RawSignal_BEM_P_Generator_u8,
							BEM_P_Generator_SP0_SC0_u8, NET, APP)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BEM_n_LLA */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_BEM_n_LLA_u8
						>= S_Minimum_NET_BEM_n_LLA_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BEM_n_LLA_u8
								<= S_Maximum_NET_BEM_n_LLA_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_BEM_n_LLA; SigMappingKey BEM_n_LLA_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stNIdlIncr =

					rba_ComScl_Bound(S_Minimum_APP_BEM_n_LLA_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_BEM_n_LLA_u8,
							S_Maximum_APP_BEM_n_LLA_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BEM_Anf_KL */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_BEM_Anf_KL_u8
						>= S_Minimum_NET_BEM_Anf_KL_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BEM_Anf_KL_u8
								<= S_Maximum_NET_BEM_Anf_KL_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_BEM_Anf_KL; SigMappingKey BEM_Anf_KL_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stFanDem =

					rba_ComScl_Bound(S_Minimum_APP_BEM_Anf_KL_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_BEM_Anf_KL_u8,
							S_Maximum_APP_BEM_Anf_KL_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

		/***************************************************************************/
		/* SignalName  : BEM_StartStopp_Info */
		/***************************************************************************/
		{

			{
				/* SignalConversions */

				if (

				((rba_ComScl_RawSignal_BEM_StartStopp_Info_u8
						>= S_Minimum_NET_BEM_StartStopp_Info_SP0_SC0_u8_Rx)
						&& (rba_ComScl_RawSignal_BEM_StartStopp_Info_u8
								<= S_Maximum_NET_BEM_StartStopp_Info_SP0_SC0_u8_Rx))

				)

				{
					/* rba_Nds_ReceiveSignalConversion_BEM_StartStopp_Info; SigMappingKey BEM_StartStopp_Info_SP0_SC0_u8_Rx*/

					// IN_DIRECT_OUT_DIRECT

					Com_stEEMStrtStop =

					rba_ComScl_Bound(
							S_Minimum_APP_BEM_StartStopp_Info_SP0_SC0_u8_Rx,
							rba_ComScl_RawSignal_BEM_StartStopp_Info_u8,
							S_Maximum_APP_BEM_StartStopp_Info_SP0_SC0_u8_Rx)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */

				}
			}

		}

	} else /* no PDU reception detected within 2 function calls of rba_ComScl_Scl_Rx_BEM_01_V */
	/* ---> perform actions */
	{

		/***************************************************************************/
		/* SignalName  : BEM_01_CHK */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BEM_01_BZ */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BEM_P_Generator */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BEM_n_LLA */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BEM_Anf_KL */
		/***************************************************************************/

		/***************************************************************************/
		/* SignalName  : BEM_StartStopp_Info */
		/***************************************************************************/

	}
}
/* End of Process rba_ComScl_Scl_Rx_BEM_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

