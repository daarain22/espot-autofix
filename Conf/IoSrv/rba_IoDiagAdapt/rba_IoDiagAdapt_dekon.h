//---------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoDiagAdapt
//! @{
//---------------------------------------------------------------------------------------------------------------------

/*********************************************************************************************************************
 * Description how to configure rba_IoDiagAdapt_dekon.h
 *
 * Indention: Mapping of signals used in ASW models and code to Pmd signals
 * via Arrays or #defines with Pmd signal identifiern (generated in rba_IoDiagAdapt_Pmd_Cfg.h).
 * Set the diagnose path if the ASW diagnose module exist
 *
 * See the examples below. General limitation: 0 < DPS_COUNT < 9
 *
 ***   Example 1    **********************************************************************************
 * // Mapping of 2 ASW Signals to PMD signals (Usage of DiaActr_ElecPsDiag for this signals)
 *	#ifdef MODUL1_ModId
 *
 *	#define Modul1Signal1   rba_IoDiagAdapt_PmdSignal_SignalA
 *	#define Modul1Signal2   rba_IoDiagAdapt_PmdSignal_SignalB
 *
 *	#endif
 *
 ***   Example 2    **********************************************************************************
 * // Mapping of 4 ASW Signals to PMD signals (No usage of DiaActr_ElecPsDiag for this signals)
 * #ifdef MODUL2_ModId
 * 
 * #define DPS_COUNT    4
 * 
 * // signal names used in model - values are index of DPS_INDEX array
 * #define Modul2Signal1     0
 * #define Modul2Signal2     1
 * #define Modul2Signal3     2
 * #define Modul2Signal4     3
 * 
 * // array with Pmd_Signal Ids
 * static const uint8 DPS_INDEX[DPS_COUNT] =
 * {
 *     rba_IoDiagAdapt_PmdSignal_SignalC,
 *     rba_IoDiagAdapt_PmdSignal_SignalD,
 *     rba_IoDiagAdapt_PmdSignal_SignalE,
 *     rba_IoDiagAdapt_PmdSignal_SignalF
 * };
 * 
 * #endif
 ********************************************************************************************************************/

#ifndef RBA_IODIAGADAPT_DEKON_H
#define RBA_IODIAGADAPT_DEKON_H

#include "rba_IoDiagAdapt_Pmd_Cfg.h"

/*************************** start of integration code***************************************************************/

/* CJ950_01_01     PortPhaIntkB1 */
/*********************************************************************/
#ifdef DNWSE_ModId
//    #define DPS_ENWSE       rba_IoDiagAdapt_PmdSignal_P_NWSE
    #define DPS_COUNT   1

    #define DPS_ENWSE    0

	static const uint8 DPS_INDEX[DPS_COUNT] =
	{
		rba_IoDiagAdapt_PmdSignal_PortPhaIntkB1
	};
#endif

/* CJ950_01_02     EMDmp0_O_D */
/*********************************************************************/
/* for EMDmp0_O_D no DPS configuration necessary, DevLib_DigOutErrHndlr is used */


/* CJ950_01_03     rba_IoExtCj135_HtrPwrStage_0 */
/*********************************************************************/
/* for rba_IoExtCj135_HtrPwrStage_0 no DPS configuration necessary, complex driver */
#define DPS_UEGOHeatrPsS1B1_PMD  0


/* CJ950_01_04     EMDmp1_O_D */
/*********************************************************************/
/* for EMDmp1_O_D no DPS configuration necessary, DevLib_DigOutErrHndlr is used */


/* CJ950_01_05     A_S_LDP */
/*********************************************************************/
/* for A_S_LDP Dps_StdDiag is used*/
#ifdef DLDPE_ModId
//    #define DPS_LDPE    rba_IoDiagAdapt_PmdSignal_A_S_LDP
    #define DPS_COUNT   1

    #define DPS_LDPE    0

	static const uint8 DPS_INDEX[DPS_COUNT] =
	{
		rba_IoDiagAdapt_PmdSignal_A_S_LDP
	};
#endif


/* CJ950_01_09     P_TEV */
/*********************************************************************/
/* for P_TEV Dps_StdDiag is used*/
#ifdef DTEVE_ModId
//    #define DPS_TEVE	rba_IoDiagAdapt_PmdSignal_P_TEV
    #define DPS_COUNT   1

    #define DPS_TEVE    0

	static const uint8 DPS_INDEX[DPS_COUNT] =
	{
		rba_IoDiagAdapt_PmdSignal_P_TEV
	};
#endif


/* CJ950_01_13     P_LBK */
/*********************************************************************/
/* for P_LBK Dps_StdDiag is used*/
#ifdef DLBKE_ModId
//    #define DPS_LBKE    rba_IoDiagAdapt_PmdSignal_P_LBK
    #define DPS_COUNT   1

    #define DPS_LBKE    0

	static const uint8 DPS_INDEX[DPS_COUNT] =
	{
		rba_IoDiagAdapt_PmdSignal_P_LBK
	};
#endif

/* CJ950_01_16     SCtPmp1_O_D */
/*********************************************************************/
/* for SCtPmp1_O_D no DPS configuration necessary, DevLib_DigOutErrHndlr is used */


/* CJ950_01_17     EngSpd_O_P */
/*********************************************************************/
/* for EngSpd_O_P no DPS configuration necessary, DevLib_PWMOutErrHndlr is used */
/*recheck if the same interface as in Mx17 after signal is enabled in EPM*/


/* CJ950_01_18     Fan0_O_P */
/*********************************************************************/
/* for Fan0_O_P no DPS configuration necessary, DevLib_PWMOutErrHndlr is used */


/* CJ950_02_01     HEGO_adS2B1HtrPs */
/*********************************************************************/
/* for HEGO_adS2B1HtrPs Dps_StdDiag is used*/
#ifdef HEGO_OBDHtrPs_ModId
    #define DPS_COUNT   1

    #define DPS_HSHE    0

	static const uint8 DPS_INDEX[DPS_COUNT] =
	{
		rba_IoDiagAdapt_PmdSignal_HEGO_adS2B1HtrPs
	};
#endif


/* CJ950_02_02     OILPCTL_O_D */
/*********************************************************************/
/* for OILPCTL_O_D no DPS configuration necessary, DevLib_DigOutErrHndlr is used */


/* CJ950_02_10     P_SUV */
/*********************************************************************/
/* for P_SUV Dps_StdDiag is used*/
#ifdef DLDUVSE_ModId
//    #define DPS_UVSE    rba_IoDiagAdapt_PmdSignal_P_SUV
    #define DPS_COUNT   1

    #define DPS_UVSE    0

	static const uint8 DPS_INDEX[DPS_COUNT] =
	{
		rba_IoDiagAdapt_PmdSignal_P_SUV
	};
#endif


/* CJ950_02_17     KPE_O_P */
/*********************************************************************/
/* for KPE_O_P no DPS configuration necessary, DevLib_PWMOutErrHndlr is used */


/* CJ950_03_18     GBXNPOS_O_D */
/*********************************************************************/
/* for GBXNPOS_O_D no DPS configuration necessary, DevLib_DigOutErrHndlr is used */


/* CJ950_03_15     A_S_EKPR */
/*********************************************************************/
/* for A_S_EKPR Dps_Error is used*/
#ifdef DMTRE_ModId
    #define DPS_COUNT   1

    #define DPS_MTRE    0

	static const uint8 DPS_INDEX[DPS_COUNT] =
	{
		rba_IoDiagAdapt_PmdSignal_A_S_EKPR
	};
#endif



/*************************** end of file ****************************************************************************/

#endif /* RBA_IODIAGADAPT_DEKON_H */
