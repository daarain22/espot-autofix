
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
/* PDU name: Motor_03 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_Motor_03_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_Motor_03_TX)) {

		/***************************************************************************/
		/* SignalName  : Motor_03_CHK */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ENG03ChkSum >= S_Minimum_APP_Motor_03_CHK_SP0_SC0_u8_Tx)
						&& (Com_ENG03ChkSum
								<= S_Maximum_APP_Motor_03_CHK_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_Motor_03_CHK; SigMappingKey Motor_03_CHK_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_Motor_03_CHK_SP0_SC0_u8_Tx,
							Com_ENG03ChkSum,
							S_Maximum_NET_Motor_03_CHK_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_Motor_03_CHK((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : Motor_03_BZ */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ctENG03MsgCnt >= S_Minimum_APP_Motor_03_BZ_SP0_SC0_u8_Tx)
						&& (Com_ctENG03MsgCnt
								<= S_Maximum_APP_Motor_03_BZ_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_Motor_03_BZ; SigMappingKey Motor_03_BZ_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_Motor_03_BZ_SP0_SC0_u8_Tx,
							Com_ctENG03MsgCnt,
							S_Maximum_NET_Motor_03_BZ_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_Motor_03_BZ((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_QBit_Fahrpedalwerte_01 */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_QBit_Fahrpedalwerte_01 in Bit0 from TransmitApplicationPort Frm_False_cb*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Frm_False_cb, 0);

				/* SignalConversions */

				if (

				AppPortBits
						== S_Minimum_APP_MO_QBit_Fahrpedalwerte_01_SP0_SC0_u8_Tx)

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_QBit_Fahrpedalwerte_01_SP0_SC0_u8_Tx,
									AppPortBits,
									S_Maximum_NET_MO_QBit_Fahrpedalwerte_01_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_QBit_Fahrpedalwerte_01(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_QBit_Motormomente */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_QBit_Motormomente in Bit0 from TransmitApplicationPort Com_stTRQ*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Com_stTRQ, 0);

				/* SignalConversions */

				if (

				(AppPortBits >= S_Minimum_APP_MO_QBit_Motormomente_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_QBit_Motormomente_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_QBit_Motormomente_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_MO_QBit_Motormomente_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_QBit_Motormomente(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_QBit_Fahrer_bremst */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_QBit_Fahrer_bremst in Bit2 from TransmitApplicationPort Brk_stExt*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Brk_stExt, 2);

				/* SignalConversions */

				if (

				(AppPortBits
						>= S_Minimum_APP_MO_QBit_Fahrer_bremst_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_QBit_Fahrer_bremst_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_QBit_Fahrer_bremst_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_MO_QBit_Fahrer_bremst_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_QBit_Fahrer_bremst(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_QBit_Drehzahl_01 */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_QBit_Drehzahl_01 in Bit0 from TransmitApplicationPort Frm_False_cb*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Frm_False_cb, 0);

				/* SignalConversions */

				if (

				AppPortBits == S_Minimum_APP_MO_QBit_Drehzahl_01_SP0_SC0_u8_Tx)

				{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_QBit_Drehzahl_01_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_MO_QBit_Drehzahl_01_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_QBit_Drehzahl_01((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Drehzahl_01 */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Epm_nEng >= S_Minimum_APP_MO_Drehzahl_01_SP0_SC0_u16_Tx)
						&& (Epm_nEng
								<= S_Maximum_APP_MO_Drehzahl_01_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Drehzahl_01; SigMappingKey MO_Drehzahl_01_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Epm_nEng,
							MO_Drehzahl_01_SP0_SC0_u16, APP, NET)

							;

				}

				else

				if (

				((Epm_nEng >= S_Minimum_APP_MO_Drehzahl_01_SP0_SC1_u16_Tx)
						&& (Epm_nEng
								<= S_Maximum_APP_MO_Drehzahl_01_SP0_SC1_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Drehzahl_02; SigMappingKey MO_Drehzahl_01_SP0_SC1_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Epm_nEng,
							MO_Drehzahl_01_SP0_SC1_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Drehzahl_01((uint16) l_ValueCalculated);

			}

		}
		/***************************************************************************/
		/* SignalName  : MO_Drehzahl_01 */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Epm_nEng >= S_Minimum_APP_MO_Drehzahl_01_SP1_SC0_u16_Tx)
						&& (Epm_nEng
								<= S_Maximum_APP_MO_Drehzahl_01_SP1_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Drehzahl_01; SigMappingKey MO_Drehzahl_01_SP1_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Epm_nEng,
							MO_Drehzahl_01_SP1_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Drehzahl_01((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Moment_im_Leerlauf */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stAPPLowIdl
						>= S_Minimum_APP_MO_Moment_im_Leerlauf_SP0_SC0_u8_Tx)
						&& (Com_stAPPLowIdl
								<= S_Maximum_APP_MO_Moment_im_Leerlauf_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Moment_im_Leerlauf; SigMappingKey MO_Moment_im_Leerlauf_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Moment_im_Leerlauf_SP0_SC0_u8_Tx,
							Com_stAPPLowIdl,
							S_Maximum_NET_MO_Moment_im_Leerlauf_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Moment_im_Leerlauf(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Interlock */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stIntrLck >= S_Minimum_APP_MO_Interlock_SP0_SC0_u8_Tx)
						&& (Com_stIntrLck
								<= S_Maximum_APP_MO_Interlock_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Interlock; SigMappingKey MO_Interlock_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_Interlock_SP0_SC0_u8_Tx,
							Com_stIntrLck,
							S_Maximum_NET_MO_Interlock_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Interlock((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_BLS */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_BLS in Bit0 from TransmitApplicationPort Brk_stExt*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Brk_stExt, 0);

				/* SignalConversions */

				if (

				(AppPortBits >= S_Minimum_APP_MO_BLS_SP0_SC0_u8_Tx)
						&& (AppPortBits <= S_Maximum_APP_MO_BLS_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_BLS_SP0_SC0_u8_Tx,
							AppPortBits, S_Maximum_NET_MO_BLS_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_BLS((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Fahrer_bremst */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_Fahrer_bremst in Bit1 from TransmitApplicationPort Brk_stExt*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Brk_stExt, 1);

				/* SignalConversions */

				if (

				(AppPortBits >= S_Minimum_APP_MO_Fahrer_bremst_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_Fahrer_bremst_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Fahrer_bremst_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_MO_Fahrer_bremst_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Fahrer_bremst((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Konsistenz_Bremsped */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_Konsistenz_Bremsped in Bit3 from TransmitApplicationPort Brk_stExt*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Brk_stExt, 3);

				/* SignalConversions */

				if (

				(AppPortBits
						>= S_Minimum_APP_MO_Konsistenz_Bremsped_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_Konsistenz_Bremsped_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Konsistenz_Bremsped_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_MO_Konsistenz_Bremsped_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Konsistenz_Bremsped(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Kuppl_schalter */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stClthOut >= S_Minimum_APP_MO_Kuppl_schalter_SP0_SC0_u8_Tx)
						&& (Com_stClthOut
								<= S_Maximum_APP_MO_Kuppl_schalter_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Kuppl_schalter; SigMappingKey MO_Kuppl_schalter_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Kuppl_schalter_SP0_SC0_u8_Tx,
							Com_stClthOut,
							S_Maximum_NET_MO_Kuppl_schalter_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Kuppl_schalter((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Timeout_ESP */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stBrkTOut >= S_Minimum_APP_MO_Timeout_ESP_SP0_SC0_u8_Tx)
						&& (Com_stBrkTOut
								<= S_Maximum_APP_MO_Timeout_ESP_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Timeout_ESP; SigMappingKey MO_Timeout_ESP_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_Timeout_ESP_SP0_SC0_u8_Tx,
							Com_stBrkTOut,
							S_Maximum_NET_MO_Timeout_ESP_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Timeout_ESP((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Motor_laeuft */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_Motor_laeuft in Bit1 from TransmitApplicationPort Com_stEng*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Com_stEng, 1);

				/* SignalConversions */

				if (

				(AppPortBits >= S_Minimum_APP_MO_Motor_laeuft_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_Motor_laeuft_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Motor_laeuft_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_MO_Motor_laeuft_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Motor_laeuft((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Solldrehz_Leerlauf */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((HLSDem_nSetPLo
						>= S_Minimum_APP_MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx)
						&& (HLSDem_nSetPLo
								<= S_Maximum_APP_MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Solldrehz_Leerlauf; SigMappingKey MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(HLSDem_nSetPLo,
							MO_Solldrehz_Leerlauf_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Solldrehz_Leerlauf((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Fahrpedalrohwert_01 */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((APP_rUnFlt
						>= S_Minimum_APP_MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx)
						&& (APP_rUnFlt
								<= S_Maximum_APP_MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Fahrpedalrohwert_01; SigMappingKey MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(APP_rUnFlt,
							MO_Fahrpedalrohwert_01_SP0_SC0_u8, APP, NET)

							;

				}

				else

				if (

				((APP_rUnFlt
						>= S_Minimum_APP_MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx)
						&& (APP_rUnFlt
								<= S_Maximum_APP_MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Fahrpedalrohwert_02; SigMappingKey MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(APP_rUnFlt,
							MO_Fahrpedalrohwert_01_SP0_SC1_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Fahrpedalrohwert_01(
						(uint8) l_ValueCalculated);

			}

		}
		/***************************************************************************/
		/* SignalName  : MO_Fahrpedalrohwert_01 */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((APP_rUnFlt
						>= S_Minimum_APP_MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx)
						&& (APP_rUnFlt
								<= S_Maximum_APP_MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Fahrpedalrohwert_01; SigMappingKey MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(APP_rUnFlt,
							MO_Fahrpedalrohwert_01_SP1_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Fahrpedalrohwert_01(
						(uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_erste_Ungenauschwelle */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_erste_Ungenauschwelle in Bit1 from TransmitApplicationPort Com_stTRQ*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Com_stTRQ, 1);

				/* SignalConversions */

				if (

				(AppPortBits
						>= S_Minimum_APP_MO_erste_Ungenauschwelle_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_erste_Ungenauschwelle_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_erste_Ungenauschwelle_SP0_SC0_u8_Tx,
									AppPortBits,
									S_Maximum_NET_MO_erste_Ungenauschwelle_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_erste_Ungenauschwelle(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_QBit_Stressfaktor */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_QBit_Stressfaktor in Bit0 from TransmitApplicationPort Frm_True_cb*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Frm_True_cb, 0);

				/* SignalConversions */

				if (

				AppPortBits == S_Minimum_APP_MO_QBit_Stressfaktor_SP0_SC0_u8_Tx)

				{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_QBit_Stressfaktor_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_MO_QBit_Stressfaktor_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_QBit_Stressfaktor(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Stressfaktor */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				(Frm_0x00 == S_Minimum_APP_MO_Stressfaktor_SP0_SC0_u8_Tx)

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Stressfaktor; SigMappingKey MO_Stressfaktor_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Frm_0x00,
							MO_Stressfaktor_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Stressfaktor((uint8) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_Motor_03_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

