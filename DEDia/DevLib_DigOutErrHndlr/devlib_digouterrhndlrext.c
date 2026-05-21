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

/**
 ***************************************************************************************************
 * Device library for error handling of digital output power stages.
 *
 *
 * \param  -  stError            - Diagnosis information for the Ps.
 *         -  stPsDiaDisbl       - Switch to disable power stage diagnosis
 *         -  stTstImpEna        - Switch to enable test impulse
 *         -  DigOutSig          - Digital output signal name
 *         -  DFC_PsSCB          - DFC for short circuit to battery error
 *         -  DFC_PsSCG          - DFC for short circuit to ground error
 *         -  DFC_PsOL           - DFC for open load error
 *         -  DFC_PsOT           - DFC for Over temperature error
 *         -  *DigOutParStruct   - Parameter structure
 *         -  *DigOutStatStruct  - Static structure
 *         -  dT                 - Process scheduling time
 *
 * \return - None (void)
 ***************************************************************************************************
 */
void DevLib_DigOutErrHndlrExt( uint32           stError        /*Diagnosis information for the Ps.*/
                         ,uint8            stPsDiaDisbl      /*Switch to disable Ps diagnosis */
                         ,uint8            stTstImpEna       /*Switch to enable test impulse */
                         ,Dio_Signal_t     DigOutSig      /*Digital output signal name */
                         ,DSM_DFCType      DFC_PsSCB      /*DFC for short circuit to battery error*/
                         ,DSM_DFCType      DFC_PsSCG      /*DFC for short circuit to ground error */
                         ,DSM_DFCType      DFC_PsOL       /*DFC for open load error */
                         ,DSM_DFCType      DFC_PsOT       /*DFC for Over temperature error */
                         ,const DevLib_DigOutPar_t  *DigOutParStruct   /* Parameter structure */
                         ,DevLib_DigOutStat_t       *DigOutStatStruct  /* Static structure */
                         ,sint32                    dT               /* Process scheduling time DT*/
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
    /* Test impulse is always enabled */
    PsDiagstruct.swtTstPls = TRUE;
    /* DFC attributes set to default value */
    PsDiagstruct.stAttrbt_DFC_OL = FALSE;
    PsDiagstruct.stAttrbt_DFC_SCB = FALSE;
    PsDiagstruct.stAttrbt_DFC_SCG = FALSE;
    PsDiagstruct.stAttrbt_DFC_OT = FALSE;    

    /* End of copying the information to DevLib_PsDiag structure */

    /* Call the PsDiag() function to carry out the diagnosis */
    DevLib_PsDiag ( DFC_PsSCB
                   ,DFC_PsSCG
                   ,DFC_PsOL
                   ,DFC_PsOT
                   ,&PsDiagstruct
                  );


    /* Send the test impulse if the test impulse is enabled and test impulse is requested by
       DevLib_PsDiag(). The Actuator DE should have disabled the test impulse in case
       the actuator is not present on the ECU */
    if ((stTstImpEna != FALSE) && (SrvB_GetBit(PsDiagstruct.stTstImp,DEVLIB_PSDIAG_TSTIMPREQ_BP)))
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
