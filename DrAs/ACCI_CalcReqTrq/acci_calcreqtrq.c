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
 *
 * Description :
 * The calcreqtrq component provides the desired torque after plausibility check, when any of the Can error
 * ,Defective torque over can doesn't occur. 
 ***************************************************************************************************
 */

/***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#ifndef _COMMON_H
#include "common.h"
#endif

#ifndef _ACCI_CALCREQTRQ_INF_H
#include "acci_calcreqtrq_inf.h"
#endif

#ifndef _ACCI_CALCREQTRQ_PRIV_H
#include "acci_calcreqtrq_priv.h"
#endif

/*--------------------------------------------------------------------------------------------------
 * Variables
 *--------------------------------------------------------------------------------------------------
 */
/*--------------------------------------------------------------------------------------------------
 * Processes
 *--------------------------------------------------------------------------------------------------
 */


/***************************************************************************************************
 *
 * Created     :   2006/04/20  Sai Mahesh (RBIN/EDS1) 
 * Description :   Initialization of all export messages
 *
 * Output Messages: 
 *                  ACCI_trqDesRaw
 * Remarks     :
 * Exceptions  : none
 *
 ***************************************************************************************************
 */
#if(TRQINF_SY == 1) /*Compiler switch start for selection of Audi Torque ACC*/
static sint32 trqACCDes;         /* state of Ramp */
static sint32 rmpSlope;          /*slope variable for ramp*/
static sint16 stRmp;            /* Direction of Ramp  */
static bool   rmpInit;         /* local flag variable for ramp initialisation*/
#endif  /*end of the compiler switch TRQINF_SY */

void ACCI_CalcReqTrq_Proc_Ini(void)
{
    #if(TRQINF_SY == 1) /*Compiler switch start for selection of Audi Torque ACC
                         AUDI-ACC is selected and ACC1 is a receive frame */

    /*initialization of send messages */
    ACCI_trqDesRaw  = TRQPRPHIGH_MIN;
    #endif   /*End of compiler switch TRQINF_SY*/
}

/***************************************************************************************************
 *
 * Created     :   2006/04/05  Sai Mahesh (RBIN/EDS1)
 *
 * Description :   The ACCI_CalcReq checks for the plausiblity of the received data for
 *                 torque interface. The plausiblity check is done for desired torque.
 *                 
 *
 * Output Messages: 
 *                 ACCI_trqDesRaw
 *
 * Remarks     :
 * Exceptions  : none
 *
 ***************************************************************************************************
 */

void ACCI_CalcReqTrq_Proc(void)
{
    #if(TRQINF_SY == 1) /*Compiler switch start for selection of Audi Torque ACC
                         AUDI-ACC is selected and ACC1 is a receive frame */

    bool   swtTrqDesRaw; /* Local variable for updating ACCI_swtTrqDesRaw_mp     */
    sint32 trqWhlMin;         /* local variable to store the powertrain minimum engine wheel torque or accped minimum wheel torque */
    SrvX_RampParam_t trqACCTO;    /* parameter set for ramp */
    /* Initialise the Local variable */
    swtTrqDesRaw = FALSE;   /* Local variable for holding the ACCI_swtTrqDesRaw_mp */

#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    /* At Master / Slave System, the acci_calcreqtrq will only be calculated on Master */
    if (HESrv_stMSid == HESRV_SLAVE)
    {
        return;
    }
#endif
    /*  if Vehicle speed Governing is enabled AND ACC is selected  */
    /*  AND ACC Demand bit set AND No defective torque received over CAN(100%) */
    /*  AND no CAN ERROR for ACC Message */
    if (  ACC_bAccIntv
       && (DSM_GetDscPermission(FId_ACCITrqRawDef))
       && DSM_GetDscPermission(FId_ACCICanErr)
       )
    {
        swtTrqDesRaw = TRUE;   /* Local variable for holding the ACCI_swtTrqDesRaw_mp */

        /* Main switch off */
        if (CrC_stKey == ACCI_TRQMAINSWTOFF)
        {
            ACCI_trqDesRaw   = TRQPRPHIGH_MIN;
        }
        /* Main switch on */
        /* updating ACCI_trqDesRaw with Can info */
        else
        {
            /*if there is no short timeout error for ACC1 frame*/            
            if(DSM_GetDscPermission(FId_ACCI_ACC1TO))
            {
                /*Initialise with desired torque received from CAN*/
                ACCI_trqDesRaw   = ACC_trqDes;
                /*Timeout error had been healed */
                rmpInit = FALSE;
            }
            else
            {
                /*ACC1 Short Timeout error had occured*/
                if(rmpInit == FALSE)
                {
                    /*updation of desired torque with the last valid value of ACC_trqDes*/
                    trqACCDes = ACCI_trqDesRaw;
                    rmpInit = TRUE;
                    /*ramp slope calculation based on the last valid value of ACC_trqDes*/                               
                    rmpSlope = (sint32)SrvB_MulDiv32(ACCI_trqDesRaw,(sint32)TRQPRP_RMP_RES,ACCI_tiACC1TO_C);
                    /*taking absoulute value of the ramp slope calculated*/
                    rmpSlope=SrvB_Abs32(rmpSlope);
                    /*setting the direction of the ramp to avoid sudden jumps*/
                    stRmp = RAMP_END;
                }
               
                /* RAMP Slope Updation*/
                trqACCTO.SlopePos = rmpSlope;
                trqACCTO.SlopeNeg = trqACCTO.SlopePos;
                #if (HEVTYP_SY > 0)
                        (trqWhlMin = AccPed_trqWhlMin);
                #else
                        (trqWhlMin = PT_trqWhlMinEng);
                #endif
                /* MISRA RULE 86 VIOLATION:  */
                /*Ramping down to the minimum wheel torque*/
                ACCI_trqDesRaw = SrvX_Ramp(trqWhlMin
                                         ,&trqACCDes
                                         ,&stRmp
                                         ,&trqACCTO
                                         ,DT /* sample time */
                                         );


            }
        }
    }
    /*updating ACCI_trqDesRaw to default value*/
    else
    {
        ACCI_trqDesRaw   = TRQPRPHIGH_MIN;
    }
    /* update all the measuring points
    swtTrqDesRaw     => ACCI_swtTrqDesRaw_mp */

    ACCI_swtTrqDesRaw_mp = swtTrqDesRaw;
    #endif   /*End of compiler switch TRQINF_SY*/


}
