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
#include "dfes_inf.h"

/**
 ***************************************************************************************************
 * Clear the entry selected by the parameter.
 *
 * The assigned DFC index is written into the order buffer and the clear task is started.
 *
 * This function uses the DFC as parameter, because so there is no risk to delete the wrong
 * entry if the entry is replaced during the runtime of the
 * clear task or during the call of this function.
 *
 * \param       idxDFC = index of the DFC to clear.
 * \return      0 if entry index was not valid or order buffer is busy, else 1
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_ClrEntry(uint      idxDFC)
{
    uint stReturn;


    stReturn = 0;

    /* only for valid path numbers */
    if(idxDFC < (uint)DSM_ctCfgDFCMax)
    {
        /* 1st) reserve DFES_stClearOrder */
        DSM_LCK_START();
        if(DFES_stClearOrder == (uint16)DFES_CLEAR_IDLE)
        {
            DFES_stClearOrder = (uint16) idxDFC;
            stReturn = 1;
        }
        DSM_LCK_END();

        if (stReturn)
        {
            /* 2nd) add transition request */
            DSMAUX_AddTranReq(DSM_TRAN_CLEAR);

            /* DSMAUX_Clear_Proc() will process the clearing */
        }
    }
    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Clear all DFES entries.
 *
 * The order to clear all visible entries is written into the order buffer. Only
 * visible entries will be deleted.
 *
 * \return       0 if order buffer is already busy, else 1 = order started successfully
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_VisClr(uint clsMsk, uint stMsk)
{
    uint stReturn;


    stReturn = 0;

    /* 1st) reserve DFES_stClearOrder */
    DSM_LCK_START();
    if(DFES_stClearOrder == (uint16)DFES_CLEAR_IDLE)
    {
        DFES_stClearOrder = DFES_CLEAR_ALL;
        stReturn = 1;
    }
    DSM_LCK_END();

    if (stReturn)
    {
        /* store the visibility masks, before clear processing can run */
        DFES_mskClrClsVis = (uint16) clsMsk;
        DFES_mskClrStVis = (uint16) stMsk;

        /* 2nd) add transition request */
        DSMAUX_AddTranReq(DSM_TRAN_CLEAR);

        /* DSMAUX_Clear_Proc() will process the clearing */
    }
    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Clear all DFES entries and initialize error memory
 *
 * The order to clear and initialize the error memory is written into the order buffer.
 *
 * \return       0 if order buffer is already busy, else 1 = order started successfully
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_ClrAllAndInit(uint code)
{
    uint stReturn;

    stReturn = 0;

    if(code == DFES_CLR_USE_EOL_ONLY)
    {
        /* 1st) reserve DFES_stClearOrder */
        DSM_LCK_START();
        if(DFES_stClearOrder == (uint16)DFES_CLEAR_IDLE)
        {
        #if (DFES_EOLCLR_SY == 0)
            /* Set clear order to clear visible entries */
            DFES_stClearOrder = DFES_CLEAR_ALL;
        #else
            /* set clear order state for clear task */
            DFES_stClearOrder = DFES_CLEAR_ALL_INIT;
        #endif
            stReturn = 1;

        }
        DSM_LCK_END();

        if (stReturn)
        {
#if (DFES_EOLCLR_SY == 0)
            /* End of line clear feature is not supported. So setting the visibility filter here is
               required as the DFES_CLEAR_ALL marks only the visible entries as ERASED */
            /* set the visibility, before clear processing can run */
            DFES_mskClrClsVis = DFES_VIS_CLS_ALL;
            DFES_mskClrStVis = DFES_VIS_ST_ALL;
#endif

            /* 2nd) add transition request */
            DSMAUX_AddTranReq(DSM_TRAN_CLEAR);

            /* DSMAUX_Clear_Proc() will process the clearing */
        }
    }
    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
