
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
/* PDU name: Motor_05 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_Motor_05_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_Motor_05_TX)) {

		/***************************************************************************/
		/* SignalName  : Motor_05_CHK */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ENG05ChkSum >= S_Minimum_APP_Motor_05_CHK_SP0_SC0_u8_Tx)
						&& (Com_ENG05ChkSum
								<= S_Maximum_APP_Motor_05_CHK_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_Motor_05_CHK; SigMappingKey Motor_05_CHK_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_Motor_05_CHK_SP0_SC0_u8_Tx,
							Com_ENG05ChkSum,
							S_Maximum_NET_Motor_05_CHK_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_Motor_05_CHK((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : Motor_05_BZ */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ctENG05MsgCnt >= S_Minimum_APP_Motor_05_BZ_SP0_SC0_u8_Tx)
						&& (Com_ctENG05MsgCnt
								<= S_Maximum_APP_Motor_05_BZ_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_Motor_05_BZ; SigMappingKey Motor_05_BZ_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_Motor_05_BZ_SP0_SC0_u8_Tx,
							Com_ctENG05MsgCnt,
							S_Maximum_NET_Motor_05_BZ_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_Motor_05_BZ((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_EKlKomLeiRed */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((AirC_stCmprRedTrq
						>= S_Minimum_APP_MO_EKlKomLeiRed_SP0_SC0_u8_Tx)
						&& (AirC_stCmprRedTrq
								<= S_Maximum_APP_MO_EKlKomLeiRed_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_EKlKomLeiRed; SigMappingKey MO_EKlKomLeiRed_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_EKlKomLeiRed_SP0_SC0_u8_Tx,
							AirC_stCmprRedTrq,
							S_Maximum_NET_MO_EKlKomLeiRed_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_EKlKomLeiRed((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Freig_Reku */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((CoESS_stRcpt >= S_Minimum_APP_MO_Freig_Reku_SP0_SC0_u8_Tx)
						&& (CoESS_stRcpt
								<= S_Maximum_APP_MO_Freig_Reku_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Freig_Reku; SigMappingKey MO_Freig_Reku_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_Freig_Reku_SP0_SC0_u8_Tx,
							CoESS_stRcpt,
							S_Maximum_NET_MO_Freig_Reku_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Freig_Reku((uint8) l_ValueCalculated);

			}

		}
		/***************************************************************************/
		/* SignalName  : MO_Freig_Reku */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_Freig_Reku in Bit0 from TransmitApplicationPort CoESS_stRcpt*/
				/****************************************************************************/

				uint8 AppPortBits = Bfx_GetBits_u8u8u8_u8(CoESS_stRcpt, 0, 2);

				/* SignalConversions */

				if (

				(AppPortBits >= S_Minimum_APP_MO_Freig_Reku_SP1_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_Freig_Reku_SP1_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_Freig_Reku_SP1_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_MO_Freig_Reku_SP1_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Freig_Reku((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Klima_Eingr */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stAirCIntv >= S_Minimum_APP_MO_Klima_Eingr_SP0_SC0_u8_Tx)
						&& (Com_stAirCIntv
								<= S_Maximum_APP_MO_Klima_Eingr_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Klima_Eingr; SigMappingKey MO_Klima_Eingr_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_Klima_Eingr_SP0_SC0_u8_Tx,
							Com_stAirCIntv,
							S_Maximum_NET_MO_Klima_Eingr_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Klima_Eingr((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Status_Normalbetrieb_02 */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_Status_Normalbetrieb_02 in Bit0 from TransmitApplicationPort Com_stEng*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Com_stEng, 0);

				/* SignalConversions */

				if (

				(AppPortBits
						>= S_Minimum_APP_MO_Status_Normalbetrieb_02_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_Status_Normalbetrieb_02_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_Status_Normalbetrieb_02_SP0_SC0_u8_Tx,
									AppPortBits,
									S_Maximum_NET_MO_Status_Normalbetrieb_02_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Status_Normalbetrieb_02(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Schaltbeeinfl_Leistungsbegr */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_Schaltbeeinfl_Leistungsbegr in Bit0 from TransmitApplicationPort EngDem_stErr*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(EngDem_stErr, 0);

				/* SignalConversions */

				if (

				(AppPortBits
						>= S_Minimum_APP_MO_Schaltbeeinfl_Leistungsbegr_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_Schaltbeeinfl_Leistungsbegr_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_Schaltbeeinfl_Leistungsbegr_SP0_SC0_u8_Tx,
									AppPortBits,
									S_Maximum_NET_MO_Schaltbeeinfl_Leistungsbegr_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Schaltbeeinfl_Leistungsbegr(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Schaltbeeinfl_Partikelfilter */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_Schaltbeeinfl_Partikelfilter in Bit1 from TransmitApplicationPort Com_stTraOvrd*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Com_stTraOvrd, 1);

				/* SignalConversions */

				if (

				(AppPortBits
						>= S_Minimum_APP_MO_Schaltbeeinfl_Partikelfilter_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_Schaltbeeinfl_Partikelfilter_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_Schaltbeeinfl_Partikelfilter_SP0_SC0_u8_Tx,
									AppPortBits,
									S_Maximum_NET_MO_Schaltbeeinfl_Partikelfilter_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Schaltbeeinfl_Partikelfilter(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Prio_MIN_Wunschdrehzahl */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_Prio_MIN_Wunschdrehzahl in Bit0 from TransmitApplicationPort Com_stEGT*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Com_stEGT, 0);

				/* SignalConversions */

				if (

				((AppPortBits
						>= S_Minimum_APP_MO_Prio_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_Prio_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Prio_MIN_Wunschdrehzahl; SigMappingKey MO_Prio_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_Prio_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx,
									AppPortBits,
									S_Maximum_NET_MO_Prio_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Prio_MIN_Wunschdrehzahl(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Freig_Anlass */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((StSys_stStrtRlsFrm
						>= S_Minimum_APP_MO_Freig_Anlass_SP0_SC0_u8_Tx)
						&& (StSys_stStrtRlsFrm
								<= S_Maximum_APP_MO_Freig_Anlass_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Freig_Anlass; SigMappingKey MO_Freig_Anlass_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Freig_Anlass_SP0_SC0_u8_Tx,
							StSys_stStrtRlsFrm,
							S_Maximum_NET_MO_Freig_Anlass_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Freig_Anlass((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Aussp_Anlass */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((StSys_stStrtDisengaFrm
						>= S_Minimum_APP_MO_Aussp_Anlass_SP0_SC0_u8_Tx)
						&& (StSys_stStrtDisengaFrm
								<= S_Maximum_APP_MO_Aussp_Anlass_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Aussp_Anlass; SigMappingKey MO_Aussp_Anlass_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Aussp_Anlass_SP0_SC0_u8_Tx,
							StSys_stStrtDisengaFrm,
							S_Maximum_NET_MO_Aussp_Anlass_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Aussp_Anlass((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_MAX_Wunschdrehzahl */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_nEngDes
						>= S_Minimum_APP_MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx)
						&& (Com_nEngDes
								<= S_Maximum_APP_MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_MAX_Wunschdrehzahl; SigMappingKey MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_nEngDes,
							MO_MAX_Wunschdrehzahl_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_MAX_Wunschdrehzahl(
						(uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Prio_MAX_Wunschdrehzahl */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_Prio_MAX_Wunschdrehzahl in Bit3 from TransmitApplicationPort EngDem_stErr*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(EngDem_stErr, 3);

				/* SignalConversions */

				if (

				(AppPortBits
						>= S_Minimum_APP_MO_Prio_MAX_Wunschdrehzahl_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_Prio_MAX_Wunschdrehzahl_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_Prio_MAX_Wunschdrehzahl_SP0_SC0_u8_Tx,
									AppPortBits,
									S_Maximum_NET_MO_Prio_MAX_Wunschdrehzahl_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Prio_MAX_Wunschdrehzahl(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Luftpfad_aktiv */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stGbxIntvLeadActv
						>= S_Minimum_APP_MO_Luftpfad_aktiv_SP0_SC0_u8_Tx)
						&& (Com_stGbxIntvLeadActv
								<= S_Maximum_APP_MO_Luftpfad_aktiv_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Luftpfad_aktiv; SigMappingKey MO_Luftpfad_aktiv_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Luftpfad_aktiv_SP0_SC0_u8_Tx,
							Com_stGbxIntvLeadActv,
							S_Maximum_NET_MO_Luftpfad_aktiv_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Luftpfad_aktiv((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_v_Begrenz_Aktiv */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((VehMot_stPrpLLim
						>= S_Minimum_APP_MO_v_Begrenz_Aktiv_SP0_SC0_u8_Tx)
						&& (VehMot_stPrpLLim
								<= S_Maximum_APP_MO_v_Begrenz_Aktiv_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_v_Begrenz_Aktiv; SigMappingKey MO_v_Begrenz_Aktiv_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_v_Begrenz_Aktiv_SP0_SC0_u8_Tx,
							VehMot_stPrpLLim,
							S_Maximum_NET_MO_v_Begrenz_Aktiv_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_v_Begrenz_Aktiv((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_v_Begrenz_Aktivierbar */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((LLim_stMaxActvLvlECU
						>= S_Minimum_APP_MO_v_Begrenz_Aktivierbar_SP0_SC0_u8_Tx)
						&& (LLim_stMaxActvLvlECU
								<= S_Maximum_APP_MO_v_Begrenz_Aktivierbar_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_v_Begrenz_Aktivierbar; SigMappingKey MO_v_Begrenz_Aktivierbar_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_v_Begrenz_Aktivierbar_SP0_SC0_u8_Tx,
									LLim_stMaxActvLvlECU,
									S_Maximum_NET_MO_v_Begrenz_Aktivierbar_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_v_Begrenz_Aktivierbar(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Anf_KL75 */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((StrtCtl_stT75 >= S_Minimum_APP_MO_Anf_KL75_SP0_SC0_u8_Tx)
						&& (StrtCtl_stT75
								<= S_Maximum_APP_MO_Anf_KL75_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Anf_KL75; SigMappingKey MO_Anf_KL75_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_Anf_KL75_SP0_SC0_u8_Tx,
							StrtCtl_stT75,
							S_Maximum_NET_MO_Anf_KL75_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Anf_KL75((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Charisma_FahrPr */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((DrvPrgSwt_numCurrCAN
						>= S_Minimum_APP_MO_Charisma_FahrPr_SP0_SC0_u8_Tx)
						&& (DrvPrgSwt_numCurrCAN
								<= S_Maximum_APP_MO_Charisma_FahrPr_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Charisma_FahrPr; SigMappingKey MO_Charisma_FahrPr_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Charisma_FahrPr_SP0_SC0_u8_Tx,
							DrvPrgSwt_numCurrCAN,
							S_Maximum_NET_MO_Charisma_FahrPr_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Charisma_FahrPr((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Charisma_Status */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((DrvPrgSwt_st >= S_Minimum_APP_MO_Charisma_Status_SP0_SC0_u8_Tx)
						&& (DrvPrgSwt_st
								<= S_Maximum_APP_MO_Charisma_Status_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Charisma_Status; SigMappingKey MO_Charisma_Status_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Charisma_Status_SP0_SC0_u8_Tx,
							DrvPrgSwt_st,
							S_Maximum_NET_MO_Charisma_Status_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Charisma_Status((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Charisma_Umschaltung */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stDrvPrgSwtAvl
						>= S_Minimum_APP_MO_Charisma_Umschaltung_SP0_SC0_u8_Tx)
						&& (Com_stDrvPrgSwtAvl
								<= S_Maximum_APP_MO_Charisma_Umschaltung_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Charisma_Umschaltung; SigMappingKey MO_Charisma_Umschaltung_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_Charisma_Umschaltung_SP0_SC0_u8_Tx,
									Com_stDrvPrgSwtAvl,
									S_Maximum_NET_MO_Charisma_Umschaltung_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Charisma_Umschaltung(
						(uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Handshake_STH_Motor_05 */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((PspCtl_stFlPmpAct
						>= S_Minimum_APP_MO_Handshake_STH_Motor_05_SP0_SC0_u8_Tx)
						&& (PspCtl_stFlPmpAct
								<= S_Maximum_APP_MO_Handshake_STH_Motor_05_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Handshake_STH_Motor_05; SigMappingKey MO_Handshake_STH_Motor_05_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_Handshake_STH_Motor_05_SP0_SC0_u8_Tx,
									PspCtl_stFlPmpAct,
									S_Maximum_NET_MO_Handshake_STH_Motor_05_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Handshake_STH_Motor_05(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_MIN_Wunschdrehzahl */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_nEngMin
						>= S_Minimum_APP_MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx)
						&& (Com_nEngMin
								<= S_Maximum_APP_MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_MIN_Wunschdrehzahl; SigMappingKey MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_nEngMin,
							MO_MIN_Wunschdrehzahl_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_MIN_Wunschdrehzahl((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Drehzahlbeeinflussung */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_rNOvrd
						>= S_Minimum_APP_MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx)
						&& (Com_rNOvrd
								<= S_Maximum_APP_MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Drehzahlbeeinflussung; SigMappingKey MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_rNOvrd,
							MO_Drehzahlbeeinflussung_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Drehzahlbeeinflussung(
						(uint8) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_Motor_05_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

