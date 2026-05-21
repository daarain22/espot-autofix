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


#define __BATTU_VD_C      /* Used by own header to determine that it is included by its owner.    */


/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/
#include "common.h"             /* Common header                                                  */
#include "battu_vd_inf.h"


/************************************************************************************************/
/* Prototypes for process                                                                       */
/************************************************************************************************/
uint8 BattU_DDGet_Err(void);                /* error state for transstage */
sint16 BattU_VD_CorFac(sint16 BattU_uLoc);  /* Function to calculate correction factor */
sint16 BattU_VD_NFltCorFac(void);           /* Function to caluculate filtered correction factor */


/**************************************************************************************************/
/*                                                                                                */
/* INTERNAL VARIABLES:                                                                            */
/*                                                                                                */
/**************************************************************************************************/
static sint32         tNFltfacCorPT1;                    /*structure for PT1 filter  */

/**************************************************************************************************/
/* Process Name     :BattU_VD_Proc_IniEnd()                                                          */
/* Process description : This process performs the following actions                              */
/*                         -- initialises the battery voltage to default value                    */
/*                         -- initialises the battery voltage correction factor to 1.0            */
/*                                                                                                */
/* Input parameters    : Name                 Description                                         */
/*                                                                                                */
/*                                                                                                */
/* Return value        : Name                 Description                                         */
/*                       BattU_u              Battery voltage value                               */
/*                       BattU_facCor         Battery voltage correction factor                   */
/*                       BattU_facCorNFlt     Engine speed depenendent Battery voltage correction */
/*                                            factor                                              */
/*                                                                                                */
/**************************************************************************************************/

void BattU_VD_Proc_IniEnd(void)
{
    sint16 u;
    sint16 fac;

    /* initialize the battery voltage with live value */
    u = BattU_uSens;
    BattU_u = u;
	/* initialize the filtered battery voltage with BattU_u */
	BattU_uFild = u;
    /* initialise the PT1 filter with real Battery Voltage */
    SrvX_PT1SetState(&tNFltfacCorPT1, u);

    /* call the macro to calculate the battery voltage correction factor */
    fac = BattU_VD_CorFac(u);
    BattU_facCor = fac;

    /* In init the filtered battery voltage correction factor is the same as unfiltered */
    BattU_facCorNFlt = fac;

    /* Rated Battery voltage selection based on whether 12V or 24V application is selected */
    if(BattU_swtRated_C == 0)
    {
        /* Passenger car application ( rated battery voltage = 14000 mv ) */
        BattU_uRated = U_RATED_PASS;
    }
    else
    {
        /* Truck application ( rated battery voltage = 28000 mv ) */
        BattU_uRated = U_RATED_TRUCK;
    }
} /* Initialisation completed */

/**************************************************************************************************/
/* Process Name     : BattU_VD_Proc()                                                             */
/* Process description : This process performs the following actions                              */
/*                         -- calculates the battery voltage                                      */
/*                         -- calculates the replacement value for battery voltage in case of     */
/*                            sensor errors                                                       */
/*                         -- calculates the battery voltage correction factor                    */
/*                                                                                                */
/* Input parameters    : Name                 Description                                         */
/*                       BattU_uRaw           Raw voltage from the battery voltage sensor         */
/*                       BattU_uSens          Linearized battery voltage signal                   */
/*                                                                                                */
/*                                                                                                */
/* Return value        : Name                 Description                                         */
/*                       BattU_u              Battery voltage value                               */
/*                       BattU_facCor         Battery voltage correction factor                   */
/*                       BattU_facCorNFlt     Engine speed depenendent Battery voltage correction */
/*                                            factor                                              *//*                                                                                                */
/**************************************************************************************************/

void BattU_VD_Proc(void)
{

    static DevLib_TransStageState BattU_TransStageState;   /* state structure for transstage      */
    /* Local structure for holding inputs to transstage function*/
    DevLib_TransStageInput        BattU_TransStageInput;

    uint8   stBatt;         /* signal status for the battery voltage sensor                       */
    uint    stDFC;          /* Temporary variable                                                 */

    BattU_TransStageInput.stSig = 0 ;

    /* check if the remote control is in operation */
    if(RmtC_Get_S16(RMTC_SIG_BATTU, &BattU_u))
    {
        /* set the signal status as OK */
        stBatt = DSM_SIGNAL_OK;

        /* reset the DFC for SRC */
        DSM_ResetDebounce(DFC_BattUSRCMin);
        DSM_ResetDebounce(DFC_BattUSRCMax);

        /* set the battery voltage correction factor as one */
        BattU_facCor = FACT_RES_REV;

        /* set the engine speed dependent batter voltage correction factor as one */
        BattU_facCorNFlt = FACT_RES_REV;
    }
    else
    {
        /* The input value is BattU_uSens */
        BattU_TransStageInput.InVal = BattU_uSens;

        BattU_TransStageInput.ModVal = NULL;

        /* Get the error status from DD through the function */
        BattU_TransStageInput.stErr = BattU_DDGet_Err();

        /* check whether the signal range for the battery voltage sensor is allowed or not */
        if(DSM_GetDscPermission(FId_BattUSRC))
        {
            /* perform the signal range check low and report the status to DFC */
            stDFC = DSM_DebRepCheck( DFC_BattUSRCMin
                                   ,((BattU_uRaw < BattU_uSRCMin_C) ? DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                                   ,0
                                   ,(uint32)DT
                                   );

            /* report the SRC Max only if the vehicle speed is above the threshold */
            if(VehV_v >= BattU_vSRCMaxLim_C)
            {
                stDFC = DSM_DebRepCheck( DFC_BattUSRCMax
                                       ,((BattU_uRaw > BattU_uSRCMax_C) ? DSM_CHECK_RESULT_DEF :DSM_CHECK_RESULT_OK)
                                       ,0
                                       ,(uint32)DT
                                       );
            }
            else
            {
                DSM_ResetDebounce(DFC_BattUSRCMax);
            }

        }
        else
        {
            /* the release conditions for the SRCs are not satisfied, reset the timers */
            DSM_ResetDebounce(DFC_BattUSRCMin);
            DSM_ResetDebounce(DFC_BattUSRCMax);

        }

        /* Call the transtage function to handle the replacement values */
        BattU_u = DevLib_TransStage(&BattU_TransStageState, /*  State structure        */
                                    &BattU_TransStageInput, /*  Input Structure        */
                                    &BattU_TransStg,        /* Constant Parameter struct */
                                    &BattU_RmpSlp,   /*Structure containing ramp slopes */
                                     DT   /*     Sampling time                             */
                                   );



        /* get the signal status from the Transstage function */
        stBatt = BattU_TransStageInput.stSig;

        /* call the macro to calculate the battery voltage correction factor */
        BattU_facCor = BattU_VD_CorFac(BattU_u);

        /* call the funtion to caluculate engine speed depenedent battery volatage correction factor */
        BattU_facCorNFlt = BattU_VD_NFltCorFac();

    }

    /* report the signal status to DSM */
    DSM_RepSignalQuality(DSQ_BattU, stBatt);

} /* end of the process */


/**************************************************************************************************/
/* Function Name        : BattU_DDGet_Err(()                                                      */
/* Function description : function to set error for transstage                                    */
/* Input parameters     : (FId_BattUFrzVal)     preliminary fault                                 */
/*                        (FId_BattUReplVal)    final fault                                       */
/* Return value         : stErr                 error state                                       */
/**************************************************************************************************/

    uint8 BattU_DDGet_Err(void)
    {
        uint8 stErr ; /*local variable to store the error status*/
        stErr = FALSE ;

        /* Temporary defect ? */
        if (!DSM_GetDscPermission(FId_BattUFrzVal))
        {
            /* Final defect ? */
            if (!DSM_GetDscPermission(FId_BattUReplVal))
            {
                SrvB_SetBit(stErr, FINAL_DEFECT);
            }

            SrvB_SetBit(stErr, TEMP_DEFECT);
       }

       return stErr ;
    }


/**************************************************************************************************/
/* Function Name        : BattU_VD_CorFac(()                                                      */
/* Function description : function to caluculate correction factor                                */
/* Input parameters     : BattU_u                 raw value of battery voltage                    */
/* Return value         : BattU_facCor            correction factor                               */
/**************************************************************************************************/

    sint16 BattU_VD_CorFac(sint16 BattU_uLoc)
    {
        /* if the battery voltage is zero then return one as the factor */
        if(BattU_uLoc == BATTU_ZERO_VOLT)
        {
            /* yes the battery voltage is zero return one as factor */
            return FACT_RES_REV;
        }
        else
        {
            /* battery voltage is not zero, calculate the correction factor */
            return SrvB_MulDiv16(BattU_uNrm_C, FACT_RES_REV, BattU_uLoc);
        }
    }



/**************************************************************************************************/
/* Function Name        : BattU_VD_NFltCorFac()                                                   */
/* Function description : function to caluculate the engine speed depenendent battery volatage    */
/*                        correction factor                                                       */
/* Input parameters     : BattU_u                 raw value of battery volatge                    */
/*                        Epm_nEng                engine speed                                    */
/* Return value         : facCorNFlt              correction factor                               */
/*                        None                                                                    */
/**************************************************************************************************/

    sint16 BattU_VD_NFltCorFac(void)
    {


        sint16 uBattUFltVal;                /* filtered output value of the battery volage */

        sint16 tNFltCorFac;                 /* curve output for engine speed dependent correction */

        sint32 tNFltPT1timeconst;           /* time constant for PT1 filter */


        /* get the time delay parameter for the filter depending on engine speed from the curve */
        tNFltCorFac = SrvX_IpoCurveS16(Epm_nEng , BattU_tiNFlt_CUR);

        /* Do the normalisation for matching the umershnung for filter time constant */
        tNFltPT1timeconst = SrvB_Div32(CONV_T1_16_2_TO_1_T1_32, tNFltCorFac);

        /* filter the raw voltage of the battery */
        uBattUFltVal = SrvX_PT1S16(BattU_u, &tNFltfacCorPT1, tNFltPT1timeconst, DT);
		BattU_uFild = uBattUFltVal;
		
        if(uBattUFltVal == BATTU_ZERO_VOLT)
        {
            /* filter output is zero so return one as the factor */
            return FACT_RES_REV;
        }
        else
        {
            /* filter output is not zero, calculate the correction factor */
            return SrvB_MulDiv16(BattU_uNrm_C, FACT_RES_REV, uBattUFltVal);
        }
    }
