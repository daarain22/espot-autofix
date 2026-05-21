/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#ifndef EPMHCRS_SWTACTEDGECAL_SC
    #define EPMHCRS_SWTACTEDGECAL_SC 0
#endif
#ifndef EPMHCRS_SWTFLYWHLCAL_SC
    #define EPMHCRS_SWTFLYWHLCAL_SC 0
#endif


#include "common.h"
#include "epmhcas_auto_pub.h"
#include "epmhcrs_auto_pub.h"
#include "epm_confadap_pub.h"
#include "epm_conf_dat.h"

rba_Gtm_TimId_ten   Epm_GtmId_CrS;
rba_Gtm_TimId_ten   Epm_GtmId_CrSAdd;
rba_Gtm_TimId_ten   Epm_GtmId_CaSI1;
rba_Gtm_TimId_ten   Epm_GtmId_CaSO1;
rba_Gtm_TimId_ten   Epm_GtmId_CaSI2;
rba_Gtm_TimId_ten   Epm_GtmId_CaSO2;

rba_Reg_GTM_Tim_Channel_tst EpmHwe_ptrGtmCh[6];

EpmHCaS_GtmConfSigEval_t EpmHCaS_gtmConf[NUMCASMAX];

// Epm common Lock Variable 
rba_BswSrv_Lock_to Epm_stNoNestLock;
// Init process for PbVarInit and CalInit
void EpmHwe_PBVarInit(EpmHwe_ConfigType const *pbVar_p)
{
    int   i, j;
    // Fetch current dataset from data table
    EpmHCaS_pbData_t PBVarDataCaS   =   EpmHCaS_ConfigData[*pbVar_p];
    EpmHCrS_pbData_t PBVarDataCrS   =   EpmHCrS_ConfigData[*pbVar_p];

    // Store pbs dataset identifier
    Epm_idxPBVar    =   *pbVar_p;

    // Store index of first camshaft
    EpmHCaS_first   =   PBVarDataCaS.NameCaS[0];

    // Copy Gtm identifier to Epm own identifiers
    Epm_GtmId_CaSI1 = PBVarDataCaS.GtmId[PBVarDataCaS.OrdCaS[0]];
    Epm_GtmId_CaSO1 = PBVarDataCaS.GtmId[PBVarDataCaS.OrdCaS[1]];
    Epm_GtmId_CaSI2 = PBVarDataCaS.GtmId[PBVarDataCaS.OrdCaS[2]];
    Epm_GtmId_CaSO2 = PBVarDataCaS.GtmId[PBVarDataCaS.OrdCaS[3]];
    Epm_GtmId_CrS   = PBVarDataCrS.gtmID;

    /***********************************************************************/
    /* Crankshaft init                                                     */
    /***********************************************************************/
    // Calibration init
    #if EPMHCRS_SWTFLYWHLCAL_SC == 1
    EpmHCrS_numInc_Var           = EpmHCrS_NumInc_C;
    EpmHCrS_numGap_Var           = EpmHCrS_NumGap_C;
    EpmHCrS_numIncGap_Var        = EpmHCrS_NumIncGap_C;
    EpmHCrS_numIncGap2Gap_Var[0] = EpmHCrS_NumIncGap2Gap_C;
    #else
    EpmHCrS_numInc_Var           = PBVarDataCrS.numInc;
    EpmHCrS_numGap_Var           = PBVarDataCrS.numGap;
    EpmHCrS_numIncGap_Var        = PBVarDataCrS.numIncInGap[EPMHCRS_SUPPGAP];
    EpmHCrS_numIncGap2Gap_Var[0] = PBVarDataCrS.distGap2Gap[0];
    #endif /* EPMHCRS_STFLYWHCAL_SC                                                         */



    #if EPMHCRS_SWTACTEDGECAL_SC == 1
    EpmHCrS_stActEdge = EpmHCrS_stActEdge_C;
    #else
    EpmHCrS_stActEdge       = PBVarDataCrS.stActEdge;
    #endif /* EPMHCRS_SWTACTEDGECAL_SC                                                             */

    // Temporary workaround! Transfer CaS data into structure used by EpmHCaS_SigEval until a new version of this FC is released
    for(i = 0; i < NUMCASMAX; i++)
    {
        EpmHCaS_gtmConf[i].CaSIdx = i;
        EpmHCaS_gtmConf[i].GTM_ID = PBVarDataCaS.GtmId[PBVarDataCaS.OrdCaS[i]];
    }
    // Initialization is finished, set status
    Epm_stPBVarInit = TRUE;
}
