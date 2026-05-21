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


#define __BATTU_DD_C      /* Used by own header to determine that it is included by its owner.    */

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/
#include "common.h"             /* Common header                                                  */
#include "battu_dd_inf.h"       /* Batt device driver header                                      */
#include "battu_dd_priv.h"

/**************************************************************************************************/
/*                                                                                                */
/* INTERNAL VARIABLES:                                                                            */
/*                                                                                                */
/**************************************************************************************************/
static sint16 BattU_SensBuf[BATT_BUFLEN_MAX];   /* buffer used to store the 1ms values            */

static uint8  ctCurPos;  /* keeps track of the index of the buffer which is written most recently.*/

/**************************************************************************************************/
/* Function Name        : BattU_DDRead()                                                          */
/* Function description : This function performs the following actions                            */
/*                          -- Reads the battery voltage from ADC at intervals of 1ms             */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                                                                                                */
/*                                                                                                */
/* Return value         : Name                 Description                                        */
/*                                                                                                */
/*                                                                                                */
/* Side effect          : Name                  Description                                       */
/*                        ctCurPos              Points to the last ADC value                      */
/*                                                                                                */
/*                                                                                                */
/**************************************************************************************************/
void BattU_DDRead(void)
{
    /* Call the ADC function to read the value */
    --ctCurPos;

    /* Uint8 index value ctCurPos is adjusted to valid index values 0..(BATT_BUFLEN_MAX-1) */

    if (ctCurPos >= BATT_BUFLEN_MAX)
    {
        ctCurPos = (BATT_BUFLEN_MAX -1);
    }

    BattU_SensBuf[ctCurPos] = Adc_Get(BattU_I_A);

} /* end of the process */


/**************************************************************************************************/
/* Process Name     : BattU_DD_Proc_IniEnd()                                                      */
/* Process description : This process performs the following actions                              */
/*                          -- initialise the raw and physical battuery voltage to zero           */
/*                                                                                                */
/* Input parameters    : Name                 Description                                         */
/*                                                                                                */
/*                                                                                                */
/* Return value        : Name                 Description                                         */
/*                       BattU_uSens                                                              */
/*                       BattU_uRaw           Raw signal from battery (voltage)                   */
/*                                                                                                */
/**************************************************************************************************/
/* Initialisation Process                                                                         */
void BattU_DD_Proc_IniEnd(void)
{
    sint16 uRaw;
    uint8 index;

    /*Live value of battery voltage from adc*/
    uRaw =  Adc_Get(BattU_I_A);

    /* initialise the raw voltage to live value */
    BattU_uRaw = uRaw;

    /* initialise the sensed battuery voltage to the actual value */
    BattU_uSens = SrvX_IpoCurveS16(uRaw, BattU_uTransf_CUR);

    /* Initialise the buffer elements with live value */
    for(index = 0 ; index<BATT_BUFLEN_MAX; index++)
    {
        BattU_SensBuf[index] = uRaw;
    }

} /* Initialisation completed */

/**************************************************************************************************/
/* Process Name     : BattU_DD_Proc()                                                             */
/* Process description : This process performs the following actions                              */
/*                          -- Calculates the median of the values read over a 10 ms grid         */
/*                                                                                                */
/* Input parameters    : Name                 Description                                         */
/*                                                                                                */
/*                                                                                                */
/* Return value        : Name                 Description                                         */
/*                       BattU_uSens          Air mass after switch on correction                 */
/*                       BattU_uRaw           Raw signal from the sensor (voltage)                */
/*                                                                                                */
/**************************************************************************************************/
void BattU_DD_Proc(void)
{


    uint32 bMaxPos;   /* bit coded variable to indicate the index of the max value in the array*/
                      /*              during current iteration to check max value.             */


    sint16 uMax;       /* temporary variable used to keep track of max value. */

    uint8  ctMaxPos;   /* index of the max value of the array during current iteration */

    uint8  index1;

    uint8  index2;

    uint8  ctLastPos;  /* index of the buffer which is written most recently.*/

    uint8 numBattUMaxPos;  /* local variable to hold the value of max sample of battery voltage (BattU_numMaxPos_C) */

    uint8 numBattUBufLen;  /* local variable to hold the no of samples considered for processing (BattU_numBufLen_C) */



    /* initialise maximum value */
    uMax = U_ADC_MIN;
    ctMaxPos = 0;

    ctLastPos =  ctCurPos; /* assign the current buffer position */

    bMaxPos  = 0;

    /* copy the calibration parameters value to the local variables */
    numBattUMaxPos = BattU_numMaxPos_C;

    numBattUBufLen = BattU_numBufLen_C;

    for (index1 = 0 ; index1 < (numBattUMaxPos); index1++ )
    {
        /* initialise maximum value */
        uMax = U_ADC_MIN;
       /* BattU_numMaxPos_C iterations needed as BattU_numMaxPos_C'th largest element is required */

        for (index2 = 0 ; index2 <(numBattUBufLen); index2++)
        {
            /* exclude max value of previous iteration from being compared */
            if ((SrvB_GetBit(bMaxPos,index2) == FALSE) &&
            (BattU_SensBuf[(ctLastPos+index2) % BATT_BUFLEN_MAX] > uMax))
            {
                uMax = BattU_SensBuf[(ctLastPos+index2) % BATT_BUFLEN_MAX];

                ctMaxPos = index2;
            }
        }
        /* bit position reflects the position of max value of current iteration */
        SrvB_SetBit(bMaxPos,ctMaxPos);
    }

    BattU_uRaw =  uMax;

    /* transform the raw signal into battery voltage */
    BattU_uSens = SrvX_IpoCurveS16(BattU_uRaw, BattU_uTransf_CUR);
} /* end of the process */
