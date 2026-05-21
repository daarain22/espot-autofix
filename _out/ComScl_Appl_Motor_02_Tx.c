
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
/* PDU name: Motor_02 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_Motor_02_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_Motor_02_TX)) {

		/***************************************************************************/
		/* SignalName  : Motor_02_CHK */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ENG02Chksum >= S_Minimum_APP_Motor_02_CHK_SP0_SC0_u8_Tx)
						&& (Com_ENG02Chksum
								<= S_Maximum_APP_Motor_02_CHK_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_Motor_02_CHK; SigMappingKey Motor_02_CHK_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_Motor_02_CHK_SP0_SC0_u8_Tx,
							Com_ENG02Chksum,
							S_Maximum_NET_Motor_02_CHK_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_Motor_02_CHK((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : Motor_02_BZ */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ctENG02MsgCnt >= S_Minimum_APP_Motor_02_BZ_SP0_SC0_u8_Tx)
						&& (Com_ctENG02MsgCnt
								<= S_Maximum_APP_Motor_02_BZ_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_Motor_02_BZ; SigMappingKey Motor_02_BZ_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_Motor_02_BZ_SP0_SC0_u8_Tx,
							Com_ctENG02MsgCnt,
							S_Maximum_NET_Motor_02_BZ_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_Motor_02_BZ((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Mom_ZWR */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_trqMin >= S_Minimum_APP_MO_Mom_ZWR_SP0_SC0_u16_Tx)
						&& (Com_trqMin
								<= S_Maximum_APP_MO_Mom_ZWR_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Mom_ZWR; SigMappingKey MO_Mom_ZWR_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_trqMin,
							MO_Mom_ZWR_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Mom_ZWR((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Mom_Soll */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_trqGbxDes >= S_Minimum_APP_MO_Mom_Soll_SP0_SC0_u16_Tx)
						&& (Com_trqGbxDes
								<= S_Maximum_APP_MO_Mom_Soll_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Mom_Soll; SigMappingKey MO_Mom_Soll_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_trqGbxDes,
							MO_Mom_Soll_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Mom_Soll((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Mom_Ist */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_trqGbxCurr >= S_Minimum_APP_MO_Mom_Ist_SP0_SC0_u16_Tx)
						&& (Com_trqGbxCurr
								<= S_Maximum_APP_MO_Mom_Ist_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Mom_Ist; SigMappingKey MO_Mom_Ist_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_trqGbxCurr,
							MO_Mom_Ist_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Mom_Ist((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Status_Zylabschalt_01 */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_Status_Zylabschalt_01 in Bit0 from TransmitApplicationPort Com_stCylShOff*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Com_stCylShOff, 0);

				/* SignalConversions */

				if (

				(AppPortBits
						>= S_Minimum_APP_MO_Status_Zylabschalt_01_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_Status_Zylabschalt_01_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_Status_Zylabschalt_01_SP0_SC0_u8_Tx,
									AppPortBits,
									S_Maximum_NET_MO_Status_Zylabschalt_01_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Status_Zylabschalt_01(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Status_Normalbetrieb_01_Motor_02 */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_Status_Normalbetrieb_01_Motor_02 in Bit0 from TransmitApplicationPort Com_stEng*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Com_stEng, 0);

				/* SignalConversions */

				if (

				(AppPortBits
						>= S_Minimum_APP_MO_Status_Normalbetrieb_01_Motor_02_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_Status_Normalbetrieb_01_Motor_02_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_Status_Normalbetrieb_01_Motor_02_SP0_SC0_u8_Tx,
									AppPortBits,
									S_Maximum_NET_MO_Status_Normalbetrieb_01_Motor_02_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Status_Normalbetrieb_01_Motor_02(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Gangposition */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_numGearPos >= S_Minimum_APP_MO_Gangposition_SP0_SC0_u8_Tx)
						&& (Com_numGearPos
								<= S_Maximum_APP_MO_Gangposition_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Gangposition; SigMappingKey MO_Gangposition_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Gangposition_SP0_SC0_u8_Tx,
							Com_numGearPos,
							S_Maximum_NET_MO_Gangposition_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Gangposition((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Momentenintegral */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_rIncrRmn
						>= S_Minimum_APP_MO_Momentenintegral_SP0_SC0_u8_Tx)
						&& (Com_rIncrRmn
								<= S_Maximum_APP_MO_Momentenintegral_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Momentenintegral; SigMappingKey MO_Momentenintegral_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_rIncrRmn,
							MO_Momentenintegral_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Momentenintegral((uint8) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_Motor_02_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

