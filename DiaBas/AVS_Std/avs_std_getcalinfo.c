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
 * Avs_GetCalInfo - Returns Calibration value for a given Id
 *
 * The function returns information for a given Id, concerning calibration value.
 *
 * \param          AVS_Id_t        idAvs                - Adjustment value which should be set
 * \param          uint8*          calVal_u8            - Pointer to calibration value
 * \return         uint            stRetValue_ui        - State of order
 * \retval         AVS_SUCCEEDED    - Eep Infos are successfully written to structure
 * \retval         AVS_ERROR        - 0,0,0 has been written to structure
 ***************************************************************************************************
 */
AVS_Return_t Avs_GetCalInfo(AVS_Id_t idAvs, uint8* calVal_u8)
{
    /*
    ************************************************************************************************
    * Local - Variables
    ************************************************************************************************
    */

    AVS_Return_t    stRetValue_ui; /* Return value of this function.                                   */
    const uint8   *calVal_pu8;
    uint    ctNum_ui;
    uint    ctNumBytes_ui;

    /*
    ************************************************************************************************
    * SourceCode
    ************************************************************************************************
    */

    /* Check whether the given index for the AdjVal is supported                              */
    /* and if the adjustment value is of type non-volatile                                    */
    if (   ((idAvs > AVS_DEFAULT) && (idAvs < AVS_MAX_VAL))
        && ((FALSE != (AVS_NONVOLATILE_BIT0 & Avs_AdjValCfgTab_cs[idAvs].stCfgAdjVal_b8))
        && (Avs_AdjValCfgTab_cs[idAvs].CalVal_u8 != NULL))
       )
    {
        /* Copy block index, offset and length to the given structure */
        /* check if value is 0 ? */
        calVal_pu8  = Avs_AdjValCfgTab_cs[idAvs].CalVal_u8;
        /* get number of bytes as counter                                                             */
        ctNumBytes_ui = Avs_AdjValCfgTab_cs[idAvs].numBytes_u16;

        for(ctNum_ui = 0; ((ctNum_ui < ctNumBytes_ui)&&(ctNum_ui < 4)); ctNum_ui++)
        {
            calVal_u8[ctNum_ui] = calVal_pu8[ctNum_ui];
        }

        stRetValue_ui = AVS_SUCCEEDED;
    }
    else
    {
        stRetValue_ui = AVS_ERROR;
    }
    return(stRetValue_ui);
}
