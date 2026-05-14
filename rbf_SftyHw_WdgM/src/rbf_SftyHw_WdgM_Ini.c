/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2023 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
*/

#include "mocmpu_co_wrappers.h"
#include "WdgM.h"
//#include "WdgM_Cfg.h"
#include "rbf_SftyHw_WdgM_Ini.h"


#define RBF_SFTYHW_WDGM_START_SEC_CODE
#include "rbf_SftyHw_WdgM_MemMap.h"

void rbf_SftyHw_WdgM_IniEnd(void)
{
    WdgM_ModeType xMode_u8;


    (void)WdgM_MainFunction();

    (void)WdgM_GetMode(&xMode_u8);


    if(xMode_u8 == WdgMConf_WdgMMode_Initial)
    {
       (void)WdgM_SetMode(WdgMConf_WdgMMode_Run);

    }
    /* test sw req creation*/
    /* another test */
    /* the 3rd test */
    /* 4th try */

}


void rbf_dummy_function_6 (void){
    /* dummy function for rt_evidences generation */
}


#define RBF_SFTYHW_WDGM_STOP_SEC_CODE
#include "rbf_SftyHw_WdgM_MemMap.h"
