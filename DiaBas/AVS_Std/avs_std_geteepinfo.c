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
 * Avs_GetEepInfo - Returns Eep block index, offset and length for a given Id
 *
 * The function returns information for a given Id, concerning Eep block index, offset and length.
 * This function is only applicable to adjustment values, which are non-volatile, because only
 * for this values Eep properties exist. Volatile adjustment values are not represented by
 * Eep and can therefore not be used with this function.
 *
 * \param          AVS_Id_t            idAvs         - Adjustment value which should be set
 * \param          Avs_EepInfo_t*  Avs_EepInfoStruct_s  - Pointer to structure of Eep-infos
 * \return         uint            stRetValue_ui        - State of order
 * \retval         AVS_SUCCEEDED    - Eep Infos are successfully written to structure
 * \retval         AVS_ERROR        - 0,0,0 has been written to structure
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__avs__LowSpeed__START

AVS_Return_t Avs_GetEepInfo(AVS_Id_t idAvs, Avs_EepInfo_t* Avs_EepInfoStruct_s)
{
    /*
    ************************************************************************************************
    * Local - Variables
    ************************************************************************************************
    */

    AVS_Return_t  stRetValue_ui; /* Return value of this function.                                   */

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
       /* Copy block index, offset and length to the given structure */

        (*Avs_EepInfoStruct_s).xBlkIdx_u16  = Avs_AdjValCfgTab_cs[idAvs].xBlkIdx_u16;
        (*Avs_EepInfoStruct_s).xOfs_u16     = Avs_AdjValCfgTab_cs[idAvs].xOfs_u16;
        (*Avs_EepInfoStruct_s).numBytes_u16 = Avs_AdjValCfgTab_cs[idAvs].numBytes_u16;

        stRetValue_ui = AVS_SUCCEEDED;
    }
    else
    {
        (*Avs_EepInfoStruct_s).xBlkIdx_u16  = 0;
        (*Avs_EepInfoStruct_s).xOfs_u16     = 0;
        (*Avs_EepInfoStruct_s).numBytes_u16 = 0;

        stRetValue_ui = AVS_ERROR;
    }
    return(stRetValue_ui);
}

__PRAGMA_USE__CODE__avs__LowSpeed__END
