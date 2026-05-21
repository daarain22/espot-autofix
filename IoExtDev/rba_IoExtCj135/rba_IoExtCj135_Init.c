/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtCj135
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135.h"
#include "rba_IoExtCj135_Prv.h"

#if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0)

/**
 **********************************************************************************************************************
 * local static variables
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H

static VAR(rba_IoExtCj135_ConfigType, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_PBidx_u32;

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_CODE_SLOW
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 * Setup post build selectable pointer
 *
 * \param        PBidx_pcu32      Selected post build index
 * \return     - none
 **********************************************************************************************************************
 */

FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Init(P2CONST(rba_IoExtCj135_ConfigType, AUTOMATIC, RBA_IOEXTCJ135_APPL_CONST) PBidx_pcu32)
{
    uint8 idxDev_u8 = 0;

    if(PBidx_pcu32 != NULL_PTR)
    {
        /* copy post build index */
        rba_IoExtCj135_PBidx_u32 = (uint32)(*PBidx_pcu32);

        /* check if post build index is valid */
        if(  (rba_IoExtCj135_PBidx_u32 < (uint32)(RBA_IOEXTCJ135_NUM_PB))
           &&(rba_IoExtCj135_PBidx_u32 > (uint32)0)
          )
        {
            /* check for re-init */
            if(  (rba_IoExtCj135_Pb_pcst != NULL_PTR)
               &&(rba_IoExtCj135_Pb_pcst->numDev_cu8 != 0)
              )
            {
                /* set system state post build init failure */
                rba_IoExtCj135_SysState_en = RBA_IOEXTCJ135_SYS_PBINITFAIL_E;
                /* set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_INIT,RBA_IOEXTCJ135_E_REINIT,idxDev_u8)
            }
            else
            {
                /* set up config set */
                rba_IoExtCj135_Pb_pcst = &rba_IoExtCj135_Pb_cast[rba_IoExtCj135_PBidx_u32];
                /* set system state power on */
                rba_IoExtCj135_SysState_en = RBA_IOEXTCJ135_SYS_PWR_ON_E;
                /* initialise this value */
                rba_IoExtCj135_RstCtrl_en = RBA_IOEXTCJ135_RST_NONE_E;
                /* set reset request for configured devices */
                for(idxDev_u8 = 0; idxDev_u8 < rba_IoExtCj135_Pb_pcst->numDev_cu8; idxDev_u8++)
                {
                    /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
                    rba_IoExtCj135_SetBit_u16( rba_IoExtCj135_RstCtrl_en
                                              ,((uint16)RBA_IOEXTCJ135_RST_INI_0_E << (uint16)idxDev_u8)
                                             );
                }
            }
        }
        else
        {
            /* set up config set */
            rba_IoExtCj135_Pb_pcst = &rba_IoExtCj135_Pb_cast[0];
            /* mark PB data set selection invalid */
            rba_IoExtCj135_PBidx_u32 = 0;
            /* set system state post build init failure */
            rba_IoExtCj135_SysState_en = RBA_IOEXTCJ135_SYS_PBINITFAIL_E;
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_INIT,RBA_IOEXTCJ135_E_PARAM_RANGE,idxDev_u8)
        }
    }
    else
    {
        /* set up config set */
        rba_IoExtCj135_Pb_pcst = &rba_IoExtCj135_Pb_cast[0];
        /* mark PB data set selection invalid */
        rba_IoExtCj135_PBidx_u32 = 0;
        /* set system state post build init failure */
        rba_IoExtCj135_SysState_en = RBA_IOEXTCJ135_SYS_PBINITFAIL_E;
        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_INIT,RBA_IOEXTCJ135_E_PARAM_NULL,idxDev_u8)
    }
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE_SLOW
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE_SLOW
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 * This function checks, if the post-build config set identified by the input pointer parameter is the active one
 *
 * \param        PBidx_pcu32      Pointer referring to a post-build config set.
 *
 * \return       E_OK      Post-build config set identified by the input pointer is identical to the active config set.
 *               E_NOT_OK  Post-build config set identified by the input pointer is not identical to the active config set
 *                         or is a NULL_PTR.
 **********************************************************************************************************************
 */

FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_MoInitCheck(P2CONST(rba_IoExtCj135_ConfigType, AUTOMATIC, RBA_IOEXTCJ135_APPL_CONST) PBidx_pcu32)
{
    Std_ReturnType retVal = E_NOT_OK;

    if (NULL_PTR == PBidx_pcu32)
    {
        retVal = E_NOT_OK; // input pointer is a NULL pointer
    }
    else if (*PBidx_pcu32 >= (uint32)RBA_IOEXTCJ135_NUM_PB)
    {
        retVal = E_NOT_OK; // index is higher than number of configured config sets
    }
    else if (&rba_IoExtCj135_Pb_cast[*PBidx_pcu32] != rba_IoExtCj135_Pb_pcst)
    {
        retVal = E_NOT_OK; // input pointer is different to active post-build pointer
    }
    else
    {
        retVal = E_OK;     // input pointer is identical to active post-build pointer
    }

    return retVal;
}

#define  RBA_IOEXTCJ135_STOP_SEC_CODE_SLOW
#include RBA_IOEXTCJ135_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/*! @} */
