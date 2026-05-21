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
#include "common.h"                          /* Common header for the project                     */
#include "devlib_digouterrhndlr_inf.h"       /* Own interface header for includes/imports         */


/*!
 ***************************************************************************************************
 * \fn Functions to set the argument stAttribute in DSM report function for OL
 * \brieg The additional argument stAttributes in DSM_DebRepCheck permits the transfer 
 * of optional information and configures the "tested Detection" (to allow a function 
 * specific computation of the "tested" flag.
 *
 *
 * \param  -  *DigOutTstPlsStatStruct  - Static structure with stAttribute argument
 *         -  uint stAttribute         - Mask to set current bits in stAttribute
 *                                       See DSM documentation for possible Bit
 *
 * \return - uint current changed stAttribute
 ***************************************************************************************************
 */
uint DevLib_DigOutErrHndlrTstPlsSetOLAttrbt(DevLib_DigOutTstPlsStat_t *DigOutTstPlsStatStruct, uint stAttribute)
{
    /* Set argument for report with current parameter */
    DigOutTstPlsStatStruct->stAttrbt_DFC_OL = stAttribute;
    return(DigOutTstPlsStatStruct->stAttrbt_DFC_OL);
}

/*!
 ***************************************************************************************************
 * \fn Functions to set the argument stAttribute in DSM report function for SCB
 * \brieg The additional argument stAttributes in DSM_DebRepCheck permits the transfer 
 * of optional information and configures the "tested Detection" (to allow a function 
 * specific computation of the "tested" flag.
 *
 *
 * \param  -  *DigOutTstPlsStatStruct  - Static structure with stAttribute argument
 *         -  uint stAttribute         - Mask to set current bits in stAttribute
 *                                       See DSM documentation for possible Bit
 *
 * \return - uint current changed stAttribute
 ***************************************************************************************************
 */
uint DevLib_DigOutErrHndlrTstPlsSetSCBAttrbt(DevLib_DigOutTstPlsStat_t *DigOutTstPlsStatStruct, uint stAttribute)
{
    /* Set argument for report with current parameter */
    DigOutTstPlsStatStruct->stAttrbt_DFC_SCB = stAttribute;
    return(DigOutTstPlsStatStruct->stAttrbt_DFC_SCB);
}

/*!
 ***************************************************************************************************
 * \fn Functions to set the argument stAttribute in DSM report function for SCG
 * \brieg The additional argument stAttributes in DSM_DebRepCheck permits the transfer 
 * of optional information and configures the "tested Detection" (to allow a function 
 * specific computation of the "tested" flag.
 *
 *
 * \param  -  *DigOutTstPlsStatStruct  - Static structure with stAttribute argument
 *         -  uint stAttribute         - Mask to set current bits in stAttribute
 *                                       See DSM documentation for possible Bit
 *
 * \return - uint current changed stAttribute
 ***************************************************************************************************
 */
uint DevLib_DigOutErrHndlrTstPlsSetSCGAttrbt(DevLib_DigOutTstPlsStat_t *DigOutTstPlsStatStruct, uint stAttribute)
{
    /* Set argument for report with current parameter */
    DigOutTstPlsStatStruct->stAttrbt_DFC_SCG = stAttribute;
    return(DigOutTstPlsStatStruct->stAttrbt_DFC_SCG);
}

/*!
 ***************************************************************************************************
 * \fn Functions to set the argument stAttribute in DSM report function for OT
 * \brieg The additional argument stAttributes in DSM_DebRepCheck permits the transfer 
 * of optional information and configures the "tested Detection" (to allow a function 
 * specific computation of the "tested" flag.
 *
 *
 * \param  -  *DigOutTstPlsStatStruct  - Static structure with stAttribute argument
 *         -  uint stAttribute         - Mask to set current bits in stAttribute
 *                                       See DSM documentation for possible Bit
 *
 * \return - uint current changed stAttribute
 ***************************************************************************************************
 */
uint DevLib_DigOutErrHndlrTstPlsSetOTAttrbt(DevLib_DigOutTstPlsStat_t *DigOutTstPlsStatStruct, uint stAttribute)
{
    /* Set argument for report with current parameter */
    DigOutTstPlsStatStruct->stAttrbt_DFC_OT = stAttribute;
    return(DigOutTstPlsStatStruct->stAttrbt_DFC_OT);
}




/**
 ***************************************************************************************************
 * Device library for error handling of digital output power stages 
   with switch control to enable/disable the test pulses
 *
 *
 * \param  -  stError            - Diagnosis information for the Ps.
 *         -  stPsDiaDisbl       - Switch to disable power stage diagnosis
 *         -  DigOutSig          - Digital output signal name
 *         -  DFC_PsSCB          - DFC for short circuit to battery error
 *         -  DFC_PsSCG          - DFC for short circuit to ground error
 *         -  DFC_PsOL           - DFC for open load error
 *         -  DFC_PsOT           - DFC for Over temperature error
 *         -  *DigOutParStruct   - Parameter structure
 *         -  *DigOutStatStruct  - Static structure
 *         -  *DigOutTstPlsStatStruct   - Static structure
 *         -  dT                 - Process scheduling time
 *
 * \return - None (void)
 ***************************************************************************************************
 */
/* MISRA RULE 81 VIOLATION: The warning is taken care */
void DevLib_DigOutErrHndlrTstPls( uint32         stError        /* Diagnosis information for the Ps*/
                               ,uint8            stPsDiaDisbl   /* Switch to disable Ps diagnosis */
                               ,Dio_Signal_t     DigOutSig      /* Digital output signal name */
                               ,DSM_DFCType      DFC_PsSCB      /* DFC for short circuit to battery error */
                               ,DSM_DFCType      DFC_PsSCG      /* DFC for short circuit to ground error */
                               ,DSM_DFCType      DFC_PsOL       /* DFC for open load error */
                               ,DSM_DFCType      DFC_PsOT       /* DFC for Over temperature error */
                               ,const DevLib_DigOutPar_t  *DigOutParStruct         /* Parameter structure */
                               ,DevLib_DigOutStat_t       *DigOutStatStruct        /* Static structure */
                               ,DevLib_DigOutTstPlsStat_t *DigOutTstPlsStatStruct  /* Static structure	*/
                               ,sint32                    dT                       /* Process scheduling time DT */
                              )
{

    /* Declaration of DevLib_PsDiag structure */
    DevLib_PsDiag_t PsDiagstruct;

    /* Copy the information into DevLib_PsDiag structure */
    PsDiagstruct.ctTstDne =  &(DigOutStatStruct->ctTstDne);
    PsDiagstruct.stPrevTstRslt =  &(DigOutStatStruct->stPrevTstRslt);
    PsDiagstruct.tmrTBtwTst =  &(DigOutStatStruct->tmrTBtwTst);

    PsDiagstruct.tiBtwTstSCB_C =  DigOutParStruct->tiBtwTstSCB_C;
    PsDiagstruct.tiBtwTstOT_C =  DigOutParStruct->tiBtwTstOT_C;
    PsDiagstruct.numTstMax_C =  DigOutParStruct->numTstMax_C;
    PsDiagstruct.stPsDiaDisbl = stPsDiaDisbl;
    PsDiagstruct.stError = stError;
    PsDiagstruct.stDGKActv =  DEVLIB_DGK_NOTACTV;
    /* Interface for DE to Enable or Disable test-impulse */
    PsDiagstruct.swtTstPls = DigOutTstPlsStatStruct->swtTstPls;
    /* DFC attributes */
    PsDiagstruct.stAttrbt_DFC_OL = DigOutTstPlsStatStruct->stAttrbt_DFC_OL;
    PsDiagstruct.stAttrbt_DFC_SCB = DigOutTstPlsStatStruct->stAttrbt_DFC_SCB;
    PsDiagstruct.stAttrbt_DFC_SCG = DigOutTstPlsStatStruct->stAttrbt_DFC_SCG;
    PsDiagstruct.stAttrbt_DFC_OT = DigOutTstPlsStatStruct->stAttrbt_DFC_OT;    
    
    /* End of copying the information to DevLib_PsDiag structure */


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
         PARAM_UNUSED(Dio_TstImpFunc(DigOutSig));
    }



    /* Update the debugging information if the Signal identifier value matches with the value in
    the Calibration parameter*/
    if (DevLib_DigOutDbgSig_C == DigOutSig)
    {
        /************ Update the debugging information *********************/

        DevLib_stDigOutErr_mp =     stError; /* Error info from HWE is updated to mp.
                                                This info is most important debugging information */

        /* Update the additional debugging information only if DEVLIB_DBG_SY is defined and it's
        value is 1. These mps are not required in series software */
        #ifdef DEVLIB_DBG_SY
        #if (DEVLIB_DBG_SY == 1)
        DevLib_stDigOutTstImp_mp =  PsDiagstruct.stTstImp;
        DevLib_stDigOutPrevTst_mp = DigOutStatStruct->stPrevTstRslt;
        #endif
        #endif
    }
    /*********** End of updating the debug information ******************/

    /* This function is called to avoid the MISRA warning that the local variable is
       never used. This function does nothing. */
    PARAM_UNUSED(dT);
}
