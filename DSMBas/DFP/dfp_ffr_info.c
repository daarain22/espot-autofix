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


/**
 ***************************************************************************************************
 * \moduledescription
 *             DSM - Legacy interface: Get freeze frame values from DFES entry
 *
 *
 * \scope      API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfp_inf.h"


/*
 ***************************************************************************************************
 * Interface functions
 ***************************************************************************************************
 */

/****************************************************************
        SUPPORT FOR SIMILAR CONDITIONS

        using the DFC interface functions

****************************************************************/

/**
 ***************************************************************************************************
 * Exists an entry for a given fault path type in DFES?
 *
 * Exists an DFES entry.
 *
 * param            fault path number
 * param            fault type (0..3)
 * \return          boolean - exists an entry in DFES?
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */


__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool DSM_getFcmFrzExists(DfpType numPath, uint8 ctTyp)
{

    bool        retVal;
    DSM_DFCType CName;
    
    retVal = FALSE;
    /* check out of bounds input arguments */
    if ((ctTyp < 4u) && (numPath < DSM_ctCfgDFPMax))
    {
        /* get the assigned check number for type */
        CName.id = DSM_DfpToDFC[((uint)numPath * 4u) + (uint)ctTyp];

        retVal = DSM_DfcGetFcmFrzExists(CName);
    }
    return (retVal);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * Returns freeze frame engine speed value from fault entry
 *
 * Returns PID 0C value (engine speed in freeze frame quantisation) from entry specified by
 * fault path and fault type - returns 0 if no valid entry.
 *
 * param            fault path number
 * param            fault type (0..3)
 * \return          uint16 - PID 0C value of freeze frame (Engine Speed)
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 DSM_getFcmEngineSpeedP0C(DfpType numPath, uint8 ctTyp)
{

    DSM_DFCType CName;
    uint16      ret_val;
    
    ret_val = 0;

    /* check out of bounds input arguments */
    if ((ctTyp < 4u) && (numPath < DSM_ctCfgDFPMax))
    {
        /* get the assigned check number for type */
        CName.id = DSM_DfpToDFC[((uint)numPath * 4u) + (uint)ctTyp];

        ret_val = (uint16) DSM_DfcGetFcmEngineSpeedP0C(CName);
    }
    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Returns freeze frame load value from fault entry
 *
 * Returns PID 04 value (load value in freeze frame quantisation) from entry specified by
 * fault path and fault type - returns 0 if no valid entry.
 *
 * param            fault path number
 * param            fault type (0..3)
 * \return          uint8 - PID 04 value of freeze frame (load value)
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_getFcmLoadCondP04(DfpType numPath, uint8 ctTyp)
{

    DSM_DFCType CName;
    uint8       ret_val;

    ret_val = 0;

    /* check out of bounds input arguments */
    if ((ctTyp < 4u) && (numPath < DSM_ctCfgDFPMax))
    {
        /* get the assigned check number for type */
        CName.id = DSM_DfpToDFC[((uint)numPath * 4u) + (uint)ctTyp];

        ret_val = (uint8) DSM_DfcGetFcmLoadCondP04(CName);        
    }
    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * Returns freeze frame coolant temperature value from fault entry
 *
 * Returns PID 05 value (coolant temperature in freeze frame quantisation) from entry specified by
 * fault path and fault type - returns 0 if no valid entry.
 *
 * param            fault path number
 * param            fault type (0..3)
 * \return          uint8 - PID 05 value of freeze frame (coolant temperature)
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_getFcmCoolTempP05(DfpType numPath, uint8 ctTyp)
{

    DSM_DFCType CName;
    uint8       ret_val;

    ret_val = 0;

    /* check out of bounds input arguments */
    if ((ctTyp < 4u) && (numPath < DSM_ctCfgDFPMax))
    {
        /* get the assigned check number for type */
        CName.id = DSM_DfpToDFC[((uint)numPath * 4u) + (uint)ctTyp];

        ret_val = (uint8) DSM_DfcGetFcmCoolTempP05(CName);
    }
    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
