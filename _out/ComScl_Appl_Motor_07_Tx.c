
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
/* PDU name: Motor_07 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_Motor_07_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_Motor_07_TX)) {

		/***************************************************************************/
		/* SignalName  : MO_QBit_Ansaugluft_Temp */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_QBit_Ansaugluft_Temp in Bit0 from TransmitApplicationPort Frm_False_cb*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Frm_False_cb, 0);

				/* SignalConversions */

				if (

				AppPortBits
						== S_Minimum_APP_MO_QBit_Ansaugluft_Temp_SP0_SC0_u8_Tx)

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_QBit_Ansaugluft_Temp_SP0_SC0_u8_Tx,
									AppPortBits,
									S_Maximum_NET_MO_QBit_Ansaugluft_Temp_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_QBit_Ansaugluft_Temp(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_QBit_Oel_Temp */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_QBit_Oel_Temp in Bit0 from TransmitApplicationPort Frm_False_cb*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Frm_False_cb, 0);

				/* SignalConversions */

				if (

				AppPortBits == S_Minimum_APP_MO_QBit_Oel_Temp_SP0_SC0_u8_Tx)

				{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_QBit_Oel_Temp_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_MO_QBit_Oel_Temp_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_QBit_Oel_Temp((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_QBit_Kuehlmittel_Temp */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stEngTQBit
						>= S_Minimum_APP_MO_QBit_Kuehlmittel_Temp_SP0_SC0_u8_Tx)
						&& (Com_stEngTQBit
								<= S_Maximum_APP_MO_QBit_Kuehlmittel_Temp_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_QBit_Kuehlmittel_Temp; SigMappingKey MO_QBit_Kuehlmittel_Temp_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_QBit_Kuehlmittel_Temp_SP0_SC0_u8_Tx,
									Com_stEngTQBit,
									S_Maximum_NET_MO_QBit_Kuehlmittel_Temp_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_QBit_Kuehlmittel_Temp(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Stellgliedtest_Soundaktuator */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_stSoundActr
						>= S_Minimum_APP_MO_Stellgliedtest_Soundaktuator_SP0_SC0_u8_Tx)
						&& (Com_stSoundActr
								<= S_Maximum_APP_MO_Stellgliedtest_Soundaktuator_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Stellgliedtest_Soundaktuator; SigMappingKey MO_Stellgliedtest_Soundaktuator_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_Stellgliedtest_Soundaktuator_SP0_SC0_u8_Tx,
									Com_stSoundActr,
									S_Maximum_NET_MO_Stellgliedtest_Soundaktuator_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Stellgliedtest_Soundaktuator(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_HYB_Fehler_HV_Netz */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_HYB_Fehler_HV_Netz in Bit5 from TransmitApplicationPort Com_stHEV*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(Com_stHEV, 5);

				/* SignalConversions */

				if (

				(AppPortBits
						>= S_Minimum_APP_MO_HYB_Fehler_HV_Netz_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_HYB_Fehler_HV_Netz_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_HYB_Fehler_HV_Netz_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_MO_HYB_Fehler_HV_Netz_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_HYB_Fehler_HV_Netz(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_aktives_Getriebeheizen */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((SwsVW_bVlvGbxClgPrs
						>= S_Minimum_APP_MO_aktives_Getriebeheizen_SP0_SC0_u8_Tx)
						&& (SwsVW_bVlvGbxClgPrs
								<= S_Maximum_APP_MO_aktives_Getriebeheizen_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_aktives_Getriebeheizen; SigMappingKey MO_aktives_Getriebeheizen_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_aktives_Getriebeheizen_SP0_SC0_u8_Tx,
									SwsVW_bVlvGbxClgPrs,
									S_Maximum_NET_MO_aktives_Getriebeheizen_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_aktives_Getriebeheizen(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Absperrventil_oeffnen */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((SwsVW_stVlvHeat
						>= S_Minimum_APP_MO_Absperrventil_oeffnen_SP0_SC0_u8_Tx)
						&& (SwsVW_stVlvHeat
								<= S_Maximum_APP_MO_Absperrventil_oeffnen_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Absperrventil_oeffnen; SigMappingKey MO_Absperrventil_oeffnen_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

							rba_ComScl_Bound(
									S_Minimum_NET_MO_Absperrventil_oeffnen_SP0_SC0_u8_Tx,
									SwsVW_stVlvHeat,
									S_Maximum_NET_MO_Absperrventil_oeffnen_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Absperrventil_oeffnen(
						(uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Ansaugluft_Temp */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Air_tCACDs >= S_Minimum_APP_MO_Ansaugluft_Temp_SP0_SC0_u8_Tx)
						&& (Air_tCACDs
								<= S_Maximum_APP_MO_Ansaugluft_Temp_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Ansaugluft_Temp; SigMappingKey MO_Ansaugluft_Temp_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Air_tCACDs,
							MO_Ansaugluft_Temp_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Ansaugluft_Temp((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Oel_Temp */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Oil_tPULS >= S_Minimum_APP_MO_Oel_Temp_SP0_SC0_u8_Tx)
						&& (Oil_tPULS <= S_Maximum_APP_MO_Oel_Temp_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Oel_Temp; SigMappingKey MO_Oel_Temp_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Oil_tPULS,
							MO_Oel_Temp_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Oel_Temp((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Kuehlmittel_Temp */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_tEngT >= S_Minimum_APP_MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx)
						&& (Com_tEngT
								<= S_Maximum_APP_MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Kuehlmittel_Temp; SigMappingKey MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_tEngT,
							MO_Kuehlmittel_Temp_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Kuehlmittel_Temp((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Hoeheninfo */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((EnvP_p >= S_Minimum_APP_MO_Hoeheninfo_SP0_SC0_u8_Tx)
						&& (EnvP_p <= S_Maximum_APP_MO_Hoeheninfo_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Hoeheninfo; SigMappingKey MO_Hoeheninfo_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(EnvP_p,
							MO_Hoeheninfo_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Hoeheninfo((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Kennfeldk */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((FanCtl_stOk >= S_Minimum_APP_MO_Kennfeldk_SP0_SC0_u8_Tx)
						&& (FanCtl_stOk
								<= S_Maximum_APP_MO_Kennfeldk_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Kennfeldk; SigMappingKey MO_Kennfeldk_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_Kennfeldk_SP0_SC0_u8_Tx,
							FanCtl_stOk,
							S_Maximum_NET_MO_Kennfeldk_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Kennfeldk((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Versionsinfo */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_dCANVer >= S_Minimum_APP_MO_Versionsinfo_SP0_SC0_u8_Tx)
						&& (Com_dCANVer
								<= S_Maximum_APP_MO_Versionsinfo_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Versionsinfo; SigMappingKey MO_Versionsinfo_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Versionsinfo_SP0_SC0_u8_Tx,
							Com_dCANVer,
							S_Maximum_NET_MO_Versionsinfo_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Versionsinfo((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Getriebe_kuehlen */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((SwsVW_bVlvGbxClg
						>= S_Minimum_APP_MO_Getriebe_kuehlen_SP0_SC0_u8_Tx)
						&& (SwsVW_bVlvGbxClg
								<= S_Maximum_APP_MO_Getriebe_kuehlen_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Getriebe_kuehlen; SigMappingKey MO_Getriebe_kuehlen_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Getriebe_kuehlen_SP0_SC0_u8_Tx,
							SwsVW_bVlvGbxClg,
							S_Maximum_NET_MO_Getriebe_kuehlen_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Getriebe_kuehlen((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Mom_Traegheit_02 */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((PhyMod_moiEng
						>= S_Minimum_APP_MO_Mom_Traegheit_02_SP0_SC0_u8_Tx)
						&& (PhyMod_moiEng
								<= S_Maximum_APP_MO_Mom_Traegheit_02_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Mom_Traegheit_02; SigMappingKey MO_Mom_Traegheit_02_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Mom_Traegheit_02_SP0_SC0_u8_Tx,
							PhyMod_moiEng,
							S_Maximum_NET_MO_Mom_Traegheit_02_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Mom_Traegheit_02((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Heizungspumpenansteuerung */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((SwsVW_rWaPmpHeat
						>= S_Minimum_APP_MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx)
						&& (SwsVW_rWaPmpHeat
								<= S_Maximum_APP_MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Heizungspumpenansteuerung; SigMappingKey MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(SwsVW_rWaPmpHeat,
							MO_Heizungspumpenansteuerung_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Heizungspumpenansteuerung(
						(uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_SpannungsAnf */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal MO_SpannungsAnf in Bit2 from TransmitApplicationPort CoESS_stRcpt*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(CoESS_stRcpt, 2);

				/* SignalConversions */

				if (

				(AppPortBits >= S_Minimum_APP_MO_SpannungsAnf_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_MO_SpannungsAnf_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_SpannungsAnf_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_MO_SpannungsAnf_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_SpannungsAnf((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Nachlaufzeit_Heizungspumpe */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_tiHtgPmpPostDrv
						>= S_Minimum_APP_MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx)
						&& (Com_tiHtgPmpPostDrv
								<= S_Maximum_APP_MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Nachlaufzeit_Heizungspumpe; SigMappingKey MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_tiHtgPmpPostDrv,
							MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Nachlaufzeit_Heizungspumpe(
						(uint8) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_Motor_07_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

