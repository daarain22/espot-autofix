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
/**
 ***************************************************************************************************
 *  Get the elapsed time of predebouncing.
 *
 *  This function returns the elapsed time of the predbouncing.
 *  If no predebouncing is active 0 is returned. The scaling of the return value is us (to have
 *  a common interface for all time debouncings) For event debouncing the count is returned)
 *
 *  This function can not be used for checks with Mode NO_DEBOUNCE !!!
 *
 * \param            CName = Name of fault check = reference constant of DSM_DFCType
 * \retparam         tiDebDef = Value of the defect debounce time
 * \retparam         tiDebOk = Value of the healing debounce time
 * \return           time in us or counts for event debouncing
 * \seealso          DSM-API Description
 * \usedresources    timer value for debouncing of the check
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint32 DSM_GetDFCDebTmr
    (
        DSM_DFCType CName       /* Reference for Check                                            */
       ,uint32      *tiDebDef   /* return of defect debounce time                                 */
       ,uint32      *tiDebOk    /* return of ok debounce time                                     */
    )
{
    uint32  tiTimer;    /* local buffer for timer active status                                   */
    uint    stTstDeb;   /* local buffer for tested debouncing active                              */
    uint32  stLocal;    /* local buffer for the static ram value                                  */
    uint    numCheck;   /* local buffer for the check number                                      */
    uint32  stReturn;   /* local buffer for assembling of return value                            */
    uint    stDebMode;  /* local buffer for the assigned test mode (coded in check reference )    */
    uint    stLastRes;  /* debounced state                                                        */

    /* at the moment no correct counter handling. this will be added as soon as coding of debounce
       method in the upper id bits is available */
    numCheck = CName.id;
    stDebMode = CName.debmode;
    stReturn = 0;

    /* first extract information from static ram dependend on ram size (16 or 32 bit) */
    if(numCheck < (uint)DSM_ctCfgPreDebEvntUDMax)
    {
        /* 32 bit Ram access */

        /* get a copy of the 32 bit static Ram */
        stLocal = ctPreDeb(numCheck);

        /* get timer value */
        tiTimer = GetDebTi(stLocal);

        /* check if tested debouncing is active */
        stTstDeb = (uint) GetDebTstAct(stLocal);

        /* get the debounced state */
        stLastRes = (uint) GetDebLastRes(stLocal);

        if(    (stTstDeb == 0u)
            && (tiTimer != DSM_CHECK_DEB_TI_MAX)
          )
        {
            stReturn = tiTimer;

            /* if not tested debouncing active and timer is active */

            /* convert timer value to us resolution if it is not event debouncing */
            if((stDebMode & 0x01u) == 0u)
            {
                stReturn = DSMDRC_CnvDeb2usRes(tiTimer);
            }
        }
    }
    else
    {
        /* 16 bit Ram access */

        /* get a copy of the 16 bit static Ram */
        stLocal = ctPreDebSmall(numCheck);

        /* get timer value */
        tiTimer = GetDebSmTi((uint)stLocal);

        /* check if tested debouncing is active */
        stTstDeb = GetDebSmTstAct((uint)stLocal);

        /* get the debounced state */
        stLastRes = GetDebSmLastRes((uint)stLocal);

        if(    (stTstDeb == 0u)
            && (tiTimer != (uint32)DSM_CHECK_DEBSM_TI_MAX)
          )
        {
            stReturn = tiTimer;

            /* if not tested debouncing active and timer is active */

            /* convert timer value to us resolution if it is not event debouncing */
            /* Event debounce methods will have odd numbers as debounce reference number  */
            if((stDebMode & 0x01u) == 0u)
            {
                stReturn = DSMDRC_CnvDebSm2usRes(tiTimer);
            }
        }
    }

    /* return the debounce values */
    *tiDebDef = GetDebToDef(numCheck);
    *tiDebOk  = GetDebToOk(numCheck);

    /* convert timer value to us resolution if it is not event debouncing */
    /* Event debounce methods will have odd numbers as debounce reference number  */
    if((stDebMode & 0x01u) == 0u)
    {
        *tiDebDef = DSMDRC_CnvCal2usRes(*tiDebDef);
        *tiDebOk =  DSMDRC_CnvCal2usRes(*tiDebOk);
    }

    /* if up down debouncing correct assymetry factor */
    /* Debouncing methods are defined in ddrc_prot.h */
    if(    (stDebMode >  EVENT_IN_ROW)
        && (stDebMode <  TIME_IN_ROW_SMALL)
        && (stLastRes == 0u)
      )
    {
        stReturn /= (uint32)GetDebRatio(numCheck);
    }

    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
