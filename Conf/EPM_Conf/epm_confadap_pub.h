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

#ifndef EPMADAP_INF_H_
#define EPMADAP_INF_H_

#include "epmhwe_pbvar_auto_pub.h"

// Index of currently supported CrS gap
#define EPMHCRS_SUPPGAP 0

enum EpmHCaS_numCaS_t
{
    CAS_I1,
    CAS_O1,
    CAS_I2,
    CAS_O2
};

typedef struct
{
    enum EpmHCaS_numCaS_t CaSIdx;  /* ID of Camshaft                             */
    rba_Gtm_TimId_ten   GTM_ID;    /* GTM ID to fetch data from GTM Module       */
}EpmHCaS_GtmConfSigEval_t;
extern rba_Gtm_TimId_ten   Epm_GtmId_CrS;
extern rba_Gtm_TimId_ten   Epm_GtmId_CrSAdd;
extern rba_Gtm_TimId_ten   Epm_GtmId_CaSI1;
extern rba_Gtm_TimId_ten   Epm_GtmId_CaSO1;
extern rba_Gtm_TimId_ten   Epm_GtmId_CaSI2;
extern rba_Gtm_TimId_ten   Epm_GtmId_CaSO2;
extern rba_Reg_GTM_Tim_Channel_tst EpmHwe_ptrGtmCh[6];
extern EpmHCaS_GtmConfSigEval_t EpmHCaS_gtmConf[NUMCASMAX];

void EpmHwe_PBVarInit(EpmHwe_ConfigType const *pbVar_p);


#endif /* EPMADAP_INF_H_ */
