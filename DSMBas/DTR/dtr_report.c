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
/* The feature of blocking update of DFES is discontinued in MDG1. So, abort make if the project
 * has enabled the obsolete feature by setting DFES_BLKENTRY_SY = 1. No action necessary if the
 * system constant is not defined at all or set to 0 */
#ifdef DFES_BLKENTRY_SY
#if (DFES_BLKENTRY_SY > 0)
    #error >>>> The feature to block update of DFES is requested by setting DFES_BLKENTRY_SY > 0. \
                But this feature is no longer supported in MDG1 and is made obsolete!!
#endif
#endif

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
 * Through this function call a monitoring function reports its test results.
 *
 * The reported results are scaled to CAN diagnosis scaling and stored in the non volatile RAM.
 * For the handling of the control no additional storage is used. The not available information
 * is coded within the normal result values. A not available minimum limit is set to int_DsblLoLim
 * and not available maximum limit is set to int_DsblUpLim.
 *
 * \param        DTR_ResultName = identifier for the selected test result
 * \param        valResult      = Result value with internal scaling
 * \param        valUpperLimReference  = upper limit Value with internal scaling
 * \param        valLowerLimReference  = lower limit Value with internal scaling
 * \param        stControl  = valid status of the values
 * \arg                       DTR_CTL_NORMAL    all three values are written
 * \arg                       DTR_CTL_NO_MIN    minimum value set to calculated max limit
 * \arg                       DTR_CTL_NO_MAX    maximum value set to calculated min limit
 * \arg                       DTR_CTL_INVISIBLE minimum value set to calculated max limit and
 *                                              maximum value set to calculated min limit
 * \arg                       DTR_CTL_RESET     all values are set to 0
 *
 * \return       void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_RepTstRslt( DSM_DTRType   DTR_ResultName
                   , sint32        valResult
                   , sint32        valUpperLimReference
                   , sint32        valLowerLimReference
                   , uint          stControl)
{
    sint32 valOffset;
    sint32 valFact;
    uint16 int_DsblUpLim;   /* calculated disable value of upper limit thresholds                 */
    uint16 int_DsblLoLim;   /* calculated disable value of lower limit thresholds                 */
    uint16 valTst;          /* Buffer for the test value                                          */
    uint16 valUpLim;        /* Buffer for the upper threshold                                     */
    uint16 valLoLim;        /* Buffer for the lower threshold                                     */
    uint8  numCompMeth;     /* buffer for number of computation method                            */
    uint8  stTstLimRawVal;  /* test status if raw test value is above min max limit               */
    bool   valScalingId;    /* buffer for scalingId                                               */

    /* Initialize with default values */
    valTst   = 0;
    valUpLim = 0;
    valLoLim = 0;

    /* fetch the assigned offset and factor */
    numCompMeth  =  DTR_numCompu[DTR_ResultName.id];
    valOffset    =  DTR_xOffset[numCompMeth];
    valFact      =  (sint32) DTR_xFactor[numCompMeth];

    /* set correct limits dependent of signed or unsigned tester value,
       get current scalingId */
    valScalingId = DTR_SetLimits(  DTR_ResultName.id
                                 , &int_DsblUpLim
                                 , &int_DsblLoLim);

    /* check if raw test value (valResult) is above min or max limit */
    stTstLimRawVal = DTR_ChckRawValLim(  valResult
                                       , valUpperLimReference
                                       , valLowerLimReference
                                       , (uint8)stControl);

    /* check for disable by ControlDTCSetting - Assuming atomic read */
    if (DFES_stCtlSetting > 0u)
    {
        /* modify control status to prevent further actions */
        stControl = DTR_CTL_NO_ACTION;
    }

    /* A switch is the most simple solution, but has the disadvantage that the same calls must
       be available several times. It was chosen because of its simplicity                       */
    switch (stControl)
    {
        /******** all values are converted and written into non volatile RAM **/
        case DTR_CTL_NORMAL:
        {
            valTst   = DTR_Conv( valResult
                               , valOffset
                               , valFact
                               , valScalingId
                               , DTR_TST_VAL);

            valUpLim = DTR_Conv( valUpperLimReference
                               , valOffset
                               , valFact
                               , valScalingId
                               , DTR_UP_LIM);

            valLoLim = DTR_Conv( valLowerLimReference
                               , valOffset
                               , valFact
                               , valScalingId
                               , DTR_LO_LIM);

            /* check if limit violation still exists after conversion */
            DTR_CorrectTestVal(  stTstLimRawVal
                               , valScalingId
                               , &valTst
                               , &valUpLim
                               , &valLoLim);

            break;
        }


        /******** result and upper limit values are converted, lower limit = not valid **/
        case DTR_CTL_NO_MIN:
        {
            valTst   = DTR_Conv( valResult
                               , valOffset
                               , valFact
                               , valScalingId
                               , DTR_TST_VAL);

            valUpLim = DTR_Conv( valUpperLimReference
                               , valOffset
                               , valFact
                               , valScalingId
                               , DTR_UP_LIM);

            valLoLim = int_DsblLoLim;

            /* check validity of upLim */
            if(valScalingId != FALSE)
            {
                /* signed value check against DTR_ValType2CalcLim[DTR_UP_LIM + (uint8)1]  */
                if ((sint16)valUpLim >= (sint16)MAXSINT16)
                {
                    /* monitor provided upper limit is invalid */
                    DFES_MonitoringEntry(DTR_INVALID_LIMIT,
                                         DTR_ResultName.id,
                                         DTR_CTL_NO_MIN);
                }
            }
            else
            {
                /* unsigned value check against DTR_ValType2CalcLim[DTR_UP_LIM + (uint8)7] */
                if (valUpLim >= MAXUINT16)
                {
                    /* monitor provided upper limit is invalid */
                    DFES_MonitoringEntry(DTR_INVALID_LIMIT,
                                         DTR_ResultName.id,
                                         DTR_CTL_NO_MIN);
                }
            }

            /* check if limit violation still exists after conversion */
            /* check for lower limit not required */
            DTR_CorrectTestVal(  stTstLimRawVal
                               , valScalingId
                               , &valTst
                               , &valUpLim
                               , &valLoLim);

            break;
        }


    /******** result and lower limit values are converted, upper limit = not valid **/
        case DTR_CTL_NO_MAX:
        {

            valTst   = DTR_Conv( valResult
                               , valOffset
                               , valFact
                               , valScalingId
                               , DTR_TST_VAL);

            valUpLim = int_DsblUpLim;

            valLoLim = DTR_Conv( valLowerLimReference
                               , valOffset
                               , valFact
                               , valScalingId
                               , DTR_LO_LIM);

            /* check validity of loLim */
            if(valScalingId != FALSE)
            {
                /* signed value check against DTR_ValType2CalcLim[DTR_LO_LIM]  */
                if (valLoLim == 0x8000u)
                {
                    /* monitor provided lower limit is invalid */
                    DFES_MonitoringEntry(DTR_INVALID_LIMIT,
                                         DTR_ResultName.id,
                                         DTR_CTL_NO_MAX);
                }
            }
            else
            {
                /* unsigned value check against DTR_ValType2CalcLim[DTR_LO_LIM + (uint)6] */
                if (valLoLim == 0u)
                {
                    /* monitor provided lower limit is invalid */
                    DFES_MonitoringEntry(DTR_INVALID_LIMIT,
                                         DTR_ResultName.id,
                                         DTR_CTL_NO_MAX);

                }
            }

            /* check if limit violation still exists after conversion */
            DTR_CorrectTestVal(  stTstLimRawVal
                               , valScalingId
                               , &valTst
                               , &valUpLim
                               , &valLoLim);

            break;
        }

        /******** both limits are set to not valid **/
        case DTR_CTL_INVISIBLE:
        {
            valUpLim = int_DsblUpLim;
            valLoLim = int_DsblLoLim;
            valTst   = 0u;  /* Any value here would be fine since the result is never output */
            break;
        }


        /********* no action  ********************************/
        case DTR_CTL_NO_ACTION:
        {
            /* break handling without any action. The condition after the switch case ensures
               that the DTR retains its old value itself */
            break;
        }


        /********* all values are set to 0 ********************************/
        case DTR_CTL_RESET:
        {
            /* No action necessary since the default values assigned to valTst, valUpLim
               and valLoLim take care of the required behavior */
            break;
        }

        default:
        {
            /* No action necessary since the default values assigned to valTst, valUpLim
               and valLoLim take care of the required behavior */
            break;
        }
    }

    /* If an update is necessary */
    if(stControl != DTR_CTL_NO_ACTION)
    {
        /* Begin atomic to update the whole record as one single unit, consistently */
        DSM_LCK_START();

        DTR_valTst[DTR_ResultName.id]   = valTst;
        DTR_valUpLim[DTR_ResultName.id] = valUpLim;
        DTR_valLoLim[DTR_ResultName.id] = valLoLim;

        /* end atomic */
        DSM_LCK_END();

    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Calculate the correct limits of upper limit, lower limit and test value,
 * return the current scaling Id.
 *
 * Based on the type of the value (signed or unsigned)
 * different upper and lower limits are calculated, scaling Id is returned as unit8 value.
 * scalingId > 0  == signed value.
 * scalingId < 0  == unsigned value.
 *
 * \param        valIdx,        Index value
 * \retval       *intDsblUpLim  calculated disable value upper limit
 * \retval       *intDsblLoLim  calculated disable value lower limit
 * \return       True is returned if signed scaling ID (>= 0x80) used, else false is returned
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool DTR_SetLimits( uint16 valIdx
                  , uint16 * intDsblUpLim
                  , uint16 * intDsblLoLim)
{
    uint8   numCompMeth;  /* buffer for number of computation method */
    uint8   valCompId;    /* Buffer for the UaSID of the used conversion method */
    bool    valScalingId; /* Whether the UaSID is signed or unsigned */

    numCompMeth  =  DTR_numCompu[valIdx];
    valCompId    =  DTR_numCANCompuId[numCompMeth];
    valScalingId =  ((valCompId & DTR_CHCK_SIGNED_VAL) > 0u);

    /* calculate internal disable values of lower and upper limits */
    if(valScalingId != FALSE)
    {
        /* handle a signed value */
        * intDsblUpLim = (uint16)DTR_NO_MAX_SIGNED;
        * intDsblLoLim = (uint16)DTR_NO_MIN_SIGNED;
    }
    else
    {
        /* handle a unsigned value */
        * intDsblUpLim = (uint16)DTR_NO_MAX;
        * intDsblLoLim = (uint16)DTR_NO_MIN;
    }

    return(valScalingId);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * Check if the given test result exceeds the valid limit thresholds.
 *
 * The given test result is checked against the given upper limits and lower limits
 * Result is bit-coded information if the test value exceed one of the upper or lower limits.
 *
 * 0x0 = no limits (upper or lower limits) has been exceeded
 * 0x1 = upper limit has been exceeded
 * 0x2 = lower limit has been exceeded
 *
 *
 * \param        valResult,             Test Result
 * \param        valUpperLimReference,  Upper limit
 * \param        valLowerLimReference,  Lower limit
 * \param        control status (NoMax, NoMin)
 * \return       bit-coded limit check result
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DTR_ChckRawValLim(  sint32 valResult
                        , sint32 valUpperLimReference
                        , sint32 valLowerLimReference
                        , uint8   stControl)

{
    uint8    RetVal;      /* bit-coded limit check result                                         */

    /* init return value */
    RetVal = DTR_NO_LIM_EXCEED;

    if((valResult > valUpperLimReference) && (stControl != DTR_CTL_NO_MAX))
    {
        RetVal = DTR_UP_LIM_EXCEED;
    }
    else if((valResult < valLowerLimReference) && (stControl != DTR_CTL_NO_MIN))
    {
        RetVal = DTR_LO_LIM_EXCEED;
    }
    else
    {
        /* satisfy MISRA */
    }

    return(RetVal);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * Function to correct the converted tester value in case some differences between
 * original tester value and converted tester value were detected.
 *
 *
 *
 * \param        stTstLimRawVal,    test status if raw test value is above min max limit
 * \param        valScalingId,      test status if converted test value is above min max limit
 * \param        valResultNameId,   Result Name Id
 * \param        *valTst            test value  by reference
 * \param        *valUpLim          upper limit by reference
 * \param        *valLoLim          lower limit by reference
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DTR_CorrectTestVal(  uint8  stTstLimRawVal
                        , bool   valScalingId
                        , uint16 *valTst
                        , uint16 *valUpLim
                        , uint16 *valLoLim)
{
    /* check scaling Id for unsigned/signed type */
    if (valScalingId == FALSE)
    {
        /* handle unsigned type */
        switch (stTstLimRawVal)
        {
            /* handle upper limit violation */
            case DTR_UP_LIM_EXCEED:
            {
                /* check if limit violation still exists */
                if (*valTst <= *valUpLim)
                {
                    /* check if maximum value not reached already */
                    if (*valUpLim < MAXUINT16)
                    {
                        /* set test value above upper limit */
                        *valTst = *valUpLim + 1u;
                    }
                    else
                    {
                        /* set upper limit below test value */
                        *valUpLim = *valTst - 1u;
                    }
                }
                break;
            }

            /* handle lower limit violation */
            case DTR_LO_LIM_EXCEED:
            {
                /* check if limit violation still exists */
                if (*valTst >= *valLoLim)
                {
                    /* check if minimum value not reached already */
                    if (*valLoLim > MINUINT16)
                    {
                        /* set test value below lower limit */
                        *valTst = *valLoLim - 1u;
                    }
                    else
                    {
                        /* set lower limit above test value */
                        *valLoLim = *valTst + 1u;
                    }
                }
                break;
            }

            default:
            {
                /* do nothing */
                break;
            }
        }
    }
    else
    {
        /* handle signed type */
        switch (stTstLimRawVal)
        {
            /* handle upper limit violation */
            case DTR_UP_LIM_EXCEED:
            {
                /* check if limit violation still exists */
                if ((sint16)*valTst <= (sint16)*valUpLim)
                {
                    /* check if maximum value not reached already */
                    if (((sint16)*valUpLim) < MAXSINT16)
                    {
                        /* set test value above upper limit */
                        *valTst = *valUpLim + 1u;
                    }
                    else
                    {
                        /* set upper limit below test value */
                        *valUpLim = *valTst - 1u;
                    }
                }
                break;
            }

            /* handle lower limit violation */
            case DTR_LO_LIM_EXCEED:
            {
                /* check if limit violation still exists */
                if ((sint16)*valTst >= (sint16)*valLoLim)
                {
                    /* check if minimum value not reached already */
                    if (((sint16)*valLoLim) > MINSINT16)
                    {
                        /* set test value below lower limit */
                        *valTst = *valLoLim - 1u;
                    }
                    else
                    {
                        /* set lower limit above test value */
                        *valLoLim = *valTst + 1u;
                    }
                }
                break;
            }

            default:
            {
                /* do nothing */
                break;
            }
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
