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


#ifndef _DFC_INL_H
#define _DFC_INL_H

#ifndef DFC_CTLDISBLLAYOUT_SY
  #error >>>> 'DFC_CTLDISBLLAYOUT_SY' undefined!
#endif
#ifndef DFC_CTLMSKBYTES_SY
  #error >>>> 'DFC_CTLMSKBYTES_SY' undefined!
#endif
#ifndef DFC_DISBLMSKBYTES_SY
  #error >>>> 'DFC_DISBLMSKBYTES_SY' undefined!
#endif

#if (DFC_CTLDISBLLAYOUT_SY == 1)
    #ifndef DFC_CALPRMSTATDISBLMSK_SC
      #error >>>> 'DFC_CALPRMSTATDISBLMSK_SC' undefined!
    #endif
#endif

#ifndef DSMCONF_SUPGLBDISBLMSK
    #error >>>> 'DSMCONF_SUPGLBDISBLMSK' undefined!
#endif

#ifndef DSMCONF_SUPGLBCTLMSK
    #error >>>> 'DSMCONF_SUPGLBCTLMSK' undefined!
#endif

#ifndef DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC
    #error >>>> 'DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC' undefined!
#endif

 /*
 ***************************************************************************************************
 * Inclusions
 ***************************************************************************************************
 */
#if (DSMCONF_SUPGLBDISBLMSK == 1)
#include "dfes_inl.h"         /* to access DFES_GetFltClsStatDisbl    */
#endif

#if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
/* Further includes are required for function DFC_IsUncfmdLimReachd since dfc_inl.h is included */
/* in C-Files which are not including all required DFC and DDRC headers */
#include "ddrc_prot.h"        /* to access DDRC constants             */
#include "dfes_inl.h"         /* to access DFES_GetSdwDebLimit        */
#endif

 /*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * inline function to get control mask DFC_CtlMsk
 *
 * \param      fault check number
 * \return     control mask from calibration parameter
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
#pragma inline (DFC_GetCtlMsk)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( uint DFC_GetCtlMsk(uint numCheck) )
#else
static uint DFC_GetCtlMsk(uint numCheck)
#endif
{
#if (DSMCONF_SUPGLBCTLMSK == 1)
    /* select global parameter independent from fault check number */

    PARAM_UNUSED(numCheck);
 #if (DFC_CTLDISBLLAYOUT_SY == 0)
    return (uint)(DFC_CtlMsk_C);
 #else
    return (uint)(DFC_CtlMsk2_C);
 #endif

#else
    /* get control mask from fault check specific calibration parameter */

 #if (DFC_CTLDISBLLAYOUT_SY == 0)
    const uint16 * DFC_adCtlMsk;
    /* MISRA RULE 45 VIOLATION: pointer cast required to convert calibration structure -> array */
    DFC_adCtlMsk = &(DFC_CtlMsk.DFC_Unused_C);
 #else
  #if (DFC_CTLMSKBYTES_SY == 2)
    const uint16 * DFC_adCtlMsk;
    /* MISRA RULE 45 VIOLATION: pointer cast required to convert calibration structure -> array */
    DFC_adCtlMsk = &(DFC_CtlMsk2.DFC_Unused_C);
  #elif (DFC_CTLMSKBYTES_SY == 1)
    const uint8 * DFC_adCtlMsk;
    /* MISRA RULE 45 VIOLATION: pointer cast required to convert calibration structure -> array */
    DFC_adCtlMsk = &(DFC_CtlMsk2.DFC_Unused_C);
  #endif
 #endif
    return (uint)DFC_adCtlMsk[numCheck];
#endif
}



/**
 ***************************************************************************************************
 * inline function to get disable mask DFC_DisblMsk
 *
 * \param      fault check number
 * \return     disable state from calibration parameter
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
#pragma inline (DFC_GetDisblMsk)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( uint32 DFC_GetDisblMsk(uint numCheck) )
#else
static uint32 DFC_GetDisblMsk(uint numCheck)
#endif
{
#if (DSMCONF_SUPGLBDISBLMSK == 1)
    /* select global parameter independent from fault check number */
    uint32 dfesClsDisable;

    dfesClsDisable = 0;

    if (DFES_GetFltClsStatDisbl(numCheck))
    {
        dfesClsDisable = (uint32)DFC_DISBL_MSK_DFC_UNUSED_MSK;
    }

 #if (DFC_CTLDISBLLAYOUT_SY == 0)
    return ( ((uint32)(DFC_DisblMsk_C))
 #else
    return ( ((uint32)(DFC_DisblMsk2_C))
 #endif /* DFC_CTLDISBLLAYOUT_SY */

 #if (DSM_DISBLGRPSIZE_SY > 0)
           | ((DSMAppl_GetStDFCDisbl(numCheck) > 0) ?
                    ((uint32)(DFC_DISBL_MSK_DFC_UNUSED_MSK)) : ((uint32)0))
 #endif
           | (dfesClsDisable)
           );

#else
    /* get control mask from fault check specific calibration parameter */

 #if (DFC_CTLDISBLLAYOUT_SY == 0)
    const uint16 * DFC_adDisblMsk;
    /* MISRA RULE 45 VIOLATION: pointer cast required to convert calibration structure -> array */
    DFC_adDisblMsk = &(DFC_DisblMsk.DFC_Unused_C);
 #else

  #if (DFC_CALPRMSTATDISBLMSK_SC == 1)
      #if (DFC_DISBLMSKBYTES_SY == 4)
        uint32 DFC_cmpltDisblMsk;
        DFC_cmpltDisblMsk = DFC_adDisblMsk[numCheck];
        SrvB_PutBitU32(&DFC_cmpltDisblMsk, DFC_DISBL_MSK_DFC_UNUSED_POS, (uint32)(DFC_adStaticDisblMsk[numCheck]&(0x1<<DFC_STAT_DISBL_MSK_DFC_UNUSED_POS)));
      #elif (DFC_DISBLMSKBYTES_SY == 2)
        uint16 DFC_cmpltDisblMsk;
        DFC_cmpltDisblMsk = DFC_adDisblMsk[numCheck];
        SrvB_PutBitU16(&DFC_cmpltDisblMsk, DFC_DISBL_MSK_DFC_UNUSED_POS, (uint32)(DFC_adStaticDisblMsk[numCheck]&(0x1<<DFC_STAT_DISBL_MSK_DFC_UNUSED_POS)));
      #elif (DFC_DISBLMSKBYTES_SY == 1)
        uint8 DFC_cmpltDisblMsk;
        DFC_cmpltDisblMsk = DFC_adDisblMsk[numCheck];
        SrvB_PutBitU8(&DFC_cmpltDisblMsk, DFC_DISBL_MSK_DFC_UNUSED_POS, (uint32)(DFC_adStaticDisblMsk[numCheck]&(0x1<<DFC_STAT_DISBL_MSK_DFC_UNUSED_POS)));
      #endif
  #endif /* DFC_CALPRMSTATDISBLMSK_SC */

 #endif /* DFC_CTLDISBLLAYOUT_SY */

 #if (DFC_CTLDISBLLAYOUT_SY == 1)
    #if (DFC_CALPRMSTATDISBLMSK_SC == 1)
        return ((uint32)DFC_cmpltDisblMsk
        #if (DSM_DISBLGRPSIZE_SY > 0)
           | ((DSMAppl_GetStDFCDisbl(numCheck) > 0) ?
                    ((uint32)(DFC_DISBL_MSK_DFC_UNUSED_MSK)) : ((uint32)0))
        #endif
           );
    #else
        return ( ((uint32)DFC_adDisblMsk[numCheck])
        #if (DSM_DISBLGRPSIZE_SY > 0)
           | ((DSMAppl_GetStDFCDisbl(numCheck) > 0) ?
                    ((uint32)(DFC_DISBL_MSK_DFC_UNUSED_MSK)) : ((uint32)0))
        #endif
           );
    #endif
 #else
    return ( ((uint32)DFC_adDisblMsk[numCheck])
    #if (DSM_DISBLGRPSIZE_SY > 0)
       | ((DSMAppl_GetStDFCDisbl(numCheck) > 0) ?
                ((uint32)(DFC_DISBL_MSK_DFC_UNUSED_MSK)) : ((uint32)0))
    #endif
       );
 #endif

#endif /* DSMCONF_SUPGLBDISBLMSK */
}


#if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
/**
 ***************************************************************************************************
 * inline function to check if debounce counter value has reached or exceeded unconfirmed limit
 *  (== DFES shadow limit)
 *
 * \param      ddrc status containing counter to check
 * \param      fault check number
 * \return     TRUE if unconfirmed limit (shadow limit) is reached or exceeded, FALSE if not
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
#pragma inline (DFC_IsUncfmdLimReachd)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( bool DFC_IsUncfmdLimReachd(uint32 stDdrc, uint numCheck) )
#else
static bool DFC_IsUncfmdLimReachd(uint32 stDdrc, uint numCheck)
#endif
{
    uint32 ctDeb;       /* Debounce Counter Value */
    uint32 ctLimit;     /* Calibrated debounce limit for fault debouncing */
    uint8  ctDebScaled; /* Debounce Counter Value scaled to a range of 0-15 */
    bool   stReturn;

    /* Initialize return value */
    stReturn = FALSE;

    /* Check for large or small debounce method */
    if(numCheck < DSM_ctCfgPreDebEvntUDMax)
    {
        /* 32 bit Ram access */

        /* Get debounce counter value */
        ctDeb = GetDebTi(stDdrc);

        /* Is debounce counter currently active */
        if (ctDeb != DSM_CHECK_DEB_TI_MAX)
        {
            /* Get calibrated debounce limit for fault debouncing */
            /* This could already be done in common path before the division in 32 and 16 bit access */
            /* but it will be done here to speed up the break condition if debounce counter is       */
            /* not active for calls during init and reinit phase.                                    */
            ctLimit = GetDebToDef(numCheck);

            /* Check if conversion is required */
            if((numCheck < DSM_ctCfgPreDebTiMax)||((numCheck >= DSM_ctCfgPreDebEvntMax)&&(numCheck < DSM_ctCfgPreDebTiUDMax)))
            {
                /* limit conversion for time debouncings */
                ctLimit = DSMDRC_CnvCal2Res(ctLimit);
            }

            /* avoid division by zero and scale up to avoid rounding problems */
            if (ctLimit < 1)
            {
                ctLimit = 1;
            }

            /* Scale debounce counter value to a range between 0 and 15 */
            ctDebScaled = (uint8)((ctDeb * (uint32)DSM_ST_CHECK_ST_FAULT_MAX) / ctLimit);

            /* Check if unconfirmed limit (shadow limit) is reached or exceeded */
            if (ctDebScaled >= DFES_GetSdwDebLimit(numCheck))
            {
                /* Set return value */
                stReturn = TRUE;
            }
        }
        else
        {
            /* Debounce counter is not active. This might mean LDF is reached, but this function will */
            /* return FALSE in this case, because currently the counter is not equal or greater to    */
            /* the shadow limit */
        }
    }
    else if(numCheck < DSM_ctCfgPreDebEvntSmMax)
    {
        /* 16 bit Ram access */

        /* Get debounce counter value */
        ctDeb = GetDebSmTi(stDdrc);

        /* Is debounce counter currently active */
        if (ctDeb != DSM_CHECK_DEBSM_TI_MAX)
        {
            /* Get calibrated debounce limit for fault debouncing */
            /* This could already be done in common path before the division in 32 and 16 bit access */
            /* but it will be done here to speed up the break condition if debounce counter is       */
            /* not active for calls during init and reinit phase.                                    */
            ctLimit = GetDebToDef(numCheck);

            if((numCheck < DSM_ctCfgPreDebTiUDSmMax)||((numCheck >= DSM_ctCfgPreDebEvntUDSmMax)&&(numCheck < DSM_ctCfgPreDebTiSmMax)))
            {
                /* limit conversion for time debouncings */
                ctLimit  = DSMDRC_CnvCal2SmRes(ctLimit);
            }

            /* avoid division by zero and scale up to avoid rounding problems */
            if (ctLimit < 1)
            {
                ctLimit = 1;
            }

            /* Scale debounce counter value to a range between 0 and 15 */
            ctDebScaled = (uint8)((ctDeb * (uint32)DSM_ST_CHECK_ST_FAULT_MAX) / ctLimit);

            /* Check if unconfirmed limit (shadow limit) is reached or exceeded */
            if (ctDebScaled >= DFES_GetSdwDebLimit(numCheck))
            {
                /* Set return value */
                stReturn = TRUE;
            }
        }
        else
        {
            /* Debounce counter is not active. This might mean LDF is reached, but this function will */
            /* return FALSE in this case, because currently the counter is not equal or greater to    */
            /* the shadow limit */
        }
    }
    else
    {
        /* Native or NO-DEBOUNCE DFC */

        /* This part should never be reached. The function was called with an invalid combination */
        /* of a DDRC status and a Native or NO-DEBOUNCE DFC number                                */
    }

    return stReturn;
}
#endif


#endif /* _DFC_INL_H */
