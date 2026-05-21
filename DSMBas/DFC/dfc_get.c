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
 *  DSM Native fault check interface implementation.
 *
 *  This function gets the actual check status from the status array.
 *
 * \scope           API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* no configuration headers are allowed here, because the lib can't be adopted to them             */
#include "common.h"         /* Project definitions                                              */
#include "dfc_inf.h"



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Interface function for query of the DFC status
 *
 * The external DFC status is build up from internal DFC status.
 *
 * \param            Name of check
 * \return           The uint16 Statusvalue
 * \retval           -
 * \seealso          Software API description
 * \usedresources    nothing
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
DSM_SFCType DSM_GetCheckStatus(DSM_DFCType CName )         /* Reference to check                  */
{
    uint stCheckInt; /* local buffer for intern fault check state */
    uint stCheckExt; /* local buffer for extern fault check state */
    uint stMem;
    uint stFinal;
    uint32  stClbDisblMsk;  /* buffer for DFC specific disable mask (application value)       */
    uint16  numChk;         /* buffer for check number                                        */


    numChk = CName.id;
    /* get DFC specific mask with relevant disable conditions (calibration value) */
    stClbDisblMsk = DFC_GetCtlDisableMsk(numChk);

    if (  (numChk != 0u)
        /* ignore reports from static unused DFCs completely */
        &&(!SrvB_GetBit(stClbDisblMsk, DFC_DISBL_MSK_DFC_UNUSED_POS))
       )
    {
        DSM_LCK_START();
        /* (stDFC + stMem) consistency is necessary */
        stCheckInt = (uint)DFC_st[CName.id];
        stMem   = DFC_GetStMem(CName.id);
        /* (stDFC + stFinal) consistency is at least assured for changes by reInit / clear */
        stFinal = DFC_GetStFinal(CName.id);
        DSM_LCK_END();

        /* copy fault level */
        /* 00 -> 0000 */
        /* 01 -> 0100 */
        /* 10 -> 1000 */
        /* 11 -> 1111 */
        stCheckExt = (stCheckInt & DSM_ST_CHECK_INT_FAULT_MSK) << 2;
        if (stCheckExt == 12u)
        {
            stCheckExt = 15u;
        }

        /* LDF (last debounced fault state) */
        if ((stCheckInt & DSM_ST_CHECK_INT_LDF_MSK) != 0u)
        {
            stCheckExt |= (   DSM_ST_CHECK_ST_LDF_MSK
                            | (DSM_DEBOUNCE_PERCENT_100 << DSM_ST_CHECK_ST_DEB_POS) );
        }

        if ((stCheckInt & DSM_ST_CHECK_INT_DA_MSK) != 0u)
        {
            /* DA = 1 -> debounce level = 50% */
            stCheckExt &= (DSM_SFCType)(~(DSM_DEBOUNCE_PERCENT_100 << DSM_ST_CHECK_ST_DEB_POS));
            stCheckExt |= (DSM_DEBOUNCE_PERCENT_50 << DSM_ST_CHECK_ST_DEB_POS);
        }


        /* test since clear, DFC_st part without PID01 interpretation */
        if ((stCheckInt & DSM_ST_CHECK_INT_TSC_MSK) != 0u)
        {
            stCheckExt |= DSM_ST_CHECK_ST_TSC_MSK;
        }

        /* mem flag */
        if (stMem != 0u)
        {
            stCheckExt |= DSM_ST_CHECK_ST_MEM_MSK;
        }

        /* run flag not supported */

        /* FSC (fault since clear) */
        if ((stCheckInt & DSM_ST_CHECK_INT_FSC_MSK) != 0u)
        {
            stCheckExt |= DSM_ST_CHECK_ST_FSC_MSK;
        }

        /* test status */
        if ((stCheckInt & DSM_ST_CHECK_INT_TST_MSK) != 0u)
        {
            stCheckExt |= DSM_ST_CHECK_ST_TST_MSK;
        }

        /* latency flag not supported */

        /* final status */
        if (stFinal != 0u)
        {
            stCheckExt |= DSM_ST_CHECK_ST_FINAL_MSK;
        }
    }
    else
    {
        /* create an artificial return value for static unused DFCs */
        stCheckExt = (DSM_SFCType) (  DSM_ST_CHECK_ST_TSC_MSK /* tested since clear*/
                                    | DSM_ST_CHECK_ST_TST_MSK /* tested flag       */
        );
    }

    return((DSM_SFCType)stCheckExt);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Interface function for query the number of supported DFCs
 *
 * get the number of supported DFCs. Therefore the internal constant DSM_ctCfgDFCMax
 * must be decremented by one
 *
 * \param            -
 * \return           number of DFCs
 * \retval           -
 * \seealso          Software API description
 * \usedresources    nothing
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_GetDFCNumber(void)
{
    return((uint)(DSM_ctCfgDFCMax - 1));
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
