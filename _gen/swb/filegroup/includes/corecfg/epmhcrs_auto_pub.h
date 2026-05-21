#ifndef _EPMHCRS_AUTO_PUB_H
#define _EPMHCRS_AUTO_PUB_H

#include "epmhwe_pbvar_dat.h"
#include "epmhcrs_sigeval_auto_dat.h"
#include "epmhwe_pbvar_auto_pub.h"

/**************************************************************************************************/
/* Datatypes                                                                                      */
/**************************************************************************************************/
typedef struct
{
  rba_Gtm_TimId_ten gtmID;          /* Used Gtm ID for the current dataset                        */
  #if EPMHCRS_CRSSENSADD == 1
  rba_Gtm_TimId_ten gtmIDAdd;       /* Used Gtm ID for the additional Tim channel current dataset */
  #endif
  uint8             stActEdge;      /* Active edge for this dataset                               */
  uint8             numInc;         /* Number of increments for this dataset                      */
  uint8             numGap;         /* Number of gaps for this dataset                            */
  uint8             numIncInGap[EPMHCRS_NUMGAPMAX];  /* Number of increments in gap for this dataset */
  uint8             distGap2Gap[EPMHCRS_NUMGAPMAX];  /* Number of increments between each gap     */
  sint32            tiPlsFwd;       /* Forward pulse duration for DG sensor                       */
  sint32            tiPlsRvs;       /* Revers pulse duration for DG sensor                        */
}EpmHCrS_pbData_t;


/**************************************************************************************************/
/* External declarations                                                                          */
/**************************************************************************************************/
extern rba_Gtm_TimId_ten EPM_GTMID_CRS;

#if EPMHCRS_CRSSENSADD == 1
extern rba_Gtm_TimId_ten EPM_GTMID_CRS_ADD;
#endif

extern const EpmHCrS_pbData_t EpmHCrS_ConfigData[EPM_NRPBVRNT];

#endif //_EPMHCRS_AUTO_PUB_H
