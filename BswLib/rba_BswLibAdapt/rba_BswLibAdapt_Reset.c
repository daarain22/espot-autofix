/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Misc\rba_BswLibAdapt$
* $Class_____:C$
* $Name______:rba_BswLibAdapt_Reset$
* $Variant___:AR40.3.1.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


/**
 ***************************************************************************************************
 * \moduledescription
 *              global header file for reset functions
 *
 * \scope           API
 ***************************************************************************************************
 */
#include "reset.h"

struct Reset_Environment Reset_Env;
SBReset_EnvSWReset_t *Reset_dActEnvSWReset_ps;
SBReset_EnvSWReset_t Reset_dActEnvSWReset_s;


/**
 ***********************************************************************************************************************
 * rba_Reset_Adapter -
 * This function maps the Mx17 reset variables to MDG1 values
 *
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
void rba_Reset_Adapter(void)
{
    Reset_dActEnvSWReset_ps = &Reset_dActEnvSWReset_s;

    Reset_dActEnvSWReset_ps->dResetType_u16 = rba_Reset_Env_pst->Type_en;
    Reset_Env.xId = rba_Reset_Env_pst->Type_en;
    Reset_dActEnvSWReset_ps->regLoc_u32 = rba_Reset_Env_pst->Loc_u32;
    Reset_Env.adLoc = rba_Reset_Env_pst->Loc_u32;
    Reset_dActEnvSWReset_ps->dResetGrp_u8 = rba_Reset_Env_pst->Grp_en;
    Reset_Env.xGrp = rba_Reset_Env_pst->Grp_en;
    Reset_dActEnvSWReset_ps->dUserDefined_u32 = rba_Reset_Env_pst->UserDefined_u32;
    Reset_Env.xUserValue = rba_Reset_Env_pst->UserDefined_u32;
    Reset_dActEnvSWReset_ps->ctReset_u8 = rba_Reset_Env_pst->CntrReset_u8;
    Reset_Env.ctRst = rba_Reset_Env_pst->CntrReset_u8;
}

/**
 ***********************************************************************************************************************
 * Reset_EcuWasOff - returns TRUE if the ECU was off
 * This function returns TRUE if the last reset of the ECU was a PowerOn-Reset due to Undervoltage.
 *
 *
 * \param           none
 * \return          bool
 *                  FALSE: last reset was no PowerOn reset due to undervoltage
 *                  TRUE : last reset was a PowerOn reset due to undervoltage
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
boolean Reset_EcuWasOff(void)
{
    boolean retVal;

    if( (Reset_dActEnvSWReset_ps->dResetType_u16 == RBA_RESET_POWERON_E) ||
        (Reset_dActEnvSWReset_ps->dResetType_u16 == RBA_RESET_POWERON_SIMU_E) ||
        (Reset_dActEnvSWReset_ps->dResetType_u16 == RBA_RESET_CANWAK_E) ||
        (Reset_dActEnvSWReset_ps->dResetType_u16 == RBA_RESET_PIN1WAK_E) ||
        (Reset_dActEnvSWReset_ps->dResetType_u16 == RBA_RESET_PIN2WAK_E) ||
        (Reset_dActEnvSWReset_ps->dResetType_u16 == RBA_RESET_PIN3WAK_E)
      )
    {
        retVal = TRUE;
    }
    else
    {
        retVal = FALSE;
    }
    return(retVal);
}

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.3.1.0; 0     14.10.2014 WIP2FE
*   CSCRM00704131: [BswLib] remove Reset_DSMHandling_Proc_Ini() from BswLib
* 
* AR40.1.0.0; 1     11.07.2013 JWI2SI
*   rename Type_u16 to Type_en and
*   Grp_u16 to Grp_en
* 
* AR40.1.0.0; 0     25.06.2013 JWI2SI
*   changes after review
* 
* AR40.0.5.0; 0     28.01.2013 HCJ2FE
*   Git transfer 28.01.2013
* 
* 0.4.0; 0     25.10.2012 WIP2FE
*   Git BASD transfer 10_2012
* 
* 0.2.0; 0     05.03.2012 WIP2FE
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/
