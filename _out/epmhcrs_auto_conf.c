/**************************************************************************************************/
/* Includes                                                                                       */
/**************************************************************************************************/
#include "epmhcrs_auto_prot.h"
#include "epmhcrs_auto_pub.h"
#include "epmhcrs_sigeval_auto_dat.h"

/**************************************************************************************************/
/* Mapping between Epm internal Tim ID and Gtm Tim ID                                             */
/**************************************************************************************************/
rba_Gtm_TimId_ten EPM_GTMID_CRS;
#if EPMHCRS_CRSSENSADD == 1
rba_Gtm_TimId_ten EPM_GTMID_CRS_ADD;
#endif


/**************************************************************************************************/
/* post-build-selectable data sets                                                                */
/**************************************************************************************************/
const EpmHCrS_pbData_t EpmHCrS_ConfigData[EPM_NRPBVRNT] =
{
    /**********************************************************************************************/
    /* CrS data for PBS variant Epm_Config_4Cyl                                                   */
    /**********************************************************************************************/
    {
        rba_Gtm_Tim_E_P_KWDG1,  // Gtm identifier
        rba_Gtm_Tim_E_F_EPMCRSSENSADD, // Gtm identifier of additional Tim channel
        EPMHCRS_FALLING_EDGE,  // Active edge
        60,  // Number of increments
        1,  // Number of gaps
        {3},  // Number of increment in each gap
        {60},  // Number of increments between each gap
        45,  // Pulse duration time forward direction
        90// Pulse duration time reverse direction
    }
};
