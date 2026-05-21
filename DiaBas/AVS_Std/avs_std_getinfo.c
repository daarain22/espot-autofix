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
#include "common.h"
#include "avs_inf.h"
#include "avs_priv.h"


/**
 ***************************************************************************************************
 * Avs_GetInfo - Returns Information if the Eep block is post drive or non post drive
 *
 * The function returns information for a given Id, concerning Eep block information.
 *
 * \param          AVS_Id_t            idx              - Adjustment value which should be set
 * \return         uint            stRetValue_ui        - State of order
 * \retval         AVS_NONPOSTDRIVE     - AVS channel is in non postdrive
 * \retval         AVS_POSTDRIVE        - AVS channel is in postdrive
 * \retval         AVS_NON              - AVS channel is in no eep block
 ***************************************************************************************************
 */
uint8 Avs_GetInfo(AVS_Id_t idx)
{
    /*
    ************************************************************************************************
    * Local - Variables
    ************************************************************************************************
    */

    uint8  stRetValue_u8; /* Return value of this function.                                   */

    /*
    ************************************************************************************************
    * SourceCode
    ************************************************************************************************
    */

    /* Check whether the given index for the AdjVal is supported                              */
    /* and if the adjustment value is of type non-volatile                                    */
    if (   ((idx > AVS_DEFAULT) && (idx < AVS_MAX_VAL))
        && (FALSE != (AVS_NONVOLATILE_BIT0 & Avs_AdjValCfgTab_cs[idx].stCfgAdjVal_b8))
       )
    {
        if (FALSE != (AVS_SAVEINPOSTDRIVE_BIT1 & Avs_AdjValCfgTab_cs[idx].stCfgAdjVal_b8))
        {
            stRetValue_u8 = AVS_POSTDRIVE;
        }
        else
        {
            stRetValue_u8 = AVS_NONPOSTDRIVE;
        }
    }
    else
    {
        stRetValue_u8 = AVS_NON;
    }
    return(stRetValue_u8);
}

/**
 ***************************************************************************************************
 * Avs_IsPostdrive - Returns Information if the AVS element is Written in Postdrive or Not
 *
 * The function returns information if the AVS element is Written in Postdrive or Not
 *
 * \param          AVS_Id_t            idAvs            - Adjustment value which should be set
 * \return         bool            stRetValue_ui        - State of order
 * \retval         TRUE                     - Written in post drive
 * \retval         FALSE                    - Not written in post drive
 ***************************************************************************************************
 */

bool Avs_IsPostdrive(AVS_Id_t idAvs)
{
    /*
    ************************************************************************************************
    * Local - Variables
    ************************************************************************************************
    */

    bool  stRetValue_ui; /* Return value of this function.                                   */

    /*
    ************************************************************************************************
    * SourceCode
    ************************************************************************************************
    */

    /* Check whether the given index for the AdjVal is supported                              */
    /* and if the adjustment value is of type non-volatile                                    */
    if (   ((idAvs > AVS_DEFAULT) && (idAvs < AVS_MAX_VAL))
        && (FALSE != (AVS_NONVOLATILE_BIT0 & Avs_AdjValCfgTab_cs[idAvs].stCfgAdjVal_b8))
       )
    {
        if (FALSE != (AVS_SAVEINPOSTDRIVE_BIT1 & Avs_AdjValCfgTab_cs[idAvs].stCfgAdjVal_b8))
        {
            stRetValue_ui = TRUE;
        }
        else
        {
            stRetValue_ui = FALSE;
        }
    }
    else
    {
        stRetValue_ui = FALSE;
    }
    return(stRetValue_ui);
}

/**
 ***************************************************************************************************
 * Avs_GetStoreInfo - Returns Information if a seperate Store function exists
 *
 * The function returns information if a store function exists
 *
 * \param          AVS_Id_t            idAvs            - Adjustment value which should be set
 * \return         bool            stRetValue_ui        - State of order
 * \retval         TRUE                     - Store function exists
 * \retval         FALSE                    - No Store function exists
 ***************************************************************************************************
 */
bool Avs_GetStoreInfo(AVS_Id_t idAvs)
{
    /*
    ************************************************************************************************
    * Local - Variables
    ************************************************************************************************
    */
    bool  stRetValue_ui; /* Return value of this function.                                   */

    /*
    ************************************************************************************************
    * SourceCode
    ************************************************************************************************
    */

    /* Check whether the given index for the AdjVal is supported                              */
    /* and if the adjustment value is of type non-volatile                                    */
    if (((idAvs > AVS_DEFAULT) && (idAvs < AVS_MAX_VAL))
        && (Avs_AdjValCfgTab_cs[idAvs].ModStoreFuncNew_pfn != NULL))
    {
        stRetValue_ui = TRUE;
    }
    else
    {
        stRetValue_ui = FALSE;
    }
    return(stRetValue_ui);
}


