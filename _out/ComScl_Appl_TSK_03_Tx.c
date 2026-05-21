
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
/* PDU name: TSK_03 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_TSK_03_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_TSK_03_TX)) {

		/***************************************************************************/
		/* SignalName  : TSK_03_CHK */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_TSK03ChkSum >= S_Minimum_APP_TSK_03_CHK_SP0_SC0_u8_Tx)
						&& (Com_TSK03ChkSum
								<= S_Maximum_APP_TSK_03_CHK_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_03_CHK; SigMappingKey TSK_03_CHK_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_TSK_03_CHK_SP0_SC0_u8_Tx,
							Com_TSK03ChkSum,
							S_Maximum_NET_TSK_03_CHK_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_03_CHK((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_03_BZ */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ctTSK03MsgCnt >= S_Minimum_APP_TSK_03_BZ_SP0_SC0_u8_Tx)
						&& (Com_ctTSK03MsgCnt
								<= S_Maximum_APP_TSK_03_BZ_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_03_BZ; SigMappingKey TSK_03_BZ_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_TSK_03_BZ_SP0_SC0_u8_Tx,
							Com_ctTSK03MsgCnt,
							S_Maximum_NET_TSK_03_BZ_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_03_BZ((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : FAS_Wunschgeschw */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((CrCtl_vDesDspl
						>= S_Minimum_APP_FAS_Wunschgeschw_SP0_SC0_u16_Tx)
						&& (CrCtl_vDesDspl
								<= S_Maximum_APP_FAS_Wunschgeschw_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_FAS_Wunschgeschw; SigMappingKey FAS_Wunschgeschw_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(CrCtl_vDesDspl,
							FAS_Wunschgeschw_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_FAS_Wunschgeschw((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : FAS_Status_Prim_Anz */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((CrCtl_numSymbol
						>= S_Minimum_APP_FAS_Status_Prim_Anz_SP0_SC0_u8_Tx)
						&& (CrCtl_numSymbol
								<= S_Maximum_APP_FAS_Status_Prim_Anz_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_FAS_Status_Prim_Anz; SigMappingKey FAS_Status_Prim_Anz_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_FAS_Status_Prim_Anz_SP0_SC0_u8_Tx,
							CrCtl_numSymbol,
							S_Maximum_NET_FAS_Status_Prim_Anz_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_FAS_Status_Prim_Anz((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : FAS_Texte_Primaeranz */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((CrCtl_numTxt
						>= S_Minimum_APP_FAS_Texte_Primaeranz_SP0_SC0_u8_Tx)
						&& (CrCtl_numTxt
								<= S_Maximum_APP_FAS_Texte_Primaeranz_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_FAS_Texte_Primaeranz; SigMappingKey FAS_Texte_Primaeranz_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_FAS_Texte_Primaeranz_SP0_SC0_u8_Tx,
							CrCtl_numTxt,
							S_Maximum_NET_FAS_Texte_Primaeranz_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_FAS_Texte_Primaeranz((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : FAS_Status_Anzeige */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((CrCtl_stDspl >= S_Minimum_APP_FAS_Status_Anzeige_SP0_SC0_u8_Tx)
						&& (CrCtl_stDspl
								<= S_Maximum_APP_FAS_Status_Anzeige_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_FAS_Status_Anzeige; SigMappingKey FAS_Status_Anzeige_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_FAS_Status_Anzeige_SP0_SC0_u8_Tx,
							CrCtl_stDspl,
							S_Maximum_NET_FAS_Status_Anzeige_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_FAS_Status_Anzeige((uint8) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_TSK_03_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

