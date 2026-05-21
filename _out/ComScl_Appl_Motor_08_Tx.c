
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

#include "Bfx.h"

/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */

/* USED_INTERFACES_END: */

/* REALIZED_INTERFACES:     */
/* REALIZED_INTERFACES_END: */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */

/******************************************************************************/
/* PDU name: Motor_08 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_Motor_08_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_Motor_08_TX)) {

		/***************************************************************************/
		/* SignalName  : Motor_08_CHK */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ENG08ChkSum >= S_Minimum_APP_Motor_08_CHK_SP0_SC0_u8_Tx)
						&& (Com_ENG08ChkSum
								<= S_Maximum_APP_Motor_08_CHK_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_Motor_08_CHK; SigMappingKey Motor_08_CHK_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_Motor_08_CHK_SP0_SC0_u8_Tx,
							Com_ENG08ChkSum,
							S_Maximum_NET_Motor_08_CHK_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_Motor_08_CHK((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : Motor_08_BZ */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ctENG08MsgCnt >= S_Minimum_APP_Motor_08_BZ_SP0_SC0_u8_Tx)
						&& (Com_ctENG08MsgCnt
								<= S_Maximum_APP_Motor_08_BZ_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_Motor_08_BZ; SigMappingKey Motor_08_BZ_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_Motor_08_BZ_SP0_SC0_u8_Tx,
							Com_ctENG08MsgCnt,
							S_Maximum_NET_Motor_08_BZ_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_Motor_08_BZ((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_QBit_Drehzahl_02 */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_QBit_Drehzahl_02 in Bit0 from TransmitApplicationPort Frm_False_cb*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Frm_False_cb, 0);

				/* SignalConversions */

				if (

				AppPortBits == S_Minimum_APP_MO_QBit_Drehzahl_02_SP0_SC0_u8_Tx)

				{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_QBit_Drehzahl_02_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_MO_QBit_Drehzahl_02_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_QBit_Drehzahl_02((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_QBit_Fahrpedalwerte_02 */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_QBit_Fahrpedalwerte_02 in Bit0 from TransmitApplicationPort Frm_False_cb*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Frm_False_cb, 0);

				/* SignalConversions */

				if (

				AppPortBits
						== S_Minimum_APP_MO_QBit_Fahrpedalwerte_02_SP0_SC0_u8_Tx)

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_QBit_Fahrpedalwerte_02_SP0_SC0_u8_Tx,
									AppPortBits,
									S_Maximum_NET_MO_QBit_Fahrpedalwerte_02_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_QBit_Fahrpedalwerte_02(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Status_Zylabschalt_02 */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_Status_Zylabschalt_02 in Bit0 from TransmitApplicationPort Com_stCylShOff*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Com_stCylShOff, 0);

				/* SignalConversions */

				if (

				(AppPortBits
						>= S_Minimum_APP_MO_Status_Zylabschalt_02_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_Status_Zylabschalt_02_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_Status_Zylabschalt_02_SP0_SC0_u8_Tx,
									AppPortBits,
									S_Maximum_NET_MO_Status_Zylabschalt_02_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Status_Zylabschalt_02(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Drehzahl_02 */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Epm_nEng >= S_Minimum_APP_MO_Drehzahl_02_SP0_SC0_u16_Tx)
						&& (Epm_nEng
								<= S_Maximum_APP_MO_Drehzahl_02_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Drehzahl_02; SigMappingKey MO_Drehzahl_02_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Epm_nEng,
							MO_Drehzahl_02_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Drehzahl_02((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Fahrpedalrohwert_02 */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((APP_rUnFlt
						>= S_Minimum_APP_MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx)
						&& (APP_rUnFlt
								<= S_Maximum_APP_MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Fahrpedalrohwert_02; SigMappingKey MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(APP_rUnFlt,
							MO_Fahrpedalrohwert_02_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Fahrpedalrohwert_02(
						(uint8) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_Motor_08_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

