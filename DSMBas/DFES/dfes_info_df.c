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
 *              DSM - fault event storage (fes) collect entry state information
 *                      for diagnostic function
 *
 * \scope       INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * This function is called by diagnostic functions (legacy interface) to get entry state info.
 *
 * This function generates the output information depending on entry state and calibration param.
 *
 * The access to the check number is not protected against preemptive interruption. Because of the
 * cyclic update a eventually inconsistency will last only for a short time.
 *
 * \param            idxFES    ( index of the fes entry which must be processed )
 * \return           output state of entry
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
InfoType DFES_GetInfoLine(uint idxFES)
{
    uint  stBufLamp;    /* buffer for lamp state of line */
    uint8 stEntry;      /* buffer for entry state        */
    InfoType rval;      /* result buffer */

    stBufLamp = (uint) DFES_OutLamps[idxFES];
    stEntry = SrvB_GetBitFieldU8(DFES_stEntry[idxFES]
                              ,DFES_ST_ENTRY_POS
                              ,DFES_ST_ENTRY_LEN);

    /* initialize return value */
    rval = 0;

    /* get current mil state (continous or blinking) */
    if ((stBufLamp & (uint)( DFES_ST_LAMP_OUT_MIL_BLINK              /* blinking mil  */
                             | DFES_ST_LAMP_OUT_MIL)) > 0u)          /* continous mil */
    {
        rval |= FCM_OUT_MIL_ON;
    }

    /* is entry currently tester visible (scatt bit) */
    if (DFES_IsVisible(idxFES,
                       DFES_VIS_CLS_OBD,
                       DFES_VIS_ST_SERVICE07|DFES_VIS_ST_SERVICE03,
                       DFES_VIS_FLT_NO))
    {
        rval |= FCM_OUT_SCATT;                       /* according to previous naming ...*/
        rval |= FCM_OUT_VAL_EVER;                    /* validator independent implementation */
    }


    /* according to entry state - mil on? (independent from mil relevance) (eprl)*/
    if ( (stEntry == DFES_ST_ENTRY_LEG_CONF)                         /* mil on (confirmed) */
         || (stEntry == DFES_ST_ENTRY_LEG_CONF_HEAL))                /* mil on - healing   */
    {
        rval |= FCM_OUT_DAUER | FCM_OUT_EPRL;
    }


    /* according to entry state - mil on? (independent from mil relevance) (eprl)*/
    if ( (stEntry == DFES_ST_ENTRY_LEG_CONF_AGE)                     /* mil off - WUC waiting */
         || (stEntry == DFES_ST_ENTRY_LEG_CONF_PEN))                 /* mil off - but pending */
    {
        rval |= FCM_OUT_DAUER;                          /* add states with mil off conditions */
    }

    return (rval);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
