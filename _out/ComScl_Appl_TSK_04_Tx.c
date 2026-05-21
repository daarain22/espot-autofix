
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
/* PDU name: TSK_04 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_TSK_04_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_TSK_04_TX)) {

		/***************************************************************************/
		/* SignalName  : TSK_04_CHK */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_TSK04ChkSum >= S_Minimum_APP_TSK_04_CHK_SP0_SC0_u8_Tx)
						&& (Com_TSK04ChkSum
								<= S_Maximum_APP_TSK_04_CHK_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_04_CHK; SigMappingKey TSK_04_CHK_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_TSK_04_CHK_SP0_SC0_u8_Tx,
							Com_TSK04ChkSum,
							S_Maximum_NET_TSK_04_CHK_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_04_CHK((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_04_BZ */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ctTSK04MsgCnt >= S_Minimum_APP_TSK_04_BZ_SP0_SC0_u8_Tx)
						&& (Com_ctTSK04MsgCnt
								<= S_Maximum_APP_TSK_04_BZ_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_04_BZ; SigMappingKey TSK_04_BZ_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_TSK_04_BZ_SP0_SC0_u8_Tx,
							Com_ctTSK04MsgCnt,
							S_Maximum_NET_TSK_04_BZ_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_04_BZ((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_zul_Regelabw */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_aTolNgv >= S_Minimum_APP_TSK_zul_Regelabw_SP0_SC0_u8_Tx)
						&& (ACCI_aTolNgv
								<= S_Maximum_APP_TSK_zul_Regelabw_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_zul_Regelabw; SigMappingKey TSK_zul_Regelabw_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(ACCI_aTolNgv,
							TSK_zul_Regelabw_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_zul_Regelabw((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_ax_Getriebe */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_aGbxSet >= S_Minimum_APP_TSK_ax_Getriebe_SP0_SC0_u16_Tx)
						&& (ACCI_aGbxSet
								<= S_Maximum_APP_TSK_ax_Getriebe_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_ax_Getriebe; SigMappingKey TSK_ax_Getriebe_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(ACCI_aGbxSet,
							TSK_ax_Getriebe_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_ax_Getriebe((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Wunsch_Uebersetz */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_rTrqDrgDes
						>= S_Minimum_APP_TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx)
						&& (ACCI_rTrqDrgDes
								<= S_Maximum_APP_TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Wunsch_Uebersetz; SigMappingKey TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(ACCI_rTrqDrgDes,
							TSK_Wunsch_Uebersetz_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Wunsch_Uebersetz((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Freig_WU */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stRatTrqDrgDes >= S_Minimum_APP_TSK_Freig_WU_SP0_SC0_u8_Tx)
						&& (Com_stRatTrqDrgDes
								<= S_Maximum_APP_TSK_Freig_WU_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Freig_WU; SigMappingKey TSK_Freig_WU_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_TSK_Freig_WU_SP0_SC0_u8_Tx,
							Com_stRatTrqDrgDes,
							S_Maximum_NET_TSK_Freig_WU_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Freig_WU((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Limiter_aktiv */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((LLim_stReqCAN >= S_Minimum_APP_TSK_Limiter_aktiv_SP0_SC0_u8_Tx)
						&& (LLim_stReqCAN
								<= S_Maximum_APP_TSK_Limiter_aktiv_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Limiter_aktiv; SigMappingKey TSK_Limiter_aktiv_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_TSK_Limiter_aktiv_SP0_SC0_u8_Tx,
							LLim_stReqCAN,
							S_Maximum_NET_TSK_Limiter_aktiv_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Limiter_aktiv((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Status_GRA_ACC_02 */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_stCrCtl
						>= S_Minimum_APP_TSK_Status_GRA_ACC_02_SP0_SC0_u8_Tx)
						&& (ACCI_stCrCtl
								<= S_Maximum_APP_TSK_Status_GRA_ACC_02_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Status_GRA_ACC_02; SigMappingKey TSK_Status_GRA_ACC_02_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_TSK_Status_GRA_ACC_02_SP0_SC0_u8_Tx,
							ACCI_stCrCtl,
							S_Maximum_NET_TSK_Status_GRA_ACC_02_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Status_GRA_ACC_02((uint8) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_TSK_04_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

