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
/* An adapter interface was available in MEDC17 to support the ME7/9 legacy interface (s6 arrays)
   for Mode$06 results. But it is discontinued in MDG1C. So, abort the build if the project expects
   this adapter interface to be still present in MDG1C */
#ifdef DTR_LEGIFC_SY
#if (DTR_LEGIFC_SY > 0)
    #error >>>> The adapter interface to support legacy ME7/9 Mode$06 results is requested by setting \
                DTR_LEGIFC_SY > 0. But this feature is no longer supported in MDG1 and is made obsolete!!
#endif
#endif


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

 /* non volatile values: */
/* Implementation for Renesas Compiler requires #pragma section statement for ENVRAM */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
/* Test Values: */
MEMLAY_USE_ENVRAM(uint16, DTR_valTst[DTR_NUM_ELEMENTS]);

/* Test Lower Limits: */
MEMLAY_USE_ENVRAM(uint16, DTR_valUpLim[DTR_NUM_ELEMENTS]);

/* Test Upper Limits: */
MEMLAY_USE_ENVRAM(uint16, DTR_valLoLim[DTR_NUM_ELEMENTS]);

#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif


__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
/* pointers to the calibration values */
const uint8  * DTR_adNumCANTstId;     /* pointer to calibration parameters */
const uint8  * DTR_adNumCANOBDId;     /* pointer to calibration parameters */
const uint16 * DTR_adAsgnCANRslt;     /* pointer to calibration parameters */

#if (OBD_PHYSMEDM_SY == 1)
const uint16 * DTR_adAsgnKLineRslt;   /* pointer to calibration parameters */
const uint8  * DTR_adKLineTstId;      /* pointer to calibration parameters */
const uint8  * DTR_adKLineCmpnId;     /* pointer to calibration parameters */
const sint16 * DTR_adKLineOffset;     /* pointer to calibration parameters */
const sint16 * DTR_adKLineFactor;     /* pointer to calibration parameters */
#endif
__PRAGMA_USE__dsm__1_5ms__RAM__x32__END

/**
 ***************************************************************************************************
 * This function updates the RAM pointers to the calibration arrays.
 *
 * Since the calibration parameters are part of the configuration, it is not possible to refer
 * them direct within the library code. For this reason pointers are generated. Because
 * the serial calibration can change the address of the calibration values, the pointer must be
 * updated periodically (init and background). This is the reason why this pointers must be
 * RAM values.
 *
 * Because the calibration values are defined as structures (to address them with individual names)
 * and must be used within the software as arrays, the pointer type must be changed. This causes
 * a MISRA 11.4 warning. Because there is no other way to handle it (at least with the existing DAMOS)
 * the MISRA warning is commented.
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DTR_UpdCalPtr(void)
{
    DTR_adNumCANTstId    =  DTR_numCANTstId_CA;
    DTR_adNumCANOBDId    =  DTR_numCANOBDId_CA;
    DTR_adAsgnCANRslt    =  DTR_xAsgnCANRslt_CA;

#if (OBD_PHYSMEDM_SY == 1)
    DTR_adAsgnKLineRslt  =  DTR_xAsgnKLineRslt_CA;
    DTR_adKLineTstId     =  DTR_xKLineTstId_CA;
    DTR_adKLineCmpnId    =  DTR_xKLineCmpnId_CA;
    DTR_adKLineOffset    =  DTR_xKLineOffset_CA;
    DTR_adKLineFactor    =  DTR_xKLineFactor_CA;
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * This function returns whether the DTR passed as input argument is suppressed from being shown to
 * the tester. Only the central suppression is considered (i.e., suppressed because the related
 * fault check is also hidden from the tester). This function does not consider the "invisible"
 * requests received directly from the reporting function.
 *
 * \param      numDTR - ID of the DTR
 * \return     TRUE is returned if the DTR is suppressed from being shown on the tester
 *             FALSE is returned if the DTR is NOT suppressed from being shown on the tester
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (DSMBAS_CENSUPPDTR_SC > 0)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool DTR_IsCenSuppd(uint16 numDTR)
{
    const uint16 * adDTRDFC;                /* pointer to calibration parameter                   */
    uint16  numDFC;                         /* DFC number assigned to this DTR                    */
    bool    retVal;                         /* Return value                                       */

    /* Initialization */
    retVal = TRUE;

    /* MISRA RULE 11.4 VIOLATION: Cast required to allow easy access via DTR number, no impact on
       functionality */
    adDTRDFC         =  (const uint16 *) &DTR_DFC;

    /* Get the DFC assigned to this test result from calibration */
    numDFC = adDTRDFC[numDTR];

    /* Suppress output to the tester if the DTR is assigned to a fault check AND that fault
     * check is not visible to the tester (i.e., either statically disabled or calibrated to
     * a non-OBD visible class or belongs to a different ECU in a multi-ECU system */
     if(    (numDFC == 0u)
     /* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects, only status query */     
         || (    (DFES_GetOBDRelevance(numDFC) > 0u)
     /* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects, only status query */     
              && (!SrvB_GetBitU32_B(((uint32)DFC_GetCtlDisableMsk(numDFC)),DFC_DISBL_MSK_DFC_UNUSED_POS))
     /* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects, only status query */              
              && ((DFC_GetCtlMSSelect(numDFC) == FALSE) || ((uint)DFC_GetCtlMSECUId(numDFC) == DFC_GetECUId()))
            )
       )
     {
         /* return false since the DTR is not suppressed from tester output */
         retVal = FALSE;
     }

     return retVal;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif /* DSMBAS_CENSUPPDTR_SC */


/**
 ***************************************************************************************************
 * Convert value with offset and factor.
 *
 * Only a one way conversion is necessary (no reverse function is needed). The function can be
 * used for int2CAN and for CAN2KLine. Only one factor normalization is supported at the moment.
 * If the factor is 0, the offset is used as shift parameter. Limitation or masking is done
 * always to 16 bit unsigned destination format.
 *
 * The used service lib function MulShiftRigth32 uses internally 64 bit. This is not really
 * necessary.Normally it should be sufficient to work with 32 bit inputs and 32 bit
 * accumulator, because factor resolution is only 2**13. That means with the final destination
 * of 16 bit no intermediate results above 32 bit make sense. Maybe we can change to signed 16 bit
 * multiplication in future and use 32 bit inputs only for shift operations. Or maybe we have
 * to make the resolution more flexible (and then really need 64 bits).
 *
 * this function is located in the configuration part of DTR, because it makes problems to use the
 * service lib within library files.
 *
 * \param        valInp
 * \param        valOffset
 * \param        valFact
 * \param        valScalingId
 * \param        valTarget
 * \return       the conversion result is returned
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 DTR_Conv(  sint32 valInp
                , sint32 valOffset
                , sint32 valFact
                , bool   valScalingId
                , uint8  valTarget)
{
    /* assignment of limit calculation types to different limit values */
    const sint32 DTR_ValType2CalcLim[] =
    {
        /* DTR_TST_VAL (min val signed)      */
        MINSINT16,
        /* DTR_TST_VAL (max val signed)      */
        MAXSINT16,
        /* DTR_UP_LIM (min val signed)       */
        -32767,
        /* DTR_UP_LIM (max val signed)       */
        MAXSINT16,
        /* DTR_LO_LIM (min val signed)       */
        -32768,
        /* DTR_LO_LIM (max val signed)       */
        0x7FFE,
        /* DTR_TST_VAL (min val unsigned)    */
        0,
        /* DTR_TST_VAL (max val unsigned)    */
        MAXUINT16,
        /* DTR_UP_LIM (min val unsigned)     */
        1,
        /* DTR_UP_LIM (max val unsigned)     */
        MAXUINT16,
        /* DTR_LO_LIM (min val unsigned)     */
        0,
        /* DTR_LO_LIM (max val unsigned)     */
        0xFFFE,
    };

    sint32 buffer;
    sint32 MinLimitVal;
    sint32 MaxLimitVal;
    
    uint32 temp;


    /* check the given value if it is a signed value and calculate upper and lower limit value */
    if(valScalingId != FALSE)
    {
        /* handle a signed value */

        /* Handle the limitation depending on specific target (Value, UpLim, LoLim) */
        /* get minimum limit of signed value */
        MinLimitVal = DTR_ValType2CalcLim[valTarget];
        /* get maximum limit of signed value */
        MaxLimitVal = DTR_ValType2CalcLim[valTarget + 1u];
    }
    else
    {
        /* handle a unsigned value */

        /* Handle the limitation depending on specific target (Value, UpLim, LoLim) */
        /* get minimum limit of signed value */
        MinLimitVal=DTR_ValType2CalcLim[valTarget + 6u];
        /* get maximum limit of signed value */
        MaxLimitVal=DTR_ValType2CalcLim[valTarget + 7u];
    }

    /* Convert value with offset and factor and do the limitation */
    if(valFact == 0)   /* if shift conversion necessary */
    {
        temp = ((uint32)valInp >> (uint32)valOffset);
        /* for shift use bit-mask, because limit makes no sense */
        temp = ((uint32)temp & (uint32) MaxLimitVal);
        buffer = (sint32)temp;
    }
    else               /* ordinary factor offset conversion necessary */
    {
        temp = ((uint32)(valFact) >> (uint32)4);
        buffer = valInp * (sint32)temp;
        temp = (((uint32)valFact & (uint32)0xF) - (uint32)1);
        temp = (uint32)((uint32)1 << temp);
        buffer += (sint32)temp;
        /* MISRA RULE 10.1 VIOLATION: right shift of signed value is here necessary and intentional */
        buffer = buffer >> (valFact & (sint32)0xF);

        buffer += valOffset;
        /* for factor offset calculation, limit the result to uint16 */
        buffer = (sint32) DSM_LimitS32(buffer, MinLimitVal, MaxLimitVal);
    }

    return((uint16) buffer);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


#if (OBD_PHYSMEDM_SY == 1)
/**
 ***************************************************************************************************
 * Convert internal used value (CAN conform) to K-Line conforming output value.
 *
 * Because K-Line can only handle positive unsigned 16bit values, a conversion from internal
 * signed values (CAN conform) to K-Line conforming output values is necessary.
 *
 * First a limit check of upper and lower limit is necessary.
 * Three cases are relevant:
 * 1)   upper limit is > 0 (positive) AND lower limit is >= 0 (positive with 0)
 *      -> original value is limited between 0 and MAXSINT32 (0x7FFFFFFF)
 *         then a simple calculation of absolute value is sufficient
 *         (original minimum limit is K-Line minimum limit (Absolute value of limit))
 *         (original maximum limit is K-Line maximum limit (Absolute value of limit))
 *
 * 2)   upper limit is <= 0 (negative with 0) AND lower limit is < 0 (negative)
 *      -> original value is limited between MINSINT32 (-2147483648) and 0,
 *         calculation of absolute value should be done,
 *         additional the original meaning of the limits should be exchanged
 *         This means: original minimum limit is K-Line maximum limit (Absolute value of limit)
 *                     original maximum limit is K-Line minimum limit (Absolute value of limit)
 *
 * 3)   upper limit is > 0 (positive) AND lower limit is < 0 (negative)
 *      -> there are two maximum limits, MaxLimit1 and Maxlimit2
 *         In case minimum limit is requested Component Id >= 0x80:
 *            - original value is limited between MINSINT32 (-2147483648) and 0,
 *            - calculation of absolute value should be done,
 *            - original minimum limit is K-Line maximum limit 2
 *              (Absolute value of original minimum limit)
 *         In case maximum limit is requested Component Id < 0x80:
 *            - original value is limited between 0 and MAXSINT32 (0x7FFFFFFF),
 *            - calculation of absolute value should be done,
 *            - original maximum limit is K-Line maximum limit 1
 *              (Absolute value of original maximum limit)
 *
 * This function is located in the configuration part of DTR, because it creates problems when
 * service lib functions are used within library files.
 *
 * \return    the information whether shift conversion was done is returned
 * \retval    *numCmpnId        Modified component ID
 * \retval    *valTst           Modified tester value
 * \retval    *valMinLimit      Modified minimum limit
 * \retval    *valMaxLimit      Modified maximum limit
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DTR_ConvKLineFrmt( uint8  * numCmpnId
                       , sint32 * valTst
                       , sint32 * valMinLimit
                       , sint32 * valMaxLimit)
{
    sint32 valOrigTst;      /* buffer for original Test Value */
    sint32 valOrigMinLimit; /* buffer for original Minimum Limit */
    sint32 valOrigMaxLimit; /* buffer for original Maximum Limit */
    uint8  retVal;          /* return value to indicate whether shift conversion was done */
    uint8  valnumCmpnId;    /* buffer for component ID  */

    /* get all original values  */
    valnumCmpnId    = *numCmpnId;
    valOrigTst      = *valTst;
    valOrigMinLimit = *valMinLimit;
    valOrigMaxLimit = *valMaxLimit;

    /* Check switch of selected calibration parameter if
       shift conversion by 0x8000 hex is necessary or if
       absolute value calculation is necessary */
    if(DTR_swtKLineOutVal_C == 0)
    {
        /* SW-Switch is DISABLED */
        /* component ID status is unchanged, dont't change it */
        retVal = DTR_CHCK_SHIFT_CONV;

        /* Shift conversion by 0x8000 hex is selected by application */
        * valTst      = valOrigTst      + (sint32)0x8000;
        * valMinLimit = valOrigMinLimit + (sint32)0x8000;
        * valMaxLimit = valOrigMaxLimit + (sint32)0x8000;
    }
    else
    {
        /* SW-Switch is ENABLED */
        /* Absolute Value calculation is selected by calibration */
        retVal= 0u;

        /* check the given limits to map the signed values to correct K-Line values */
        if( (valOrigMaxLimit > (sint32)0) && (valOrigMinLimit >= (sint32)0) )
        {
            /* Handle case 1
               upper limit is > 0 (positive) AND lower limit is > 0 (positive) */

            /* check here also if MinLimit = 0 and Test Value < 0 (negative) */
            if ((valOrigMinLimit == (sint32)0) && (valOrigTst < (sint32)0))
            {
                * valMinLimit = valOrigMinLimit + (sint32)1;
            }
            else
            {
                /* satisfy MISRA */
                ;
            }

            /* original value is limited between 0 and MAXSINT32 (0x7FFFFFFF)
               and the absolute value of given test value is calculated */
            * valTst = SrvB_Abs32(DSM_LimitS32(valOrigTst, 0, MAXSINT32));

        }
        else if( (valOrigMaxLimit <= (sint32)0) && (valOrigMinLimit < (sint32)0) )
        {
            /* Handle case 2
               upper limit is < 0 (negative) AND lower limit is < 0 (negative) */

            /* original value is limited between MINSINT32 (-2147483648) and 0
               and the absolute value of given test value is calculated */
            * valTst = SrvB_Abs32(DSM_LimitS32(valOrigTst, MINSINT32, 0));

            /* check the component ID */
            if(valnumCmpnId > 0x80u)
            {
                /* if minimum Limit, change to max Limit, reset bit 7 */
                /* MISRA RULE 43 VIOLATION: caused by mask operation  */
                * numCmpnId    &= (uint8) (~DTR_CMP_TYP_MSK);
                /* change min limit with the absolute value of given maximum limit */
                * valMinLimit = SrvB_Abs32(valOrigMaxLimit);
            }
            else
            {
                /* if maximum Limit, change to min Limit set bit 7 */
                * numCmpnId |= (uint8) DTR_CMP_TYP_MSK;
                /* change max limit with the absolute value of given minimum limit */
                * valMaxLimit = SrvB_Abs32(valOrigMinLimit);
            }
        }
        else if( (valOrigMaxLimit >= (sint32)0) && (valOrigMinLimit < (sint32)0) )
        {
            /* Handle case 3
               upper limit is > 0 (positive) AND lower limit is < 0 (negative) */

            /* change the component ID status  */
            if(valnumCmpnId > 0x80u)
            {
                /* if minimum Limit, change to second upper Limit, reset bit 7 */
                /* MISRA RULE 43 VIOLATION: caused by mask operation  */
                * numCmpnId    &= (uint8) (~DTR_CMP_TYP_MSK);
                /* The absolute value of given minimum limit is calculated = MaxLimit2 */
                * valMinLimit = SrvB_Abs32(valOrigMinLimit);
                /* original value is limited between MINSINT32 (-2147483648) and 0
                   and the absolute value of given test value is calculated */
                * valTst = SrvB_Abs32(DSM_LimitS32(valOrigTst, MINSINT32, 0));
            }
            else
            {
                /* dont't change the component Id ! Normal operation... */
                /* The absolute value of given maximum limit is calculated = MaxLimit1 */
                * valMaxLimit = SrvB_Abs32(valOrigMaxLimit);
                /* original value is limited between 0 and MAXSINT32 (0x7FFFFFFF)
                   and the absolute value of given test value is calculated */
                * valTst = SrvB_Abs32(SrvB_RangeLimiter_S32(valOrigTst, 0, MAXSINT32));
            }
        }
        else
        {
            /* satisfy MISRA */
            ;
        }
    }
    return(retVal);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif
