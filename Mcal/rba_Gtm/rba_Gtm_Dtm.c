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
</RBHead>*/

/**
 ***************************************************************************************************
 * \file
 ***************************************************************************************************
 */

/**
 * \addtogroup rba_Gtm
 *  @{
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_Gtm.h"
#include "rba_Gtm_Cfg_Prv.h"


#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
/*
 * Interface rba_Gtm_GetAtomDtmIdx(), see FS documentation for details
 */
Std_ReturnType rba_Gtm_GetAtomDtmIdx (rba_Gtm_AtomId_ten const idChan_cen,
                                      uint8*             const ptrDtmIdx_cpu8,
                                      uint8*             const ptrChIdx_cpu8)
{
#if (RBA_GTM_REVISION > 300)
    Std_ReturnType xRet = E_NOT_OK;
    uint8          idxDtm_u8;
    uint8          idxCh_qu8;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        // get data from look-up table
        idxDtm_u8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxDtm_u8;
        idxCh_qu8   = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxDtmCh_u8;
        // check for valid channel index (< 0xFF!)
        if ( (idxDtm_u8 < 255) && (idxCh_qu8 < 255) )
        {
            *ptrDtmIdx_cpu8 = (uint8)idxDtm_u8;      // write DTM module index
            *ptrChIdx_cpu8  = (uint8)idxCh_qu8;      // write DTM channel index
            xRet            = E_OK;                  // set status
        }
    }
    return xRet;
#else
    (void)idChan_cen;
    *ptrDtmIdx_cpu8 = 0;
    *ptrChIdx_cpu8  = 0;
    return E_NOT_OK;
#endif
}

/*
 * Interface rba_Gtm_GetDtmTomIdx(), see FS documentation for details
 */
Std_ReturnType rba_Gtm_GetDtmTomIdx (rba_Gtm_TomId_ten const idChan_cen,
                                     uint8*            const ptrDtmIdx_cpu8,
                                     uint8*            const ptrChIdx_cpu8)
{
#if (RBA_GTM_REVISION > 300)
    Std_ReturnType xRet = E_NOT_OK;
    uint8          idxDtm_u8;
    uint8          idxCh_qu8;
    // check for valid TOM short name
    if ( idChan_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        // get data from look-up table
        idxDtm_u8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxDtm_u8;
        idxCh_qu8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxDtmCh_u8;
        // check for valid channel index (< 0xFF!)
        if ( (idxDtm_u8 < 255) && (idxCh_qu8 < 255) )
        {
            *ptrDtmIdx_cpu8 = (uint8)idxDtm_u8;      // write DTM module index
            *ptrChIdx_cpu8  = (uint8)idxCh_qu8;      // write DTM channel index
            xRet            = E_OK;                  // set status
        }
    }
    return xRet;
#else
    (void)idChan_cen;
    *ptrDtmIdx_cpu8 = 0;
    *ptrChIdx_cpu8  = 0;
    return E_NOT_OK;
#endif
}
#define RBA_GTM_STOP_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"


/** @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
