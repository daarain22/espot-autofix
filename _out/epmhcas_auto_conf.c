/**************************************************************************************************/
/* Includes                                                                                       */
/**************************************************************************************************/
#include "epmhcas_auto_prot.h"
#include "epmhcas_auto_pub.h"
#include "rba_Gtm.h"


/**************************************************************************************************/
/* Mapping of Epm internal Tim identifier to Gtm Tim identifier                                   */
/**************************************************************************************************/
rba_Gtm_TimId_ten EPM_GTMID_CAS_I1;  // Gtm identifier for CAS I1


/**************************************************************************************************/
/* Mapping structure from GTM identifier to Epm IDs                                               */
/**************************************************************************************************/
const EpmHCaS_pbData_t EpmHCaS_ConfigData[EPM_NRPBVRNT] =
{
    /* CaS configuration for post-build-selectable variant Epm_Config_4Cyl                        */
    {
        {rba_Gtm_Tim_E_P_NWGE},
        {NAME_CAS_I1},
        NAME_CAS_I1,
        {CAS_INLET},
        {0, 255, 255, 255},
        1
    }

};

