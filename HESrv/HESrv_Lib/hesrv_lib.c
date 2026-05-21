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

#include "hesrv_lib_inf.h"

/**
 ***************************************************************************************************
 * Co-ordination function to calculate co-ordinated messages.
 *
 * By setting the variable "numSwtVal" it is determinated how the two inputs are
 * co-ordinated.
 *
 * \param               numSwtVal  select the kind of co-ordination
 * \param               msg1       first value to be co-ordinated
 * \param               msg2       second value to be co-ordinated
 * \return              returns    min,max,sum or avg of the two values
 * \retval              returns the result of the calculation selected by numSwtVal
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

/*Functions are only needed if control unit is not VCU or HCU*/
#if ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )

sint16 HESrv_CoSwtS16 ( uint8  numSwtVal,
                        sint16 msg1,
                        sint16 msg2)
{
    sint16 msgSnglSrc;

    /* Application switch for the selection of the result calculation */
    switch (numSwtVal)
    {
        case HESRV_COSWTMIN :
        {
            /* minimum of the two messages from two banks B1 and B2 */
            msgSnglSrc = SrvB_Min_S16(msg1,msg2);
            break;
        }
        case HESRV_COSWTMAX :
        {
            /* maximum of the two messages from two banks B1 and B2 */
            msgSnglSrc = SrvB_Max_S16(msg1,msg2);
            break;
        }
        case HESRV_COSWTSUM :
        {
            /* sum of the two messages from two banks B1 and B2 */
            msgSnglSrc = SrvB_Add16((sint32) msg1,(sint32) msg2);
            break;
        }
        case HESRV_COSWTAVG :
        default:
        {
            /* average of two messages from two banks B1 and B2 */
            msgSnglSrc = (sint16) SrvB_Average((sint32) msg1,(sint32) msg2);
            break;
        }
    }
    return msgSnglSrc;
}


/**
 ***************************************************************************************************
 * Service function to calculate bank specific values out of cylinder specific values.
 *
 * By setting the variable "numSwtVal" it is determinated how the inputs are co-ordinated.
 *
 * \param               ptrData     pointer to data array (must be size NUMCYLACT_SY)
 * \param               numSwtCalc  select the kind of calculation
 * \param               stBnk       selects the bank of calculation
 * \param               numCyl      number of cylinders. Set Epm_numCyl (DS), or NUMCYLACT_SY (GS).
 * \return              returns     min,max or avg of the cylinder specific values
 * \retval              returns the result of the calculation selected by numSwtVal
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
sint16 HESrv_BnkCalcS16(const sint16 *ptrData, uint8 numSwtCalc, uint8 stBnk, uint8 numCyl)
{
    sint32 sumVal;
    sint16 retVal;
    sint16 cntCalcCyl;
    uint8  stFirst;
    uint8  ctCyl;

    stFirst = 0;
    cntCalcCyl = 0;
    sumVal = 0;
    retVal = 0;


    for (ctCyl=0; ctCyl<numCyl; ctCyl++)
    {
        if (stBnk == HESrv_numBnk_CA[ctCyl])
        {
            /* increase the number of values belonging to the bank */
            cntCalcCyl++;

            if (stFirst == 0)
            {
                /* first value for initialisation */
                stFirst = 1;
                retVal = ptrData[ctCyl];
                sumVal = ptrData[ctCyl];
            }
            else
            {
                switch (numSwtCalc)
                {
                    case HESRV_COSWTMIN :
                    {
                        /* minimum of the cylinder values of a bank */
                        retVal = SrvB_Min_S16(retVal, ptrData[ctCyl]);
                        break;
                    }
                    case HESRV_COSWTMAX :
                    {
                        /* maximum of the cylinder values of a bank */
                        retVal = SrvB_Max_S16(retVal, ptrData[ctCyl]);
                        break;
                    }
                    case HESRV_COSWTAVG :
                    default:
                    {
                        /* sum of the cylinder values of a bank */
                        sumVal = SrvB_Add32(sumVal, ptrData[ctCyl]);
                        break;
                    }
                }
            }
        }
    }

    /* calculate return value */
    switch (numSwtCalc)
    {
        case HESRV_COSWTMIN :
        {
            break;
        }
        case HESRV_COSWTMAX :
        {
            break;
        }
        case HESRV_COSWTAVG :
        default:
        {
            /* average of the cylinder values of a bank */
            if (cntCalcCyl > 0)
            {
                retVal = SrvB_Div16(sumVal, cntCalcCyl);
            }
            break;
        }
    }

    return (retVal);
}


/**
 ***************************************************************************************************
 * Service function to calculate ECU specific values out of cylinder specific values.
 *
 * By setting the variable "numSwtVal" it is determinated how the inputs are co-ordinated.
 *
 * \param               ptrData     pointer to data array (must be size NUMCYLACT_SY)
 * \param               numSwtCalc  select the kind of calculation
 * \param               stBnk       selects the bank of calculation
 * \param               numCyl      number of cylinders. Set Epm_numCyl (DS), or NUMCYLACT_SY (GS).
 * \return              returns     min,max or avg of the cylinder specific values
 * \retval              returns the result of the calculation selected by numSwtVal
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
sint16 HESrv_ECUCalcS16(const sint16 *ptrData, uint8 numSwtCalc, uint8 stMS, uint8 numCyl)
{
    sint32 sumVal;
    sint16 retVal;
    sint16 cntCalcCyl;
    uint8  stFirst;
    uint8  ctCyl;

    stFirst = 0;
    cntCalcCyl = 0;
    sumVal = 0;
    retVal = 0;


    for (ctCyl=0; ctCyl<numCyl; ctCyl++)
    {
        if ((stMS == HESrv_stRmtInjVlv_CA[ctCyl])||( stMS == HESRV_ONEBOX) )

        {
            /* increase the number of values belonging to the bank */
            cntCalcCyl++;

            if (stFirst == 0)
            {
                /* first value for initialisation */
                stFirst = 1;
                retVal = ptrData[ctCyl];
                sumVal = ptrData[ctCyl];
            }
            else
            {
                switch (numSwtCalc)
                {
                    case HESRV_COSWTMIN :
                    {
                        /* minimum of the cylinder values of a bank */
                        retVal = SrvB_Min_S16(retVal, ptrData[ctCyl]);
                        break;
                    }
                    case HESRV_COSWTMAX :
                    {
                        /* maximum of the cylinder values of a bank */
                        retVal = SrvB_Max_S16(retVal, ptrData[ctCyl]);
                        break;
                    }
                    case HESRV_COSWTAVG :
                    default:
                    {
                        /* sum of the cylinder values of a bank */
                        sumVal = SrvB_Add32(sumVal, ptrData[ctCyl]);
                        break;
                    }
                }
            }
        }
    }

    /* calculate return value */
    switch (numSwtCalc)
    {
        case HESRV_COSWTMIN :
        {
            break;
        }
        case HESRV_COSWTMAX :
        {
            break;
        }
        case HESRV_COSWTAVG :
        default:
        {
            /* average of the cylinder values of a bank */
            if (cntCalcCyl > 0)
            {
                retVal = SrvB_Div16(sumVal, cntCalcCyl);
            }
            break;
        }
    }

    return (retVal);
}


/**
 ***************************************************************************************************
 *
 * HESrv_Seg1_Proc may be used instead of Distab_Seg1_Proc of at the scheduling, in os_sched_dy.xml
 * file. It is used for measurement point visualisation in INCA.
 * \param               void
 * \return              void
 ***************************************************************************************************
 */
 #if HESRV_SEGPROCENA_SC > 0
void HESrv_Seg1_Proc(void)
{
    if ((EpmSeq_numInt==HESrv_swtSeg1_C) || (HESrv_swtSeg1_C==255))
    {
        /* Measurement process name has changed in MDG1 */
        #if(ECU_GENR_SY == 6)
        	rba_Distab_Seg1_Proc();
        #else
        	Distab_Seg1_Proc();
        #endif
    }
}
 #endif /*end of HESRV_SEGPROCENA_SC > 0*/

#endif /*end of ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )*/
