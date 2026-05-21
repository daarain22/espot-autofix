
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
/* PDU name: TSK_01 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_TSK_01_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_TSK_01_TX)) {

		/***************************************************************************/
		/* SignalName  : TSK_01_CHK */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_TSK01ChkSum >= S_Minimum_APP_TSK_01_CHK_SP0_SC0_u8_Tx)
						&& (Com_TSK01ChkSum
								<= S_Maximum_APP_TSK_01_CHK_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_01_CHK; SigMappingKey TSK_01_CHK_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_TSK_01_CHK_SP0_SC0_u8_Tx,
							Com_TSK01ChkSum,
							S_Maximum_NET_TSK_01_CHK_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_01_CHK((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_01_BZ */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ctTSK01MsgCnt >= S_Minimum_APP_TSK_01_BZ_SP0_SC0_u8_Tx)
						&& (Com_ctTSK01MsgCnt
								<= S_Maximum_APP_TSK_01_BZ_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_01_BZ; SigMappingKey TSK_01_BZ_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_TSK_01_BZ_SP0_SC0_u8_Tx,
							Com_ctTSK01MsgCnt,
							S_Maximum_NET_TSK_01_BZ_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_01_BZ((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_QBit_Steigung */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_stRSlpRoad
						>= S_Minimum_APP_TSK_QBit_Steigung_SP0_SC0_u8_Tx)
						&& (ACCI_stRSlpRoad
								<= S_Maximum_APP_TSK_QBit_Steigung_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_QBit_Steigung; SigMappingKey TSK_QBit_Steigung_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_TSK_QBit_Steigung_SP0_SC0_u8_Tx,
							ACCI_stRSlpRoad,
							S_Maximum_NET_TSK_QBit_Steigung_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_QBit_Steigung((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Status_AB */
		/***************************************************************************/
		{

			{
				uint32 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_stDrvTrnCoShOff
						>= S_Minimum_APP_TSK_Status_AB_SP0_SC0_u32_Tx)
						&& (ACCI_stDrvTrnCoShOff
								<= S_Maximum_APP_TSK_Status_AB_SP0_SC0_u32_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Status_AB; SigMappingKey TSK_Status_AB_SP0_SC0_u32_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_TSK_Status_AB_SP0_SC0_u32_Tx,
							ACCI_stDrvTrnCoShOff,
							S_Maximum_NET_TSK_Status_AB_SP0_SC0_u32_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Status_AB((uint32) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Steigung */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_rSlpRoad >= S_Minimum_APP_TSK_Steigung_SP0_SC0_u8_Tx)
						&& (ACCI_rSlpRoad
								<= S_Maximum_APP_TSK_Steigung_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Steigung; SigMappingKey TSK_Steigung_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(ACCI_rSlpRoad,
							TSK_Steigung_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Steigung((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_amax_moeglich */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Gbx_aMax >= S_Minimum_APP_TSK_amax_moeglich_SP0_SC0_u16_Tx)
						&& (Gbx_aMax
								<= S_Maximum_APP_TSK_amax_moeglich_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_amax_moeglich; SigMappingKey TSK_amax_moeglich_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Gbx_aMax,
							TSK_amax_moeglich_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_amax_moeglich((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Getriebeinfo */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stTSKGbxInfo
						>= S_Minimum_APP_TSK_Getriebeinfo_SP0_SC0_u8_Tx)
						&& (Com_stTSKGbxInfo
								<= S_Maximum_APP_TSK_Getriebeinfo_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Getriebeinfo; SigMappingKey TSK_Getriebeinfo_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_TSK_Getriebeinfo_SP0_SC0_u8_Tx,
							Com_stTSKGbxInfo,
							S_Maximum_NET_TSK_Getriebeinfo_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Getriebeinfo((uint8) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_TSK_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

