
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
#include "ComScl_Appl_MappingSignals_Tx.h"
#include "ComScl_Appl_TxSignalCopy.h"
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
/* PDU name: WIV_01 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_WIV_01_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_WIV_01_TX)) {

		/***************************************************************************/
		/* SignalName  : WIV_t_min */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_tiSrvIntrvMin >= S_Minimum_APP_WIV_t_min_SP0_SC0_u8_Tx)
						&& (Com_tiSrvIntrvMin
								<= S_Maximum_APP_WIV_t_min_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_WIV_t_min; SigMappingKey WIV_t_min_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_WIV_t_min_SP0_SC0_u8_Tx,
							Com_tiSrvIntrvMin,
							S_Maximum_NET_WIV_t_min_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_WIV_t_min((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : WIV_t_max */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_tiSrvIntrvMax >= S_Minimum_APP_WIV_t_max_SP0_SC0_u8_Tx)
						&& (Com_tiSrvIntrvMax
								<= S_Maximum_APP_WIV_t_max_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_WIV_t_max; SigMappingKey WIV_t_max_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_WIV_t_max_SP0_SC0_u8_Tx,
							Com_tiSrvIntrvMax,
							S_Maximum_NET_WIV_t_max_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_WIV_t_max((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : WIV_W_min */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_lSrvIntrvMin >= S_Minimum_APP_WIV_W_min_SP0_SC0_u8_Tx)
						&& (Com_lSrvIntrvMin
								<= S_Maximum_APP_WIV_W_min_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_WIV_W_min; SigMappingKey WIV_W_min_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_lSrvIntrvMin,
							WIV_W_min_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_WIV_W_min((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : WIV_W_max */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_lSrvIntrvMax >= S_Minimum_APP_WIV_W_max_SP0_SC0_u8_Tx)
						&& (Com_lSrvIntrvMax
								<= S_Maximum_APP_WIV_W_max_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_WIV_W_max; SigMappingKey WIV_W_max_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_lSrvIntrvMax,
							WIV_W_max_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_WIV_W_max((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : WIV_Russindex */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				(Com_dSotEquiv >= S_Minimum_APP_WIV_Russindex_SP0_SC0_u16_Tx)
						&& (Com_dSotEquiv
								<= S_Maximum_APP_WIV_Russindex_SP0_SC0_u16_Tx))

						{

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_dSotEquiv,
							WIV_Russindex_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_WIV_Russindex((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : WIV_Verschleissindex */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				(Com_dWearConsEquiv
						>= S_Minimum_APP_WIV_Verschleissindex_SP0_SC0_u16_Tx)
						&& (Com_dWearConsEquiv
								<= S_Maximum_APP_WIV_Verschleissindex_SP0_SC0_u16_Tx))

						{

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_dWearConsEquiv,
							WIV_Verschleissindex_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_WIV_Verschleissindex((uint16) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_WIV_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

