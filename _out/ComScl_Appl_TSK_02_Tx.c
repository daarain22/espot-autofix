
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
/* PDU name: TSK_02 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_TSK_02_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_TSK_02_TX)) {

		/***************************************************************************/
		/* SignalName  : TSK_02_CHK */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_TSK02ChkSum >= S_Minimum_APP_TSK_02_CHK_SP0_SC0_u8_Tx)
						&& (Com_TSK02ChkSum
								<= S_Maximum_APP_TSK_02_CHK_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_02_CHK; SigMappingKey TSK_02_CHK_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_TSK_02_CHK_SP0_SC0_u8_Tx,
							Com_TSK02ChkSum,
							S_Maximum_NET_TSK_02_CHK_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_02_CHK((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_02_BZ */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ctTSK02MsgCnt >= S_Minimum_APP_TSK_02_BZ_SP0_SC0_u8_Tx)
						&& (Com_ctTSK02MsgCnt
								<= S_Maximum_APP_TSK_02_BZ_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_02_BZ; SigMappingKey TSK_02_BZ_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_TSK_02_BZ_SP0_SC0_u8_Tx,
							Com_ctTSK02MsgCnt,
							S_Maximum_NET_TSK_02_BZ_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_02_BZ((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Anhalten */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_bACCStp >= S_Minimum_APP_TSK_Anhalten_SP0_SC0_u8_Tx)
						&& (ACCI_bACCStp
								<= S_Maximum_APP_TSK_Anhalten_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Anhalten; SigMappingKey TSK_Anhalten_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_TSK_Anhalten_SP0_SC0_u8_Tx,
							ACCI_bACCStp,
							S_Maximum_NET_TSK_Anhalten_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Anhalten((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Status_GRA_ACC_01 */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_stCrCtl
						>= S_Minimum_APP_TSK_Status_GRA_ACC_01_SP0_SC0_u8_Tx)
						&& (ACCI_stCrCtl
								<= S_Maximum_APP_TSK_Status_GRA_ACC_01_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Status_GRA_ACC_01; SigMappingKey TSK_Status_GRA_ACC_01_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_TSK_Status_GRA_ACC_01_SP0_SC0_u8_Tx,
							ACCI_stCrCtl,
							S_Maximum_NET_TSK_Status_GRA_ACC_01_SP0_SC0_u8_Tx);

				}

				else

				if (

				((ACCI_stCrCtl
						>= S_Minimum_APP_TSK_Status_GRA_ACC_01_SP0_SC1_u8_Tx)
						&& (ACCI_stCrCtl
								<= S_Maximum_APP_TSK_Status_GRA_ACC_01_SP0_SC1_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Status_GRA_ACC_02; SigMappingKey TSK_Status_GRA_ACC_01_SP0_SC1_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_TSK_Status_GRA_ACC_01_SP0_SC1_u8_Tx,
							ACCI_stCrCtl,
							S_Maximum_NET_TSK_Status_GRA_ACC_01_SP0_SC1_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Status_GRA_ACC_01((uint8) l_ValueCalculated);

			}

		}
		/***************************************************************************/
		/* SignalName  : TSK_Status_GRA_ACC_01 */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_stCrCtl
						>= S_Minimum_APP_TSK_Status_GRA_ACC_01_SP1_SC0_u8_Tx)
						&& (ACCI_stCrCtl
								<= S_Maximum_APP_TSK_Status_GRA_ACC_01_SP1_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Status_GRA_ACC_01; SigMappingKey TSK_Status_GRA_ACC_01_SP1_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_TSK_Status_GRA_ACC_01_SP1_SC0_u8_Tx,
							ACCI_stCrCtl,
							S_Maximum_NET_TSK_Status_GRA_ACC_01_SP1_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Status_GRA_ACC_01((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Fahrzeugmasse */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_mVehHi >= S_Minimum_APP_TSK_Fahrzeugmasse_SP0_SC0_u8_Tx)
						&& (ACCI_mVehHi
								<= S_Maximum_APP_TSK_Fahrzeugmasse_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Fahrzeugmasse; SigMappingKey TSK_Fahrzeugmasse_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(ACCI_mVehHi,
							TSK_Fahrzeugmasse_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Fahrzeugmasse((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_QBit_Fahrzeugmasse */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_stMVeh
						>= S_Minimum_APP_TSK_QBit_Fahrzeugmasse_SP0_SC0_u8_Tx)
						&& (ACCI_stMVeh
								<= S_Maximum_APP_TSK_QBit_Fahrzeugmasse_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_QBit_Fahrzeugmasse; SigMappingKey TSK_QBit_Fahrzeugmasse_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_TSK_QBit_Fahrzeugmasse_SP0_SC0_u8_Tx,
							ACCI_stMVeh,
							S_Maximum_NET_TSK_QBit_Fahrzeugmasse_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_QBit_Fahrzeugmasse(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Radbremsmom */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((MoF_trqBrkAbs >= S_Minimum_APP_TSK_Radbremsmom_SP0_SC0_u16_Tx)
						&& (MoF_trqBrkAbs
								<= S_Maximum_APP_TSK_Radbremsmom_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Radbremsmom; SigMappingKey TSK_Radbremsmom_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(MoF_trqBrkAbs,
							TSK_Radbremsmom_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Radbremsmom((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Standby_Anf_ESP */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal TSK_Standby_Anf_ESP in Bit0 from TransmitApplicationPort MoF_stDemEnBrkDemRls*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(MoF_stDemEnBrkDemRls,
						0);

				/* SignalConversions */

				if (

				(AppPortBits >= S_Minimum_APP_TSK_Standby_Anf_ESP_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_TSK_Standby_Anf_ESP_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_TSK_Standby_Anf_ESP_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_TSK_Standby_Anf_ESP_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Standby_Anf_ESP((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Codierung_ACC */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_bCorCodTSK
						>= S_Minimum_APP_TSK_Codierung_ACC_SP0_SC0_u8_Tx)
						&& (ACCI_bCorCodTSK
								<= S_Maximum_APP_TSK_Codierung_ACC_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Codierung_ACC; SigMappingKey TSK_Codierung_ACC_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_TSK_Codierung_ACC_SP0_SC0_u8_Tx,
							ACCI_bCorCodTSK,
							S_Maximum_NET_TSK_Codierung_ACC_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Codierung_ACC((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Zwangszusch_ESP */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_stActESP
						>= S_Minimum_APP_TSK_Zwangszusch_ESP_SP0_SC0_u8_Tx)
						&& (ACCI_stActESP
								<= S_Maximum_APP_TSK_Zwangszusch_ESP_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Zwangszusch_ESP; SigMappingKey TSK_Zwangszusch_ESP_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_TSK_Zwangszusch_ESP_SP0_SC0_u8_Tx,
							ACCI_stActESP,
							S_Maximum_NET_TSK_Zwangszusch_ESP_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Zwangszusch_ESP((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Freig_Verzoeg_Anf */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/****************************************************************************/
				/* Get TransmitNetworkSignal TSK_Freig_Verzoeg_Anf in Bit1 from TransmitApplicationPort MoF_stDemEnBrkDemRls*/
				/****************************************************************************/

				boolean AppPortBits = Bfx_GetBit_u8u8_u8(MoF_stDemEnBrkDemRls,
						1);

				/* SignalConversions */

				if (

				(AppPortBits
						>= S_Minimum_APP_TSK_Freig_Verzoeg_Anf_SP0_SC0_u8_Tx)
						&& (AppPortBits
								<= S_Maximum_APP_TSK_Freig_Verzoeg_Anf_SP0_SC0_u8_Tx))

						{

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_TSK_Freig_Verzoeg_Anf_SP0_SC0_u8_Tx,
							AppPortBits,
							S_Maximum_NET_TSK_Freig_Verzoeg_Anf_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Freig_Verzoeg_Anf(
						(boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : TSK_Verzoeg_Anf */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((ACCI_aSetBrkDem >= S_Minimum_APP_TSK_Verzoeg_Anf_SP0_SC0_u8_Tx)
						&& (ACCI_aSetBrkDem
								<= S_Maximum_APP_TSK_Verzoeg_Anf_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_TSK_Verzoeg_Anf; SigMappingKey TSK_Verzoeg_Anf_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(ACCI_aSetBrkDem,
							TSK_Verzoeg_Anf_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_TSK_Verzoeg_Anf((uint8) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_TSK_02_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

