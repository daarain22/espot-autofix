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
 *             DSM - Legacy interface: Get information about DFES entry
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

/**
 ***************************************************************************************************
 * Get information about of fault path entry in DFES
 *
 * Get the DFES status of all checks assigned to the handled fault path and combine them
 * to the entry status (fault event storage status).
 *
 * param            numPath: fault path number
 * param            Buff: poiter to result buffer
 * \return          exists entry in DFES? (boolean)
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool DSM_GetInfoDfp(uint numPath, InfoType * Buff)
{
    uint        ctTyp;                  /* counter for type loop                                  */
    uint        numCheck;               /* number of the assigned check                           */
    InfoType    tmpBuff;                /* temporary result buffer                                */
    InfoType    tmpBuff2;               /* temporary buffer                                       */
    uint        line;                   /* line of DFES entry                                     */
    bool        ret_val;                /* return value                                           */


    ret_val = FALSE;
    tmpBuff = FCM_OUT_ZYF_ACT;  /* initialize result buffer                               */
    for(ctTyp = 0u; ctTyp < 4u; ctTyp++)  /* scan all assigned checks                             */
    {
        /* get the assigned check number for type */
        numCheck = DSM_DfpToDFC[(numPath * 4u) + ctTyp];
        if(numCheck > 0u)                /* only if really a check is assigned                    */
        {
            line = DFES_ConvChkNum2Idx(numCheck);    /* alternative - check mem flags first       */
                                                     /* since hash fast this solution implemented */
            if (line != IDX_NOT_VALID)
            {
                uint16 stDfc;


                /* entry for this DFC exists */
                ret_val = TRUE;
                /* get state information from DFES   (fault entry)      */
                tmpBuff2 = DFES_GetInfoLine(line);

                /* add information about current DFC state                                       */
                /* do a single read access */
                stDfc = DFC_st[numCheck];
                if((stDfc & DSM_ST_CHECK_INT_LDF_MSK) > 0u)
                {
                    tmpBuff2 |= FCM_OUT_ERF_ACT;
                }
                if((stDfc & DSM_ST_CHECK_INT_TST_MSK) > 0u)
                {
                    tmpBuff2 |= FCM_OUT_ZYF_ACT;
                    /* interpolation for (missing) DVAL */
                    if (getInfoErfAct(tmpBuff2) > (InfoType)0)
                    {
                        tmpBuff2 |= FCM_OUT_VAL_LAST;
                        tmpBuff2 |= FCM_OUT_VAL_EVER;
                    }
                }
                tmpBuff = DSM_InfoMerge(tmpBuff, tmpBuff2);
            }
        }
    }
    if (ret_val != FALSE)
    {
        /* at least one entry exists -> copy result in external buffer */
        *Buff = tmpBuff;
    }
    return(ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Get information about of fault path type entry in DFES
 *
 * Get the DFES entry status of one checks assigned to the handled fault path type.
 *
 * param            fault path number and fault type(!)
 * \return          Status of the fault path entry status in DFES
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool DSM_GetInfoDfpTyp(uint numPath, InfoType * Buff)
{
    uint        numCheck;               /* number of the assigned check                           */
    uint        line;                   /* line of DFES entry                                     */
    bool        ret_val;                /* return value                                           */
    InfoType    tmpBuf;                 /* temporary buffer for result                            */


    ret_val = FALSE;
    /* get the assigned check number for type */
    /* explicit :
       numCheck = DSM_DfpToDFC[(GET_DFPTYP_DFP(numPath) * 4u) + GET_DFPTYP_TYPINDEX(numPath)];
       since encoding matches: */
    numCheck = DSM_DfpToDFC[numPath];
    if(numCheck > 0u)                /* only if really a check is assigned                    */
    {

        line = DFES_ConvChkNum2Idx(numCheck);
        if (line != IDX_NOT_VALID)
        {
            uint16 stDfc;


            /* entry for this DFC exists */
            ret_val = TRUE;
            /* get state information from DFES   (fault entry)                               */
            tmpBuf = DFES_GetInfoLine(line);
            /* add information about current DFC state                                       */
            /* do a single read access */
            stDfc = DFC_st[numCheck];
            if((stDfc & DSM_ST_CHECK_INT_LDF_MSK) > 0u)
            {
                tmpBuf |= FCM_OUT_ERF_ACT;
            }
            if((stDfc & DSM_ST_CHECK_INT_TST_MSK) > 0u)
            {
                tmpBuf |= FCM_OUT_ZYF_ACT;
                if (getInfoErfAct(tmpBuf) > (InfoType)0) /* interpolation for (missing) DVAL */
                {
                    tmpBuf |= FCM_OUT_VAL_LAST;
                    tmpBuf |= FCM_OUT_VAL_EVER;
                }
            }

            *Buff = tmpBuf;                         /* copy result to external buffer       */
        }
    }
    return(ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END




/**
 ***************************************************************************************************
 * Merges DFES entry state characteristics of two entries
 *
 * Merges two (related) entry characteristic states to one resolving state.
 *
 * param            characteristic entry state information
 * param            characteristic entry state information
 * \return          returns merged status
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
InfoType DSM_InfoMerge(InfoType InfoBase, InfoType Info2add)
{
    InfoType    tmpBuf;                 /* temporary buffer for result                            */
    /* except Z-flag (tested information) simple OR is the merge operation                        */

    tmpBuf = InfoBase | Info2add;
    if ( (InfoBase & Info2add & FCM_OUT_ZYF_ACT) == (InfoType)0)
    {
        tmpBuf &= ~FCM_OUT_ZYF_ACT;
    }
    return( tmpBuf);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
