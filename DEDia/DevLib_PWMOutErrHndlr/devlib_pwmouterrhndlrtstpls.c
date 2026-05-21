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

#include "common.h"                        /* Common header for the project                       */
#include "devlib_pwmouterrhndlr_inf.h"     /* Own interface/imports header                        */


/*!
 ***************************************************************************************************
 * \fn Functions to set the argument stAttribute in DSM report function for OL
 * \brieg The additional argument stAttributes in DSM_DebRepCheck permits the transfer
 * of optional information and configures the "tested Detection" (to allow a function
 * specific computation of the "tested" flag.
 *
 *
 * \param  -  *PWMTstPlsStatStruct     - Static structure with stAttribute argument
 *         -  uint stAttribute         - Mask to set current bits in stAttribute
 *                                       See DSM documentation for possible Bit
 *
 * \return - uint current changed stAttribute
 ***************************************************************************************************
 */
uint DevLib_PWMOutErrHndlrTstPlsSetOLAttrbt(DevLib_PWMOutTstPlsStat_t  *PWMTstPlsStatStruct, uint stAttribute)
{
    /* Set argument for report with current parameter */
    PWMTstPlsStatStruct->stAttrbt_DFC_OL = stAttribute;
    return(PWMTstPlsStatStruct->stAttrbt_DFC_OL);
}

/*!
 ***************************************************************************************************
 * \fn Functions to set the argument stAttribute in DSM report function for SCB
 * \brieg The additional argument stAttributes in DSM_DebRepCheck permits the transfer
 * of optional information and configures the "tested Detection" (to allow a function
 * specific computation of the "tested" flag.
 *
 *
 * \param  -  *PWMTstPlsStatStruct     - Static structure with stAttribute argument
 *         -  uint stAttribute         - Mask to set current bits in stAttribute
 *                                       See DSM documentation for possible Bit
 *
 * \return - uint current changed stAttribute
 ***************************************************************************************************
 */
uint DevLib_PWMOutErrHndlrTstPlsSetSCBAttrbt(DevLib_PWMOutTstPlsStat_t  *PWMTstPlsStatStruct, uint stAttribute)
{
    /* Set argument for report with current parameter */
    PWMTstPlsStatStruct->stAttrbt_DFC_SCB = stAttribute;
    return(PWMTstPlsStatStruct->stAttrbt_DFC_SCB);
}

/*!
 ***************************************************************************************************
 * \fn Functions to set the argument stAttribute in DSM report function for SCG
 * \brieg The additional argument stAttributes in DSM_DebRepCheck permits the transfer
 * of optional information and configures the "tested Detection" (to allow a function
 * specific computation of the "tested" flag.
 *
 *
 * \param  -  *PWMTstPlsStatStruct     - Static structure with stAttribute argument
 *         -  uint stAttribute         - Mask to set current bits in stAttribute
 *                                       See DSM documentation for possible Bit
 *
 * \return - uint current changed stAttribute
 ***************************************************************************************************
 */
uint DevLib_PWMOutErrHndlrTstPlsSetSCGAttrbt(DevLib_PWMOutTstPlsStat_t  *PWMTstPlsStatStruct, uint stAttribute)
{
    /* Set argument for report with current parameter */
    PWMTstPlsStatStruct->stAttrbt_DFC_SCG = stAttribute;
    return(PWMTstPlsStatStruct->stAttrbt_DFC_SCG);
}

/*!
 ***************************************************************************************************
 * \fn Functions to set the argument stAttribute in DSM report function for OT
 * \brieg The additional argument stAttributes in DSM_DebRepCheck permits the transfer
 * of optional information and configures the "tested Detection" (to allow a function
 * specific computation of the "tested" flag.
 *
 *
 * \param  -  *PWMTstPlsStatStruct     - Static structure with stAttribute argument
 *         -  uint stAttribute         - Mask to set current bits in stAttribute
 *                                       See DSM documentation for possible Bit
 *
 * \return - uint current changed stAttribute
 ***************************************************************************************************
 */
uint DevLib_PWMOutErrHndlrTstPlsSetOTAttrbt(DevLib_PWMOutTstPlsStat_t  *PWMTstPlsStatStruct, uint stAttribute)
{
    /* Set argument for report with current parameter */
    PWMTstPlsStatStruct->stAttrbt_DFC_OT = stAttribute;
    return(PWMTstPlsStatStruct->stAttrbt_DFC_OT);
}



/**
 ***************************************************************************************************
 * Device library for error handling of PWM output power stages with
   switch control to enable/disable the test pulses.
 *
 *
 * \param  -  *rHWE           - Pointer to duty cycle value
 *         -  stPsDiaDisbl    - Switch to disable power stage diagnosis
 *         -  facBattCor      - Battery correction factor
 *         -  PWMSig          - PWM output signal name
 *         -  DFC_PsSCB       - DFC for short circuit to battery error
 *         -  DFC_PsSCG       - DFC for short circuit to ground error
 *         -  DFC_PsOL        - DFC for open load error
 *         -  DFC_PsOT        - DFC for Over temperature error
 *         -  *PWMParStruct   - Parameter structure
 *         -  *PWMStatStruct  - Static structure
 *         -  *PWMTstPlsStatStruct   - Static structure
 *         -  dT              - Process scheduling time
 *
 * \return - None (void)
 ***************************************************************************************************
 */
/* MISRA RULE 81 VIOLATION: The warning is taken care */
void DevLib_PWMOutErrHndlrTstPls( sint16           *rHWE        /* Pointer to duty cycle value */
                                 ,uint8            stPsDiaDisbl /* Switch to disable Ps diagnosis */
                                 ,sint16           facBattCor   /* Battery correction factor */
                                 ,Pwmout_signal_t  PWMSig       /* PWM output signal name */
                                 ,DSM_DFCType      DFC_PsSCB    /* DFC for short circuit to battery error*/
                                 ,DSM_DFCType      DFC_PsSCG    /* DFC for short circuit to ground error */
                                 ,DSM_DFCType      DFC_PsOL     /* DFC for open load error */
                                 ,DSM_DFCType      DFC_PsOT     /* DFC for Over temperature error */
                                 ,const DevLib_PWMOutPar_t   *PWMParStruct             /* Parameter structure */
                                 ,DevLib_PWMOutStat_t        *PWMStatStruct            /* Static structure */
                                 ,DevLib_PWMOutTstPlsStat_t  *PWMTstPlsStatStruct   /* Static structure */
                                 ,sint32                     dT                        /* Process scheduling time */
                                )
{

    /* Declaration of DevLib_PsDiag structure */
    DevLib_PsDiag_t PsDiagstruct;


    /* Copy the information into DevLib_PsDiag structures */
    PsDiagstruct.ctTstDne =  &(PWMStatStruct->ctTstDne);
    PsDiagstruct.stPrevTstRslt =  &(PWMStatStruct->stPrevTstRslt);
    PsDiagstruct.tmrTBtwTst =  &(PWMStatStruct->tmrTBtwTst);

    PsDiagstruct.tiBtwTstSCB_C =  PWMParStruct->tiBtwTstSCB_C;
    PsDiagstruct.tiBtwTstOT_C =  PWMParStruct->tiBtwTstOT_C;
    PsDiagstruct.numTstMax_C =  PWMParStruct->numTstMax_C;

    PsDiagstruct.stPsDiaDisbl = stPsDiaDisbl;
    PsDiagstruct.stDGKActv =  PWMStatStruct->stDGKActv;
    /* Interface for DE to Enable or Disable test-impulse */
    PsDiagstruct.swtTstPls = PWMTstPlsStatStruct->swtTstPls;
    /* DFC attributes */
    PsDiagstruct.stAttrbt_DFC_OL = PWMTstPlsStatStruct->stAttrbt_DFC_OL;
    PsDiagstruct.stAttrbt_DFC_SCB = PWMTstPlsStatStruct->stAttrbt_DFC_SCB;
    PsDiagstruct.stAttrbt_DFC_SCG = PWMTstPlsStatStruct->stAttrbt_DFC_SCG;
    PsDiagstruct.stAttrbt_DFC_OT = PWMTstPlsStatStruct->stAttrbt_DFC_OT;

    /* End of copying the information to DevLib_PsDiag structures */

    /* Get the error info from HWE */
    PsDiagstruct.stError = PwmOut_GetErrorInfo(PWMSig);


    /* Call the PsDiag() function to carry out the diagnosis */
    DevLib_PsDiag ( DFC_PsSCB
                   ,DFC_PsSCG
                   ,DFC_PsOL
                   ,DFC_PsOT
                   ,&PsDiagstruct
                  );



    /* Send the test impulse if informed by DevLib_PsDiag() */
    if (SrvB_GetBit(PsDiagstruct.stTstImp,DEVLIB_PSDIAG_TSTIMPREQ_BP) != FALSE)
    {
        PARAM_UNUSED(PwmOut_TstImp(PWMSig));
    }

    if (rHWE != NULL)
    {
        /**************************************************************************************/
        /* Do Battery voltage correction                                                      */
        /**************************************************************************************/
        /* If battery voltage correction is enabled */
        if (PWMParStruct->swtBattCor_C != FALSE)
        {
            /* Perform battery voltage correction */
            *rHWE = SrvB_MulDiv16(*rHWE,facBattCor,FACT_RES_REV);
        }
        /**************************************************************************************/
        /* Duty cycle limiting                                                                */
        /**************************************************************************************/
        *rHWE = SrvB_RangeLimiter_S16(*rHWE,PWMParStruct->rMin_C,PWMParStruct->rMax_C);
    }

    /* Update the debugging information if the Signal identifier value matches with the value in
    the Calibration parameter*/
    if (DevLib_PWMOutDbgSig_C == PWMSig)
    {
        DevLib_stPWMOutErr_mp =     PsDiagstruct.stError; /* Error info from HWE is updated to mp.
                                                This info is most important debugging information */

        /* Update the additional debugging information only if DEVLIB_DBG_SY is defined and it's
        value is 1. These mps are not required in series software */
        #ifdef DEVLIB_DBG_SY
        #if (DEVLIB_DBG_SY == 1)
        DevLib_stPWMOutTstImp_mp =  PsDiagstruct.stTstImp;
        DevLib_stPWMOutPrevTst_mp = PWMStatStruct->stPrevTstRslt;
        #endif
        #endif
    }

    /* This function is called to avoid the MISRA warning that the local variable is
       never used. This function does nothing. */
    PARAM_UNUSED(dT);
}
