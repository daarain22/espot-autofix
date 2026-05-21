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
 *              DSM - predebouncing of fault checks: function switch.
 *
 * \scope       API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"       /* Project definitions                                                */
#include "ddrc_inf.h"

#ifndef DDRC_DTRFRZINFHEALDEB_SY
  #error >>>> 'DDRC_DTRFRZINFHEALDEB_SY' undefined!
#endif

#ifndef DDRC_DTRUPDSUP_SY
  #error >>>> 'DDRC_DTRUPDSUP_SY' undefined!
#endif

/*
 ***************************************************************************************************
 * intermediate functions for handling of constant paramters for function pointer table
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Handle no debounce or native debounced check via this call.
 *
 *  Evaluate the tested attributes, if automatic testing, set allways to tested. set debounce
 *  level to 0 or 15 according to fault status, then call direct native interface
 *
 * \param            CName = Name of fault check = reference constant of DSM_DFCType
 * \param            stResult = defect status 0 - 15 (0 ok, 15 defect, >8 FCM entry)
 * \param            stAttrib = tested recognition behaviour, test conditions
 * \param            tiDiff = time difference since last call in us
 * \return           debounce state (Bit0 = preliminary defect, Bit1 = finally defect,
 *                                   Bit2 = preliminary healed, Bit 3 = tested)
 * \seealso          DSM-API Description
 * \usedresources    status word in status array of fault check
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_DebNative
    (
        DSM_DFCType CName /* Reference for Check */
      , uint        stResult
      , uint        stAttrib
      , uint32      tiDiff
    )
{
    uint    stTst;
    uint    stReturn;

    /* handle unused time difference parameter to avoid warning, paramter is necessary to have
       the same set of paramters for all debouncing functions and to make the function switch
       simple and quick */
    PARAM_UNUSED(tiDiff);


    stReturn = 0u;  /* init to no fault not tested */

    /* handle tested recognition */
    if((stAttrib & DSM_ATTR_NON_AUTO) > 0u)
    {               /* non automatic recognition, take the handled result */
        stTst = (((stAttrib & DSM_ATTR_TESTED) > 0u) ? 1u : 0u);
        if(stTst > 0u)
        {           /* take the tested state from attributes */
            stReturn = DSM_ST_DEB_TST_MSK;
        }
    }
    else
    {               /* Automatic recognition ; this means for no debouncing allways set tested    */
        stTst = 1u;
        stReturn = DSM_ST_DEB_TST_MSK;
    }

    if((stAttrib & DSM_ATTR_NON_REPORT) == 0u)
    {
        DSM_RepCheck(  CName
                 , stResult
                 , stTst
                     /* if stResult > 7 report debounce value 15 */
                 , ((stResult > 7u) ? DSM_DEBOUNCE_PERCENT_100 : DSM_DEBOUNCE_PERCENT_00)
                 , stAttrib);

        #if (DDRC_DTRUPDSUP_SY > 0)
        /* calculate DTR update; tested set AND no disable active */
        /* debouncing cannot be active and no infinite debouncing possible */
        if (  ((stReturn & DSM_ST_DEB_TST_MSK) > 0)
            &&((DSM_GetDFCDisblSt(CName.id) &
                    (DSM_ST_DFC_DYN_DISBL_MSK|DSM_ST_DFC_STAT_DISBL_MSK|DSM_ST_DFC_FLTCLS_DISBL_MSK)) == 0 )
            )
        {
            stReturn |= DSM_ST_DEB_DTR_MSK;
        }
        #endif

    }
    /* generate return value */
    if(stResult > 7u)
    {
        stReturn |= DSM_ST_DEB_DEFECT_MSK;
    }

    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
