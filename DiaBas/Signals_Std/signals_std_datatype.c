/*<RBHead>
 *************************************************************************
 * *
 * ROBERT BOSCH GMBH *
 * STUTTGART *
 * *
 * Alle Rechte vorbehalten - All rights reserved *
 * *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 * Administrative Information (automatically filled in by eASEE) *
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
 ***************************************************************************************************
 </RBHead>*/

/*
 *
 */

/**
 ***************************************************************************************************
 * Signals_GetIntDatTyp - Get the data-type of the internal message of a signal.
 *
 * This function returns the data-type of the internal message of a signal.
 *
 * \param       SigNum_t     Signal number whose data-type of the internal message is needed.
 *
 * \return      Returns the data-type of the internal message of the signal.
 *              The returns can be SIGNALS_DATATYPE_SINT8, SIGNALS_DATATYPE_SINT16,
 *              SIGNALS_DATATYPE_SINT32, SIGNALS_DATATYPE_UINT8, SIGNALS_DATATYPE_UINT16,
 *              SIGNALS_DATATYPE_UINT32, SIGNALS_DATATYPE_REAL32, SIGNALS_DATATYPE_BIT or
 *              SIGNALS_NOT_SUPPORTED
 ***************************************************************************************************
 */

#include "common.h"
#include "signals_inf.h"

#if (DIABAS_IFFLOATSIG_SC == 1)
Signals_Datatype_t Signals_GetIntDatTyp(Signals_Num_t SigNum_t)
{
    Signals_Datatype_t datatype_t = SIGNALS_NOT_SUPPORTED;
    /* Check if the Signal is valid of type standard */
    if (Signals_SigNumStd(SigNum_t))
    {
        /* Get the internal DataType and return */
        switch (Signals_GetType(SigNum_t))
        {
            case SIGNALS_SINT8 :
            {
                /* Datatype is sint8 */
                datatype_t = SIGNALS_DATATYPE_SINT8;
            }
            break;
            case SIGNALS_SINT16 :
            {
                /* Datatype is sint16 */
                datatype_t = SIGNALS_DATATYPE_SINT16;
            }
            break;
            case SIGNALS_SINT32 :
            {
                /* Datatype is sint32. */
                datatype_t = SIGNALS_DATATYPE_SINT32;
            }
            break;
            case SIGNALS_UINT8 :
            {
                /* Datatype is uint8 */
                datatype_t = SIGNALS_DATATYPE_UINT8;
            }
            break;
            case SIGNALS_UINT16 :
            {
                /* Datatype is uint16 */
                datatype_t = SIGNALS_DATATYPE_UINT16;
            }
            break;
            case SIGNALS_UINT32 :
            {
                /* Datatype is uint32.*/
                datatype_t = SIGNALS_DATATYPE_UINT32;
            }
            break;
            case SIGNALS_REAL32:
            {
                /* Datatype is real32.*/
                datatype_t = SIGNALS_DATATYPE_REAL32;
            }
            break;
            case SIGNALS_BIT:
            {
                datatype_t = SIGNALS_DATATYPE_BIT;
            }
            break;
            default:
            {
                /* Dummy */
            }
            break;
        }
    }
    return datatype_t;
}
#endif

/**
 ***************************************************************************************************
 * Signals_GetExtDatTyp - Get the data-type of the external value of a signal
 *
 * This function returns the data-type of the external value of a signal only if the bit-size of the
 * external value is a power of 2 and the size is not more than 4 bytes.
 *
 * \param       SigNum_t          Signal number whose data-type of the external datatype is needed.
 * \param       Norm              Normalization value, selects which external length is used to
 *                                determine the data-type.
 *
 * \return      Returns the data-type of the internal value of the signal.
 *              The returns can be SIGNALS_DATATYPE_SINT8, SIGNALS_DATATYPE_SINT16,
 *              SIGNALS_DATATYPE_SINT32, SIGNALS_DATATYPE_UINT8, SIGNALS_DATATYPE_UINT16,
 *              SIGNALS_DATATYPE_UINT32, SIGNALS_DATATYPE_REAL32, SIGNALS_DATATYPE_BIT,
 *              SIGNALS_NOT_SUPPORTED or SIGNALS_NO_DATATYPE.
 *
 *              SIGNALS_NO_DATATYPE is returned if the size is not a power of two, which is less
 *              than or equal to 32.
 ***************************************************************************************************
 */

#if (DIABAS_IFFLOATSIG_SC == 1)
Signals_Datatype_t Signals_GetExtDatTyp(Signals_Num_t SigNum_t, Signals_NormType_t Norm_t)
{
    Signals_Datatype_t datatype_t = SIGNALS_NOT_SUPPORTED;
    /* Check if the Signal is valid of type standard and if the NORM is valid */
    if ((Signals_SigNumStd(SigNum_t)) && (Signals_NormValid(Norm_t)))
    {
        #if SIGNALS_FLOAT_SUPPORTED == 1
        if(Signals_GetExtType(SigNum_t, Norm_t) == SIGNALS_EXT_REAL32)
        {
            datatype_t = SIGNALS_DATATYPE_REAL32;
        }
        else
        #endif
        {
            uint32 SigLngthBits = Signals_GetSigLngth(SigNum_t,  Norm_t);
            /* If the function Signals_SuppSignVals_Int returns "1" this indicates that the signal
             * has signed values supported and the data-type would be a signed one. */
            if (SigLngthBits == 8)
            {
                if (Signals_SuppSignVals_Int(SigNum_t))
                {
                    /* Datatype is sint8 */
                    datatype_t = SIGNALS_DATATYPE_SINT8;
                }
                else
                {
                    /* Datatype is uint8 */
                    datatype_t = SIGNALS_DATATYPE_UINT8;
                }
            }
            else if (SigLngthBits == 16)
            {
                if (Signals_SuppSignVals_Int(SigNum_t))
                {
                    /* Datatype is sint16 */
                    datatype_t = SIGNALS_DATATYPE_SINT16;
                }
                else
                {
                    /* Datatype is uint16 */
                    datatype_t = SIGNALS_DATATYPE_UINT16;
                }
            }
            else if (SigLngthBits == 32)
            {
                if (Signals_SuppSignVals_Int(SigNum_t))
                {
                    /* Datatype is sint32 */
                    datatype_t = SIGNALS_DATATYPE_SINT32;
                }
                else
                {
                    /* Datatype is uint32 */
                    datatype_t = SIGNALS_DATATYPE_UINT32;
                }
            }
            else
            {
                /* The Signal has a size that is not a power of 2 or the value is not <= 32. */
                datatype_t = SIGNALS_NO_DATATYPE;
            }
        }
    }
    return datatype_t;
}
#endif
