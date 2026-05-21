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
 * Get the supported bits for a specified OBDID interval of CAN Interface.
 *
 * Based on the section number the start and End OBDId is calculated. The calibration values
 * are then scanned for number within this region. If numbers are found the adequate bit is
 * set in the return value.
 * if numbers are found which are higher than the section, the support bit for the next section
 * is set and the scanning is stopped.
 * This strategy needs the calibration parameters as sorted list.
 * Calibrated TestIds which have assigned suppressed upper and lower limits are skipped.
 *
 * Because OBDId 0 is used for unused calibration entries this is ignored automatically, because
 * it is not possible to have a start index of 0 (section 0 gives start index 1). So no special
 * query for unused is necessary.
 *
 * \param        numSection
 * \return       Bit mask for supported OBDIds
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint32 DTR_GetCANAvl(uint   numSection )
{
    uint32  valRet;        /* buffer for return value                                             */
    uint16  idx;           /* loop variable for scan                                              */
    uint16  idxRslt;       /* index of the assigned result data set                               */
    uint16  int_DsblUpLim; /* calculated disable value of upper limit thresholds                  */
    uint16  int_DsblLoLim; /* calculated disable value of lower limit thresholds                  */
    uint16  valLoLim;      /* Buffer for the lower threshold                                      */
    uint16  valUpLim;      /* Buffer for the Upper threshold                                      */
    uint8   numOBDId;      /* buffer for actual calibration value                                 */
    uint8   numStart;      /* first OBDId of section                                              */
    uint8   numEnd;        /* last OBDId of section                                               */


    /* no service lib functions necessary, because no danger of overflow */
    numStart  =  (uint8)((numSection * DTR_SIZE_SECTION) + 1u);
    numEnd    =  (uint8)((numSection + 1u) * DTR_SIZE_SECTION);

    /* update the pointers to calibration parameters */
    DTR_UpdCalPtr();

    /* init return value */
    valRet = 0u;

    /* now scan the OBDId calibration for the complete calibration set */
    /* this implementation needs no sorted calibration. If runtime becomes a problem because
       very large calibration arrays are configured, this may be changed to an algorithm
       which needs sorted calibration and uses binary search for start and stops as soon as a
       higher value is detected */
    for(idx = 0u; idx < DTR_numSizeCAN; idx++)
    {
        /* buffer calibrated value for quicker multiple access */
        numOBDId = DTR_adNumCANOBDId[idx];
        idxRslt  = DTR_adAsgnCANRslt[idx];    /* index in result table */

        /* only if a valid result is assigned do further processing */
        if(idxRslt <= DTR_numElements )
        {
            /* if OBDId >= Start the OBDId is in the relevant sector */
            if(numOBDId >= numStart)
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

                    /* begin atomic */
                    DSM_LCK_START();

                    valUpLim = DTR_valUpLim[idxRslt]; /* Buffer the upper threshold of this record */
                    valLoLim = DTR_valLoLim[idxRslt]; /* Buffer the lower threshold of this record */

                    /* End atomic */
                    DSM_LCK_END();

                    /* check if element is dynamically suppressed */
                    if(   (valUpLim != int_DsblUpLim)
                       || (valLoLim != int_DsblLoLim))
                    {
                        /* Check if supported OBDId exceeds requested sector */
                        if(numOBDId > numEnd)
                        {
                            /* next section must be marked as supported */
                            valRet |= (uint32) DTR_SUP_NEXT_SECT_MSK;
                        }
                        else
                        {
                            /* set the assigned support bit. Because the bit assignment starts with the
                            highest bit, right shift is used. For the subtraction no overflow handling
                            is necessary, because this is suppressed by the previous conditions */
                            valRet |= ( DTR_SUP_STRT_MSK >> ( numOBDId - numStart));
                        }
                    }
                }
            }
        }
    }

    return(valRet);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END






/**
 ***************************************************************************************************
 * Evaluate the number of available values for a OBDId an deliver the selected set of values for
 * CAN.
 *
 * For the first call always idx 0 must be provided. This evaluates the number of available
 * TestID and if at least one is available the value and compare values are generated.
 * Subsequent calls may query the number or values returned via the idx within a loop.
 *
 * Hopefully the calling function will not query an OBDId of 0, because this is used for
 * marking calibration as unused. Because an OBDId of 0 means supported, the supported function
 * should be called instead. So no precautions are taken to suppress calls with OBDId 0.
 *
 * \param     numOBDId = selection of OBDId which is queried
 * \param     idxTId   = index of the sub test id, for first query always use 0
 * \return    Number of available sub test id's for this OBDId
 * \retval    *numTId     Test ID
 * \retval    *numCompuId Computation method Id for this result
 * \retval    *TstVal     Test value
 * \retval    *CmpMaxVal  Compare Value
 * \retval    *CmpMinVal  Compare Value
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint   DTR_GetOBDIdCANData(  uint   numOBDId
                           , uint   idxTId
                           , uint * numTId
                           , uint * numCompuId
                           , uint * TstVal
                           , uint * CmpMaxVal
                           , uint * CmpMinVal)
{
    uint16  valTst;        /* buffer for test value                                               */
    uint16  ctRslt;        /* counter for found results                                           */
    uint16  idxRslt;       /* index of result                                                     */
    uint16  idx;           /* loop index                                                          */
    uint16  valUpLim;      /* buffer for upper limit                                              */
    uint16  valLoLim;      /* buffer for lower limit                                              */
    uint16  int_DsblUpLim; /* calculated disable value of upper limit thresholds                  */
    uint16  int_DsblLoLim; /* calculated disable value of lower limit thresholds                  */
    uint8   valOnlyInit;   /* buffer for check if only init values are available                  */
    bool    valScalingId;  /* buffer for scalingId                                                */

    /* update the pointers to calibration parameters */
    DTR_UpdCalPtr();

    /* init return value */
    ctRslt = 0u;

    /* now scan the OBDId calibration for the complete calibration set */
    /* this implementation needs no sorted calibration. If runtime becomes a problem because
       very large calibration arrays are configured, this may be changed to an algorithm
       which needs sorted calibration and uses binary search for start and stops as soon as a
       higher value is detected */
    for(idx = 0u; idx < DTR_numSizeCAN; idx++)
    {
        /* is this the queried Id? */
        if(numOBDId  == DTR_adNumCANOBDId[idx])
        {
            /* handle only if not both values are hidden */
            idxRslt   = DTR_adAsgnCANRslt[idx];    /* index in result table */

            /* only if a valid result is assigned do further processing */
            if(idxRslt <= DTR_numElements )
            {
                #if (DSMBAS_CENSUPPDTR_SC > 0)
                /* Only if not centrally suppressed from tester output */
                if(DTR_IsCenSuppd(idxRslt) == FALSE)
                #endif /* DSMBAS_CENSUPPDTR_SC */
                {
                    /* set correct limits dependent of signed or unsigned tester value,
                       get current scalingId */
                    valScalingId = DTR_SetLimits(  idxRslt
                                                 , &int_DsblUpLim
                                                 , &int_DsblLoLim);
                    /* begin atomic */
                    DSM_LCK_START();

                    /* Collect the data belonging to one record under lock to ensure consistency */
                    valUpLim  = DTR_valUpLim[idxRslt];
                    valLoLim  = DTR_valLoLim[idxRslt];
                    valTst    = DTR_valTst[idxRslt];

                    /* end atomic */
                    DSM_LCK_END();

                    if(   (valUpLim != int_DsblUpLim)
                       || (valLoLim != int_DsblLoLim))
                    {
                        /* if this is the searched sub Id */
                        if(idxTId == ctRslt)
                        {
                            /* check if upp lim and low lim is disabled
                               and calculate upper and lower limit value new */
                            if(valScalingId != FALSE)  /* If signed */
                            {
                                /* handle a signed value */
                                /* Handle the limitation  (UpLim) */
                                if (valUpLim == DTR_NO_MAX_SIGNED)
                                {
                                    valUpLim = 0x7FFFu;
                                }

                                /* Handle the limitation  (LoLim) */
                                if (valLoLim == DTR_NO_MIN_SIGNED)
                                {
                                    valLoLim = 0x8000u;
                                }
                            }
                            else
                            {
                                /* valUpLim = ValLoLim = valTst = 0u
                                --> show init values 0 at tester */
                                valOnlyInit = (((valUpLim > 0u) || (valLoLim > 0u) || (valTst > 0u)) ? 1u : 0u);

                                /* handle a unsigned value */
                                /* Handle the limitation  (UpLim) */
                                if ( (valUpLim == DTR_NO_MAX)
                                     && ( valOnlyInit != 0u))
                                {
                                    valUpLim = 0xFFFFu;
                                }

                                /* Handle the limitation  (LoLim) */
                                if (valLoLim == DTR_NO_MIN)
                                {
                                    valLoLim = 0x0u;
                                }

                            }

                            /* return all information */
                            * numTId      =  DTR_adNumCANTstId[idx];
                            * numCompuId  =  DTR_numCANCompuId[DTR_numCompu[idxRslt]];

                            * TstVal      = valTst;
                            /* if one of the limits is not there, nothing must be done, because the
                               values are automatically correct */
                            * CmpMaxVal   = valUpLim;
                            * CmpMinVal   = valLoLim;
                        }
                        /* increment the number of assigned sub results */
                        ctRslt++;
                    }
                }
            }
        }
    }
    return(ctRslt);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
