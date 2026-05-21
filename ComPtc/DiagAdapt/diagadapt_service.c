/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Misc\DiagAdapt$
* $Class_____:C$
* $Name______:diagadapt_service$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/



/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "diagadapt_inf.h"
#include "diagadapt_prot.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */
/* The file contains all the function which are required by the service(either MEDC17/DCM-DSP) */

/**
 ***************************************************************************************************
 * DiagAdapt_ExecFunction -  Exec function of ADAPTER.
 *  This is the request to execute a given function after transmission of the response message.
 *
 * \param           fct - Pointer to function, which needs to be executed after the response
 *                          transmission.
 * \return
 * \retval          none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

void DiagAdapt_ExecFunction( void (*fct)(void) )
{
    /*
     * Store the  function to be executed.
     * If the following function pointer is not NULL, then the function will be executed in DiagAdapt_Confirmation()
     * In the same function this well be reset to NULL.
     */
    DiagAdapt_reqFunction_pf = fct;

}

/**
 ***************************************************************************************************
 * DiagAdapt_GetDiaMode -  Returns the index of current diagnostic session information.
 *
 * \param           void
 * \return          Index of current diagnostic session
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

uint8 DiagAdapt_GetDiaMode(void)
{
    /* Defining Local Variables */
    const uint8* SessionLookupTable_pca;
    uint   SessionTableSize_ui;
    uint    Index_ui;
    uint    ReturnValue_ui;
    /* Local variable to store the current session */
    uint8    Session_u8;

    /* Initialise Local Variables */
    ReturnValue_ui = 0xFF;
    SessionTableSize_ui = DiagAdapt_Config_pcs->SessionTableSize_u8;
    SessionLookupTable_pca = DiagAdapt_Config_pcs->SessionLookupTable_pca;

    /* Get the current session. DCM gives the active session ID */
    (void)Dcm_GetSesCtrlType(&Session_u8);

    /* Search for the current session in the Session Lookup Table */
    for (Index_ui = SessionTableSize_ui; Index_ui !=0u; Index_ui--)
    {
        if (Session_u8 == *SessionLookupTable_pca)
        {
            /* If session is found return the index. Otherwise return 0xFF */
            ReturnValue_ui = (SessionTableSize_ui - Index_ui);
            break;
        }
        SessionLookupTable_pca++;
    }

    return (uint8)ReturnValue_ui;
}


/**
 ***************************************************************************************************
 * DiagAdapt_GetSecLevel -  Returns the index of current diagnostic security level.
 *
 * \param           void
 * \return          Index of current diagnostic security level
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

uint8  DiagAdapt_GetSecLevel(void)
{
    /* Defining Local Variables */
    const uint8* SecurityLookupTable_pca;
    uint   SecurityTableSize_ui;
    uint    Index_ui;
    uint    ReturnValue_ui;
    /* Local variable to store the current security */
    uint8    Security_u8;

    /* Initialise Local Variables */
    ReturnValue_ui = 0xFF;
    SecurityTableSize_ui = DiagAdapt_Config_pcs->SecurityTableSize_u8;
    SecurityLookupTable_pca = DiagAdapt_Config_pcs->SecurityLookupTable_pca;

    /* Get the current security. DCM gives the active security level */
    (void)Dcm_GetSecurityLevel(&Security_u8);

    /* Search for the current security level in the Session Lookup Table */
    for (Index_ui = SecurityTableSize_ui; Index_ui!=0u; Index_ui--)
    {
        if (Security_u8 == *SecurityLookupTable_pca)
        {
            /* If session is found return the index. Otherwise return 0xFF */
            ReturnValue_ui = (SecurityTableSize_ui - Index_ui);
            break;
        }
        SecurityLookupTable_pca++;
    }
    return (uint8)ReturnValue_ui;
}

/**
 ***************************************************************************************************
 * DiagAdapt_GetMediumId -  Returns the medium information of the active protocol.which in turn invoke the Exported ApI from Dcm(Dcm_GetMediumOfActiveConnection) to provide the medium information.
 *                          This API(DiagAdapt_GetMediumId) has to invoked only when a new protocol request is triggered from the Tester.
 *
 *
 * \param           void
 * \return          Medium information of ComMChannel for the active protocol.
 * \retval          uint8
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */


uint8 DiagAdapt_GetMediumId(void)
{
    uint8 Medium_u8;
	Dcm_DslDsd_MediumType_ten  ActiveMediumId;

    Medium_u8 =(uint8)DIAGCOM_NOMEDIUM;

    if(E_OK == Dcm_GetMediumOfActiveConnection(&ActiveMediumId))
	{

        if(ActiveMediumId==DCM_CAN)
        {
            Medium_u8 = (uint8)DIAGCOM_CAN;
        }
        else if(ActiveMediumId==DCM_FLEX)
        {
            Medium_u8 = (uint8)DIAGCOM_FLEX;
        }
        else
        {

        }

	}
    return Medium_u8;
}



/**
 ***************************************************************************************************
 * DiagAdapt_GetPerm -  Function to get access permission.
 *
 * \param           dProtection_b32: protection code
 * \return          TRUE: Permission granted
 *                  FALSE: Permission denied
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

bool DiagAdapt_GetPerm(bit32 dProtection_b32)
{
    /* Return TRUE if dProtection_b32 matches with current security level */
    return( (bool)((dProtection_b32 & (1uL<< DiagAdapt_GetSecLevel())) != 0uL) );
}










