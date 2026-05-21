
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
/* PDU name: Motor_Code_01 */
/******************************************************************************/
void rba_ComScl_Scl_Tx_Motor_Code_01_V(void) {
	if (Com_IsTxScheduled (ComConf_ComIPdu_Motor_Code_01_TX)) {

		/***************************************************************************/
		/* SignalName  : Motor_Code_01_CHK */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ENGCOD01ChkSum
						>= S_Minimum_APP_Motor_Code_01_CHK_SP0_SC0_u8_Tx)
						&& (Com_ENGCOD01ChkSum
								<= S_Maximum_APP_Motor_Code_01_CHK_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_Motor_Code_01_CHK; SigMappingKey Motor_Code_01_CHK_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_Motor_Code_01_CHK_SP0_SC0_u8_Tx,
							Com_ENGCOD01ChkSum,
							S_Maximum_NET_Motor_Code_01_CHK_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_Motor_Code_01_CHK((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : Motor_Code_01_BZ */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_ctENGCOD01MsgCnt
						>= S_Minimum_APP_Motor_Code_01_BZ_SP0_SC0_u8_Tx)
						&& (Com_ctENGCOD01MsgCnt
								<= S_Maximum_APP_Motor_Code_01_BZ_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_Motor_Code_01_BZ; SigMappingKey Motor_Code_01_BZ_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_Motor_Code_01_BZ_SP0_SC0_u8_Tx,
							Com_ctENGCOD01MsgCnt,
							S_Maximum_NET_Motor_Code_01_BZ_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_Motor_Code_01_BZ((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Faktor_Momente */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_facTrq >= S_Minimum_APP_MO_Faktor_Momente_SP0_SC0_u8_Tx)
						&& (Com_facTrq
								<= S_Maximum_APP_MO_Faktor_Momente_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Faktor_Momente; SigMappingKey MO_Faktor_Momente_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Faktor_Momente_SP0_SC0_u8_Tx,
							Com_facTrq,
							S_Maximum_NET_MO_Faktor_Momente_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Faktor_Momente((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Hybridfahrzeug */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_dHEVTyp >= S_Minimum_APP_MO_Hybridfahrzeug_SP0_SC0_u8_Tx)
						&& (Com_dHEVTyp
								<= S_Maximum_APP_MO_Hybridfahrzeug_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Hybridfahrzeug; SigMappingKey MO_Hybridfahrzeug_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Hybridfahrzeug_SP0_SC0_u8_Tx,
							Com_dHEVTyp,
							S_Maximum_NET_MO_Hybridfahrzeug_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Hybridfahrzeug((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Code */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_dEngCod >= S_Minimum_APP_MO_Code_SP0_SC0_u8_Tx)
						&& (Com_dEngCod <= S_Maximum_APP_MO_Code_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Code; SigMappingKey MO_Code_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_Code_SP0_SC0_u8_Tx,
							Com_dEngCod, S_Maximum_NET_MO_Code_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Code((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Getriebe_Code */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_dGbxCod >= S_Minimum_APP_MO_Getriebe_Code_SP0_SC0_u8_Tx)
						&& (Com_dGbxCod
								<= S_Maximum_APP_MO_Getriebe_Code_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Getriebe_Code; SigMappingKey MO_Getriebe_Code_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Getriebe_Code_SP0_SC0_u8_Tx,
							Com_dGbxCod,
							S_Maximum_NET_MO_Getriebe_Code_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Getriebe_Code((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Anzahl_Zyl */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_numCyl >= S_Minimum_APP_MO_Anzahl_Zyl_SP0_SC0_u8_Tx)
						&& (Com_numCyl
								<= S_Maximum_APP_MO_Anzahl_Zyl_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Anzahl_Zyl; SigMappingKey MO_Anzahl_Zyl_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_Anzahl_Zyl_SP0_SC0_u8_Tx,
							Com_numCyl,
							S_Maximum_NET_MO_Anzahl_Zyl_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Anzahl_Zyl((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Kraftstoffart */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_dEngTyp >= S_Minimum_APP_MO_Kraftstoffart_SP0_SC0_u8_Tx)
						&& (Com_dEngTyp
								<= S_Maximum_APP_MO_Kraftstoffart_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Kraftstoffart; SigMappingKey MO_Kraftstoffart_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Kraftstoffart_SP0_SC0_u8_Tx,
							Com_dEngTyp,
							S_Maximum_NET_MO_Kraftstoffart_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Kraftstoffart((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Hubraum */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_volCubCap >= S_Minimum_APP_MO_Hubraum_SP0_SC0_u8_Tx)
						&& (Com_volCubCap
								<= S_Maximum_APP_MO_Hubraum_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Hubraum; SigMappingKey MO_Hubraum_SP0_SC0_u8_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_volCubCap,
							MO_Hubraum_SP0_SC0_u8, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Hubraum((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Ansaugsystem */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_dAirIndSys >= S_Minimum_APP_MO_Ansaugsystem_SP0_SC0_u8_Tx)
						&& (Com_dAirIndSys
								<= S_Maximum_APP_MO_Ansaugsystem_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Ansaugsystem; SigMappingKey MO_Ansaugsystem_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Ansaugsystem_SP0_SC0_u8_Tx,
							Com_dAirIndSys,
							S_Maximum_NET_MO_Ansaugsystem_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Ansaugsystem((boolean) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Leistung */
		/***************************************************************************/
		{

			{
				uint16 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_pwrEngMax >= S_Minimum_APP_MO_Leistung_SP0_SC0_u16_Tx)
						&& (Com_pwrEngMax
								<= S_Maximum_APP_MO_Leistung_SP0_SC0_u16_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Leistung; SigMappingKey MO_Leistung_SP0_SC0_u16_Tx*/

					// CALCULATED

					l_ValueCalculated =

					rba_ComScl_ConvertIn2Out_Tx(Com_pwrEngMax,
							MO_Leistung_SP0_SC0_u16, APP, NET)

							;

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Leistung((uint16) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Abgastyp */
		/***************************************************************************/
		{

			{
				uint8 l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_dExhTyp >= S_Minimum_APP_MO_Abgastyp_SP0_SC0_u8_Tx)
						&& (Com_dExhTyp
								<= S_Maximum_APP_MO_Abgastyp_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Abgastyp; SigMappingKey MO_Abgastyp_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(S_Minimum_NET_MO_Abgastyp_SP0_SC0_u8_Tx,
							Com_dExhTyp,
							S_Maximum_NET_MO_Abgastyp_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Abgastyp((uint8) l_ValueCalculated);

			}

		}

		/***************************************************************************/
		/* SignalName  : MO_Einspritzart */
		/***************************************************************************/
		{

			{
				boolean l_ValueCalculated = 0;

				/* SignalConversions */

				if (

				((Com_dInjTyp >= S_Minimum_APP_MO_Einspritzart_SP0_SC0_u8_Tx)
						&& (Com_dInjTyp
								<= S_Maximum_APP_MO_Einspritzart_SP0_SC0_u8_Tx))

				)

				{

					/* rba_Nds_TransmitSignalConversion_MO_Einspritzart; SigMappingKey MO_Einspritzart_SP0_SC0_u8_Tx*/

					// IN_DIRECT_OUT_DIRECT

					l_ValueCalculated =

					rba_ComScl_Bound(
							S_Minimum_NET_MO_Einspritzart_SP0_SC0_u8_Tx,
							Com_dInjTyp,
							S_Maximum_NET_MO_Einspritzart_SP0_SC0_u8_Tx);

				}

				else {
					/* the input value is not within valid ranges: should not happen */
				}

				/* Update network signal using local variable */
				ComScl_SendSig_MO_Einspritzart((boolean) l_ValueCalculated);

			}

		}

	}
}
/* End of Process rba_ComScl_Scl_Tx_Motor_Code_01_V    */

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/

