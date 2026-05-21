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


 /**************************************************************************************************
 *
 * Description : This process has several tasks:
 *
 *               1. The first task is to provide the state of the ignition angle release. Dependent
 *                  on the state of the vehicle motion function and the powertrain function the
 *                  information is generated: as soon as one of both functions sends an ignition
 *                  angle release, the state is reported in the concerned send message.
 *
 *               2. The second task is responsible for the minimum torque limitation. It provides a
 *                  send message containing an indicator for the process with the lowest torque
 *                  demand. A second message contains the torque value itself.
 *
 *               3. The third task is to provide a message containing an indicator for a process
 *                  demanding torque. Dependent on the priority each of the several functions is
 *                  checked. If a function is found requireing torque, an indicator in the send
 *                  message is set and the supervision is stopped.
 *
 *
 * component of: Vehicle
 *
 **************************************************************************************************/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"

#include "glbda_trqdem_inf.h"

/*
 ***************************************************************************************************
 * private Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * private Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * local Variables
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Description :  Initialise all messages
 *
 * Input messages:
 *
 * Output messages:
 *
 *
 ***************************************************************************************************
 */
void GlbDa_TrqDem_Proc_ini(void)
{

    /* Current Limitation from GlbDa */
	GlbDa_trqVehLimMin = GlbDa_trqVehLimMin_C;

   /* Current Limitation state from GlbDa */
   	GlbDa_stVehLimMin = GlbDa_stVehLimMin_C;

}

/**
 ***************************************************************************************************
 * Description : This process has several tasks:
 *
 *               1. The first task is to provide the state of the ignition angle release. Dependent
 *                  on the state of the vehicle motion function and the powertrain function the
 *                  information is generated: as soon as one of both functions sends an ignition
 *                  angle release, the state is reported in the concerned send message.
 *
 *               2. The second task is responsible for the minimum torque limitation. It provides a
 *                  send message containing an indicator for the process with the lowest torque
 *                  demand. A second message contains the torque value itself.
 *
 *               3. The third task is to provide a message containing an indicator for a process
 *                  demanding torque. Dependent on the priority each of the several functions is
 *                  checked. If a function is found requireing torque, an indicator in the send
 *                  message is set and the supervision is stopped.
 *
 * Input messages :     CoVeh_trqPrpLimErr
 *                      PT_rTrq
 *                      PT_stStabIntv
 *                      PT_stTraIntv
 *                      PT_trqLos
 *                      PT_trqTraPrt
 *                      SpdGov_st
 *                      VehMot_stLimDfftl
 *                      VehMot_stPrpAccPed
 *                      VehMot_stPrpCrCtl
 *                      VehMot_stPrpLLim
 *                      VehMot_stStabIntv
 *                      VehMot_trqPrtDfftl
 *
 * Output messages:     GlbDa_stTrqDem
 *                      GlbDa_stVehLimMin
 *                      GlbDa_trqVehLimMin
 *
 * Remarks     :
 *
 * Exceptions  :
 *
 *
 ***************************************************************************************************
 */
void GlbDa_TrqDem_Proc(void)
{
     /* Local variables declaration */
    uint16 stPrioTrqDem_u16;
    uint16 stTrqDem_u16    ;
    sint16 trqTmpMin;
    sint16 trqVehMot_s16;
    sint16 trqCoVeh_s16;

    uint8  stLimMinVM_u8  ;
    uint8  stLimMinPT_u8  ;
    uint8  stLimMinCoV_u8 ;
    uint8  stVehLimMin ;

    /* Initialise locals */
    stVehLimMin   = 0;
    trqTmpMin     = 0;
    trqVehMot_s16 = 0;
    trqCoVeh_s16  = 0;
    stTrqDem_u16      = 0;
    /* torque conversion from transmission output torque into clutch torque */
    trqVehMot_s16 = SrvB_Add16(SrvB_MulDiv32(VehMot_trqPrtDfftl, NORM_TRQ2TRQPRPHIGH, PT_rTrq),
    										 PT_trqLos);
    trqCoVeh_s16  = SrvB_Add16(SrvB_MulDiv32(CoVeh_trqPrpLimErr, NORM_TRQ2TRQPRPHIGH, PT_rTrq),
    										 PT_trqLos);

    /* Torque Limiation from Glbda */
    trqTmpMin          =  SrvB_Min_S16(trqVehMot_s16, trqCoVeh_s16);
    GlbDa_trqVehLimMin =  SrvB_Min_S16(trqTmpMin, (sint16)PT_trqTraPrt);


    /* To determine mimimum value */
    stLimMinVM_u8    = 0;
    stLimMinPT_u8    = 0;
    stLimMinCoV_u8   = 0;

    if(trqVehMot_s16 < trqCoVeh_s16)
    {
        if(trqVehMot_s16 < PT_trqTraPrt)
        {
            SrvB_SetBit(stLimMinVM_u8, GLBDA_TRQDEM_VEHMOT_BP);
    		stVehLimMin = stLimMinVM_u8;
        }
        else
        {
            SrvB_SetBit(stLimMinPT_u8, GLBDA_TRQDEM_PT_BP);
    		stVehLimMin = stLimMinPT_u8;
        }
    }
    else
    {
       	if(trqCoVeh_s16 < PT_trqTraPrt)
        {
           	SrvB_SetBit(stLimMinCoV_u8, GLBDA_TRQDEM_COVEH_BP);
    		stVehLimMin = stLimMinCoV_u8;
        }
        else
        {
            SrvB_SetBit(stLimMinPT_u8, GLBDA_TRQDEM_PT_BP);
    		stVehLimMin = stLimMinPT_u8;
        }
    }

    /* Update the message */
    GlbDa_stVehLimMin = stVehLimMin;


    /****************************    Calculation of Torque Demand    ******************************/

    if ( (SrvB_GetBit(PT_stTraIntv, COPT_EFFMOD_BP)) != FALSE )
    {
        stPrioTrqDem_u16 = GLBDA_STTRQDEM_EFFMOD_BP;
    }
    else if( ((SrvB_GetBit(PT_stTraIntv, COPT_TRAPRTINT_BP)) != FALSE )||
    	((SrvB_GetBit(PT_stTraIntv, COPT_TRAPRTEXT_BP)) != FALSE ))
    {
        stPrioTrqDem_u16 = GLBDA_STTRQDEM_TRAPRT_BP;
    }
    else if( (SrvB_GetBit(PT_stTraIntv, COPT_TRAINC_BP)) != FALSE )
    {
        stPrioTrqDem_u16 = GLBDA_STTRQDEM_TRAINC_BP;
    }
    else if( (SrvB_GetBit(PT_stTraIntv, COPT_TRADEC_BP)) != FALSE )
    {
        stPrioTrqDem_u16 = GLBDA_STTRQDEM_TRADEC_BP;
    }
    else if( (SrvB_GetBit(PT_stTraIntv, COPT_SLPLIM_BP)) != FALSE )
    {
        stPrioTrqDem_u16 = GLBDA_STTRQDEM_SLPLIM_BP;
    }
    else if(VehMot_stLimDfftl != FALSE)
    {
        stPrioTrqDem_u16 = GLBDA_STTRQDEM_VMLIM_BP;
    }
	else if( (TCSOVRDSTSCINC_SY == TCS_OVRDS_TSCINC) ? (((SrvB_GetBit(VehMot_stStabIntv, VEHMOT_TCS_BP)) != FALSE ) ||
             ((SrvB_GetBit(PT_stStabIntv    , COPT_TCS_BP)) != FALSE )) : ((SrvB_GetBit(VehMot_stStabIntv, VEHMOT_TCS_BP)) != FALSE ) )
    {
        stPrioTrqDem_u16 = GLBDA_STTRQDEM_TCS_BP;
    }
	else if( ((DCSOVRDSTSCDEC_SY == DCS_OVRDS_TSCDEC) || (DCSOVRDSTRAPRT_SY == DCS_OVRDS_TRAPRT)) ? ( ((SrvB_GetBit(VehMot_stStabIntv, VEHMOT_DCS_BP)) != FALSE ) ||
             ((SrvB_GetBit(PT_stStabIntv,     COPT_DCS_BP)) != FALSE) ) : ((SrvB_GetBit(VehMot_stStabIntv, VEHMOT_DCS_BP)) != FALSE) )
    {
        stPrioTrqDem_u16 = GLBDA_STTRQDEM_DCS_BP;
    }
    else if(VehMot_stPrpLLim != FALSE)
    {
        stPrioTrqDem_u16 = GLBDA_STTRQDEM_LLIM_BP;
    }
    else if(VehMot_stPrpCrCtl != FALSE)
    {
        stPrioTrqDem_u16 = GLBDA_STTRQDEM_CRCTL_BP;
    }
    else if(VehMot_stPrpAccPed != FALSE)
    {
        stPrioTrqDem_u16 = GLBDA_STTRQDEM_ACCPED_BP;
    }
    else if( (SrvB_GetBit(SpdGov_st, SPDGOV_TRQDEM)) != FALSE )
    {
        stPrioTrqDem_u16 = GLBDA_STTRQDEM_SPDGOV_BP;
    }
    else
    {
        stPrioTrqDem_u16 = GLBDA_STTRQDEM_NODEM_BP;
    }

	    /* update the message status for GlbDa Trq */
    GlbDa_stTrqDem = SrvB_SetBit(stTrqDem_u16, stPrioTrqDem_u16);

#if(SWSVW_ANTITRMP_SY !=FALSE)

    if( (SrvB_GetBit(VehMot_stStabIntv, VEHMOT_ANTITRMP_BP)) != FALSE )
	  {
	      /* update the message status for GlbDa Trq */
	    SrvB_PutBit(GlbDa_stTrqDem,GLBDA_STTRQDEM_ANTITRMP_BP,TRUE);
	  }
	else
      {
		/* update the message status for GlbDa Trq */
		SrvB_PutBit(GlbDa_stTrqDem,GLBDA_STTRQDEM_ANTITRMP_BP,FALSE);
      }

#endif

    GlbDa_stTqDmdVrbl = GlbDa_stTrqDem;
}
