#ifndef _EPMHCAS_AUTO_PUB_H
#define _EPMHCAS_AUTO_PUB_H

/**************************************************************************************************/
/* Includes                                                                                       */
/**************************************************************************************************/
#include "rba_Gtm.h"
#include "epmhcas_auto_dat.h"
#include "epmhwe_pbvar_dat.h"
#include "epm_confadap_pub.h"
#include "epmhwe_pbvar_auto_pub.h"

#define EPMHCAS_NUMCASMAX 4

/**************************************************************************************************/
/* Typedefinitions                                                                                */
/**************************************************************************************************/

/* Enumerator for camshaft <names>                                                                */
typedef enum
{
  NAME_CAS_I1,
  NAME_CAS_O1,
  NAME_CAS_I2,
  NAME_CAS_O2,
  NAME_CAS_UNDEF
}EpmHCaS_nameCaS_t;

/* Enumerator for camshaft inlet/outlet type                                                      */
typedef enum
{
  CAS_INLET,
  CAS_OUTLET,
  TYPE_UNDEF
}EpmHCaS_typCaS_t;

/* Structure for storing the camshaft data for each pbs dataset                                   */
typedef struct
{
  rba_Gtm_TimId_ten GtmId[EPMHCAS_NUMCASMAX4BUFFER];    /* List of Gtm Tim identifiers                */
  EpmHCaS_nameCaS_t NameCaS[EPMHCAS_NUMCASMAX4BUFFER];  /* List of camshaft names                     */
  EpmHCaS_nameCaS_t CaSBkup;                        /* Name of backup camshaft                    */
  EpmHCaS_typCaS_t  TypCas[EPMHCAS_NUMCASMAX4BUFFER];   /* List of camshaft types                     */
  uint8             OrdCaS[EPMHCAS_NUMCASMAX];   /* List of camshaft indices                   */
  uint8             NumCaS;                         /* Current number of camshafts                */
}EpmHCaS_pbData_t;


/**************************************************************************************************/
/* Extern declaration                                                                             */
/**************************************************************************************************/
extern const EpmHCaS_pbData_t EpmHCaS_ConfigData[EPM_NRPBVRNT];
extern rba_Gtm_TimId_ten EPM_GTMID_CAS_I1;

#endif
//_EPMHCAS_AUTO_PUB_H
