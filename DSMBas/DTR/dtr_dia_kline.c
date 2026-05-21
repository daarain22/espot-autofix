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
#include "dtr_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#ifndef DSMBAS_CENSUPPDTR_SC
    #error >>>> 'DSMBAS_CENSUPPDTR_SC' undefined!
#endif /* DSMBAS_CENSUPPDTR_SC */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Get the supported bits for a specified TID interval of K-Line Interface.
 *
 * Based on the section number the start and End TestId is calculated. The calibration values
 * are then scanned for number within this region. If numbers are found the adequate bit is
 * set in the return value.
 * If numbers are found which are higher than the section, the support bit for the next section
 * is set and the scanning is stopped.
 * This strategy needs the calibration parameters as sorted list.
 * Calibrated TestIds which have assigned suppressed upper and lower limits are skipped. Also those
 * TestIDs are skipped which are associated with faults that themselves are disabled from tester
 * output via calibration (static disable or non-OBD visibility or not belonging to the current ECU)
 *
 * Because OBDId 0 is used for unused calibration entries this is ignored automatically, because
 * it is not possible to have a start index of 0 (section 0 gives start index 1). So no special
 * query for unused is necessary.
 *
 * \param        numSection
 * \return       Bit mask for supported TIDs
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (OBD_PHYSMEDM_SY == 1)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint32 DTR_GetKLineAvl(  uint    numSection)
{
    uint32  valRet;        /* buffer for return value                                             */
    uint16  idx;           /* loop variable for scan                                              */
    uint16  idxRslt;       /* index of the assigned result data set                               */
    uint16  int_DsblUpLim; /* calculated disable value of upper limit thresholds                  */
    uint16  int_DsblLoLim; /* calculated disable value of lower limit thresholds                  */
    uint16  valLoLim;      /* Buffer foe the lower threshold                                      */
    uint16  valUpLim;      /* Buffer foe the Upper threshold                                      */
    uint8   numStart;      /* first OBDId of section                                              */
    uint8   numEnd;        /* last OBDId of section                                               */
    uint8   numTstId;      /* buffer for actual calibration value                                 */
    uint8   numCmpnId;     /* buffer for component ID                                             */
    uint8   stCmpnId;      /* buffer for component ID status                                      */


    /* no service lib functions necessary, because no danger of overflow */
    numStart  =  (uint8)((numSection * DTR_SIZE_SECTION) + 1u);
    numEnd    =  (uint8)((numSection + 1u) * DTR_SIZE_SECTION);

    /* update the pointers to calibration parameters */
    DTR_UpdCalPtr();

    /* init return value */
    valRet = 0;

    /* now scan the TestId calibration for the complete calibration set */
    /* this implementation needs no sorted calibration. If runtime becomes a problem because
       very large calibration arrays are configured, this may be changed to an algorithm
       which needs sorted calibration and uses binary search for start and stops as soon as a
       higher value is detected */
    for(idx = 0u; idx < DTR_numSizeKLine; idx++)
    {
        /* buffer calibrated value for quicker multiple access */
        numTstId = DTR_adKLineTstId[idx];
        /* get assigned result */
        idxRslt   = DTR_adAsgnKLineRslt[idx];    /* index in result table */

        /* do further processing only if a valid result is assigned */
        if(idxRslt <= DTR_numElements )
        {
            /* if TstId >= Start, the TstId is in the relevant sector */
            if(numTstId >= numStart)
            {
                #if (DSMBAS_CENSUPPDTR_SC > 0)
                /* Only if not centrally suppressed from tester output */
                if(DTR_IsCenSuppd(idxRslt) == FALSE)
                #endif /* DSMBAS_CENSUPPDTR_SC */
                {
                    /* set correct limits dependent of signed or unsigned tester value,
                       Scaling ID which is the return value of the function is not required/used */
                    (void)DTR_SetLimits(  idxRslt
                                        , &int_DsblUpLim
                                        , &int_DsblLoLim);

                    /* get component type information to decide whether it is maximum or minimum limit
                       Bit7 = 0 = maximum Limit, Bit 7 = 1 = minimum Limit   */
                    numCmpnId = DTR_adKLineCmpnId[idx];
                    stCmpnId  = (uint8) ((numCmpnId & DTR_CMP_TYP_MSK) > 0u);

                    /* begin atomic */
                    DSM_LCK_START();

                    valUpLim = DTR_valUpLim[idxRslt]; /* Buffer the upper threshold of this record */
                    valLoLim = DTR_valLoLim[idxRslt]; /* Buffer the lower threshold of this record */

                    /* End atomic */
                    DSM_LCK_END();

                    /* check if element is dynamically suppressed */
                    if( ( ((stCmpnId == 0u) &&   (valUpLim != int_DsblUpLim))
                          ||
                          ((valUpLim == (uint16)0) && (valLoLim == (uint16)0))
                         )
                        ||
                        ((stCmpnId > 0u) &&  (valLoLim != int_DsblLoLim))
                       )
                    {
                        /* ckeck if supported TstId exceed requested sector */
                        if(numTstId > numEnd)
                        {
                            /* next section must be marked as supported */
                            valRet |= (uint32) DTR_SUP_NEXT_SECT_MSK;
                        }
                        else
                        {
                            /* set the assigned support bit. Because the bit assignment starts with the
                               highest bit right shift is used. For the subtraction no overflow handling
                               is necessary,  because this is suppressed by the previous conditions */
                            valRet |= ( DTR_SUP_STRT_MSK >> ( numTstId - numStart));
                        }
                    }
                }
            }
        }
    }
    return(valRet);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#else
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint32 DTR_GetKLineAvl(  uint    numSection)
{
    /* handle unused numSection parameter to avoid warning */
    PARAM_UNUSED(numSection);

    return(0u);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

/**
 ***************************************************************************************************
 * Evaluate the number of available values for a TID an deliver the selected set of values for
 * K-Line.
 *
 * For the first call always idx 0 must be provided. This evaluates the number of available
 * sub ID and if at least one is available the value and compare value are generated.
 * Subsequent calls may query the number or values returned via the idx within a loop.
 *
 * Hopefully the calling function will not query an OBDId of 0, because this is used for
 * marking calibration as unused. Because an OBDId of 0 means supported, the supported function
 * should be called instead. So no precautions are taken to suppress calls with OBDId 0.
 *
 * \param     numTId = selection of TID which is queried
 * \param     idx = index of the sub test id, for first query always use 0
 * \return    Number of available sub test id's for this TID
 * \retval    *numCompId  Component ID and compare typ
 * \retval    *TstVal     Test value
 * \retval    *CmpVal     Compare Value
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (OBD_PHYSMEDM_SY == 1)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint   DTR_GetTIdKLineData( uint      numTId
                           , uint      idxTId
                           , uint *    numCompId
                           , uint *    TstVal
                           , uint *    CmpVal )
{
    sint32  numKOffset;    /* buffer for additional K-Line scaling                                */
    sint32  numKFactor;    /* buffer for additional K-Line scaling                                */
    sint32  valTst;        /* buffer for test value                                               */
    sint32  valMinLim;     /* buffer for minimum limit                                            */
    sint32  valMaxLim;     /* buffer for maximum limit                                            */
    uint16  ctRslt;        /* counter for found results                                           */
    uint16  idxRslt;       /* index of result                                                     */
    uint16  int_DsblUpLim; /* calculated disable value of upper limit thresholds                  */
    uint16  int_DsblLoLim; /* calculated disable value of lower limit thresholds                  */
    uint16  idx;           /* loop index                                                          */
    uint8   stChkShfConv;  /* status if shift conversion was done                                 */
    uint8   numCmpnId;     /* buffer for component ID                                             */
    bool    valOnlyInit;   /* buffer for check if only init values are available                  */
    bool    valScalingId;  /* buffer for scalingId                                                */
    bool    stCmpnId;      /* buffer for component ID status (Min or Max limit based on CompID)   */


    /* update the pointers to calibration parameters */
    DTR_UpdCalPtr();

    /* init return value */
    ctRslt = 0u;

    /* now scan the TestId calibration for the complete calibration set */
    /* this implementation needs no sorted calibration. If runtime becomes a problem because
       very large calibration arrays are configured, this may be changed to an algorithm
       which needs sorted calibration and uses binary search for start and stops as soon as a
       higher value is detected */
    for(idx = 0u; idx < DTR_numSizeKLine; idx++)
    {
        /* is this the queried Id? */
        if(numTId  == DTR_adKLineTstId[idx])
        {
            /* handle only if the value is visible*/
            idxRslt   = DTR_adAsgnKLineRslt[idx];    /* index in result table */

            /* do further processing only if a valid result is assigned */
            if(idxRslt <= DTR_numElements )
            {
                #if (DSMBAS_CENSUPPDTR_SC > 0)
                /* Only if not centrally suppressed from tester output */
                if(DTR_IsCenSuppd(idxRslt) == FALSE)
                #endif /* DSMBAS_CENSUPPDTR_SC */
                {
                    /* get component type information to decide whether it is maximum or minimum limit
                       Bit7 = 0 = maximum Limit, Bit 7 = 1 = minimum Limit   */
                    numCmpnId   = DTR_adKLineCmpnId[idx];
                    stCmpnId    = ((numCmpnId & (uint8) DTR_CMP_TYP_MSK) > 0u);
                    numKOffset  = DTR_adKLineOffset[idx];
                    numKFactor  = DTR_adKLineFactor[idx];
                    /* convert factor into pseudo float format of conversion routine */
                    if(numKFactor != (sint32) 0)
                    {
                        numKFactor *= (sint32) 16;   /* shift by 4 bits with sign bit kept        */
                        /* put here the System Constant DTR_FACTKLINE instead of 13 */
                        /* add normalization exponent into lower nibble */
                        numKFactor += (sint32)DTR_FACTKLINE;
                    }

                    /* set correct limits dependent of signed or unsigned tester value,
                       get current scalingId */
                    valScalingId = DTR_SetLimits( idxRslt
                                                , &int_DsblUpLim
                                                , &int_DsblLoLim);

                    /* begin atomic */
                    DSM_LCK_START();

                    /* get all the values, Tester Value, Upper and Lower Limit */
                    valTst     = (sint32)((sint16)DTR_valTst[idxRslt]);
                    valMinLim  = (sint32)((sint16)DTR_valLoLim[idxRslt]);
                    valMaxLim  = (sint32)((sint16)DTR_valUpLim[idxRslt]);

                    /* end atomic */
                    DSM_LCK_END();

                    /* calculate the status if MaxLim and MinLim is != 0 */
                    valOnlyInit = (bool)((valMaxLim == (sint32)0) && (valMinLim == (sint32)0));

                    /* check if signed or unsigned value
                       if signed value, do the necessary corrections */
                    if (valScalingId != FALSE)  /* If signed */
                    {
                        /* handle a signed value
                           convert it into K-Line conform values */
                        stChkShfConv = DTR_ConvKLineFrmt( &numCmpnId
                                                         ,&valTst
                                                         ,&valMinLim
                                                         ,&valMaxLim);
                    }
                    else
                    {
                        /* handle a unsigned value
                           no modifications necessary because of unsigned values */
                        /* satisfy MISRA */
                        stChkShfConv = 0u;
                    }

                    /* handle maximum and minimum limit request separately */
                    if(stCmpnId != FALSE)  /* if minimum Limit */
                    {
                        /* if the selected limit is available. Because a not available minimum limit
                           is the same value as the reset value of the minimum limit a additional
                           check is necessary. If the test value is still 0, the minimum limit is a
                           reset value. If the test value is > 0, at least on result should be
                           available, so a minimum value of 0 is a not available value */
                        /* if value is not suppressed or not reported up to now */
                        if( ((uint16)valMinLim !=  int_DsblLoLim)
                           || ( valOnlyInit != FALSE) )
                        {
                            /* if this is the searched sub Id */
                            if(idxTId == ctRslt)
                            {
                                /* return all information */
                                * numCompId   =  (uint)numCmpnId;
                                if(valTst != (sint32)0)
                                {
                                    * TstVal      =  DTR_Conv(   valTst
                                                               , numKOffset
                                                               , numKFactor
                                                               , valScalingId
                                                               , (uint8)(DTR_TST_VAL + stChkShfConv));

                                }
                                else
                                {
                                    * TstVal      = 0;
                                }

                                if(valMinLim != (sint32)0   )
                                {
                                    * CmpVal      =  DTR_Conv(   valMinLim
                                                               , numKOffset
                                                               , numKFactor
                                                               , valScalingId
                                                               , (uint8)(DTR_LO_LIM + stChkShfConv));
                                }
                                else
                                {
                                    * CmpVal      = 0;
                                }
                            }
                            /* increment the number of assigned sub results */
                            ctRslt++;

                        }
                    }
                    else /* maximum Limit */
                    {
                        /* if value is not suppressed or not reported up to now */
                        if( ((uint16)valMaxLim !=  int_DsblUpLim)
                           || ( valOnlyInit != FALSE) )
                        {
                            /* if this is the searched sub Id */
                            if(idxTId == ctRslt)
                            {
                                /* return all information */
                                * numCompId   =  (uint)numCmpnId;
                                if(valTst != (sint32)0)
                                {
                                    * TstVal      =  DTR_Conv(   valTst
                                                               , numKOffset
                                                               , numKFactor
                                                               , valScalingId
                                                               , (uint8)(DTR_TST_VAL + stChkShfConv));
                                }
                                else
                                {
                                    * TstVal      = 0;
                                }

                                if(valMaxLim != (sint32)0)
                                {
                                    * CmpVal      =  DTR_Conv(   valMaxLim
                                                               , numKOffset
                                                               , numKFactor
                                                               , valScalingId
                                                               , (uint8)(DTR_UP_LIM + stChkShfConv));
                                }
                                else
                                {
                                    * CmpVal      = 0;
                                }
                            }
                            /* increment the number of assigned sub results */
                            ctRslt++;

                        }
                    }
                }
            }
        }
    }
    return((uint)ctRslt);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#else
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint   DTR_GetTIdKLineData( uint      numTId
                          , uint      idxTId
                          , uint *    numCompId
                          , uint *    TstVal
                          , uint *    CmpVal )
{
    /* handle unused parameter to avoid warning */
    PARAM_UNUSED(numTId);
    PARAM_UNUSED(idxTId);

    /* set all values to ZERO */
    * numCompId   =  0;
    * TstVal      =  0;
    * CmpVal      =  0;

    return(0u);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif
