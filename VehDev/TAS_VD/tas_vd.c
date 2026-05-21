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
/**************************************************************************************************/
/*                                                                                                */
/*     Includes                                                                                   */
/*                                                                                                */
/**************************************************************************************************/
#include "common.h"
#include "tas_vd_inf.h"


/**************************************************************************************************/
/*                                                                                                */
/* Init part of the VD Process for TAS DE                                                     */
/*                                                                                                */
/* Functional description : Initialization of variables                                           */
/*                                                                                                */
/**************************************************************************************************/


void TAS_VD_Proc_Ini(void)
{

    /* Initialize the output message to the ASW */
    TAS_aRaw = ACC_ZERO;
}

/**************************************************************************************************/
/*                                                                                                */
/* The VD Process for the TAS DE                                                                  */
/*                                                                                                */
/* Functional description : Replacement value in case of a sensor fault and                       */
/*                          performs signal quality evaluation                                    */
/*                                                                                                */
/**************************************************************************************************/

void TAS_VD_Proc(void)
{   uint8 dummy_dsm;    // dummy-variable for DSM_DebRepCheck-Return-Value (otherwise Misra-Warning)

    /* Static structure for the Transstage function */
    static DevLib_TransStageState TAS_TrnsStgState;

    /* Local structure for holding inputs to transstage function*/
    DevLib_TransStageInput TAS_TransStageInput;

    /* Temp varable for storing signal quality */
    uint8 stSignal;

    /* Initialise the structure -> very important */
    TAS_TransStageInput.stSig = DSM_QUAL_ALL_OK;

    /* Get the sensed value from DD */
    dummy_dsm = (uint8) DSM_DebRepCheck(DFC_SigTAS
                   ,((Com_aTrnvrs == MAXSINT16) ?
                     DSM_FAULT_PERCENT_100 : DSM_FAULT_PERCENT_00)
                   ,0
                   ,(uint32) DT
                   );

    /* TAS_a gets its value over CAN */
    TAS_TransStageInput.InVal = Com_aTrnvrs;

    /* reset error status*/
    TAS_TransStageInput.stErr = 0;

    /* Temporary defect ? */
    if (DSM_GetDscPermission(FId_TASCANFrzVal) == FALSE )
    {
      SrvB_SetBit(TAS_TransStageInput.stErr, TEMP_DEFECT);
    }
    /* Final defect ? */
    if ((DSM_GetDscPermission(FId_TASCANReplVal) == FALSE) || (Com_stTrnvrsAcc != FALSE))
    {
      SrvB_SetBit(TAS_TransStageInput.stErr, FINAL_DEFECT);
    }

    TAS_TransStageInput.ModVal = FALSE;

    TAS_aRaw = DevLib_TransStage(&TAS_TrnsStgState    /* static state structure */
                             ,&TAS_TransStageInput    /*Input Structure         */
                             ,&TAS_TransStg           /* Parameter Structure    */
                             ,&TAS_RmpSlp             /* Ramp slopes            */
                             ,DT);                    /* Sampling time          */

    /* Update the messages */
    stSignal = TAS_TransStageInput.stSig;

    /* Report the signal quality */
    DSM_RepSignalQuality(DSQ_TAS,stSignal);
}
