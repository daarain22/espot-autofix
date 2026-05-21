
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
/* PDU name: Motor_01 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_Motor_01_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_Motor_01_TX)) {

		/***************************************************************************/
		/* SignalName  : Motor_01_CHK */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ENG01Chksum >= S_Minimum_APP_Motor_01_CHK_SP0_SC0_u8_Tx)
						&& (Com_ENG01Chksum
								<= S_Maximum_APP_Motor_01_CHK_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_Motor_01_CHK; SigMappingKey Motor_01_CHK_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_Motor_01_CHK_SP0_SC0_u8_Tx,
							Com_ENG01Chksum,
							S_Maximum_NET_Motor_01_CHK_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_Motor_01_CHK((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : Motor_01_BZ */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ctENG01MsgCnt >= S_Minimum_APP_Motor_01_BZ_SP0_SC0_u8_Tx)
						&& (Com_ctENG01MsgCnt
								<= S_Maximum_APP_Motor_01_BZ_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_Motor_01_BZ; SigMappingKey Motor_01_BZ_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_Motor_01_BZ_SP0_SC0_u8_Tx,
							Com_ctENG01MsgCnt,
							S_Maximum_NET_Motor_01_BZ_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_Motor_01_BZ((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Mom_o_ex */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_trqInrEngNoExtDem
						>= S_Minimum_APP_MO_Mom_o_ex_SP0_SC0_u16_Tx)
						&& (Com_trqInrEngNoExtDem
								<= S_Maximum_APP_MO_Mom_o_ex_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Mom_o_ex; SigMappingKey MO_Mom_o_ex_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_trqInrEngNoExtDem,
							MO_Mom_o_ex_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Mom_o_ex((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Mom_m_ex */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_trqInrEng >= S_Minimum_APP_MO_Mom_m_ex_SP0_SC0_u16_Tx)
						&& (Com_trqInrEng
								<= S_Maximum_APP_MO_Mom_m_ex_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Mom_m_ex; SigMappingKey MO_Mom_m_ex_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_trqInrEng,
							MO_Mom_m_ex_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Mom_m_ex((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Mom_Verlust */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_trqFrc >= S_Minimum_APP_MO_Mom_Verlust_SP0_SC0_u16_Tx)
						&& (Com_trqFrc
								<= S_Maximum_APP_MO_Mom_Verlust_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Mom_Verlust; SigMappingKey MO_Mom_Verlust_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_trqFrc,
							MO_Mom_Verlust_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Mom_Verlust((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Mom_Begrenzung */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_trqLim >= S_Minimum_APP_MO_Mom_Begrenzung_SP0_SC0_u16_Tx)
						&& (Com_trqLim
								<= S_Maximum_APP_MO_Mom_Begrenzung_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Mom_Begrenzung; SigMappingKey MO_Mom_Begrenzung_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_trqLim,
							MO_Mom_Begrenzung_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Mom_Begrenzung((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Mom_Fahrerwunsch */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_trqDrvDem
						>= S_Minimum_APP_MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx)
						&& (Com_trqDrvDem
								<= S_Maximum_APP_MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Mom_Fahrerwunsch; SigMappingKey MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_trqDrvDem,
							MO_Mom_Fahrerwunsch_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Mom_Fahrerwunsch((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Kickdown */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stKD >= S_Minimum_APP_MO_Kickdown_SP0_SC0_u8_Tx)
						&& (Com_stKD <= S_Maximum_APP_MO_Kickdown_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Kickdown; SigMappingKey MO_Kickdown_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_Kickdown_SP0_SC0_u8_Tx,
							Com_stKD, S_Maximum_NET_MO_Kickdown_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Kickdown((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_KD_Fehler */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stDFESEntry >= S_Minimum_APP_MO_KD_Fehler_SP0_SC0_u8_Tx)
						&& (Com_stDFESEntry
								<= S_Maximum_APP_MO_KD_Fehler_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_KD_Fehler; SigMappingKey MO_KD_Fehler_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_KD_Fehler_SP0_SC0_u8_Tx,
							Com_stDFESEntry,
							S_Maximum_NET_MO_KD_Fehler_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_KD_Fehler((boolean) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_Motor_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

