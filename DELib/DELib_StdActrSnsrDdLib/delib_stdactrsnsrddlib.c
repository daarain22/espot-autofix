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
 * $FDEF______:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef _DELIB_STDACTRDDSENSLIB_C
#define _DELIB_STDACTRDDSENSLIB_C  /* Used by own header to determine that it is included by its owner.    */

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/


#include "delib_stdactr_auto.h"


#if defined ( COL_STDACTR_FEAT )
#if (COL_STDACTR_FEAT == 1)
#include "delib_stdactrsnsrddlib_inf.h"
#include "delib_stdactrsnsrdd.h"
#include "delib_stdactrlib.h"
#include "delib_stdactrsnsrddLib.h"


/*******************************************Init***************************************************/
/**************************************************************************************************/
/* Function Name        : DELib_StdActrDDSens()                                                         */
/* Function description :                                                                         */
/* Input parameters     : Name                 Description                                        */
/*                        None                                                                    */
/* Return value         : Name                 Description                                        */
/*                        None                                                                    */
/**************************************************************************************************/
  void DELib_StdActrDDSens( ActrElec_DDSens                  *msg,
							ActrElec_DDSensStat              *stat,
							uint32                           swtConf_C,
							uint32                           swtConf2_C,
							DELib_StdActr_Cal_t            const  *cal,

							sint32 							 Dt)

{

/**************************************************************************************************/
/**************************************************************************************************/
/*                     ######  ######   #####                                                     */
/*                     #     # #     # #     #  ######  #    #   ####                             */
/*                     #     # #     # #        #       ##   #  #                                 */
/*                     #     # #     #  #####   #####   # #  #   ####                             */
/*                     #     # #     #       #  #       #  # #       #                            */
/*                     #     # #     # #     #  #       #   ##  #    #                            */
/*                     ######  ######   #####   ######  #    #   ####                             */
/**************************************************************************************************/
/**************************************************************************************************/
    /* MISRA RULE 12.7 VIOLATION */
    /* MISRA RULE 10.1 VIOLATION */

#if (DELIB_RQONE00446098_SC == 1 && COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
    DevLib_TransStageInput Actr_TransStageInput; /* Local structure for transstage function       */
    /*Initialise the structure*/
    Actr_TransStageInput.stSig = DSM_QUAL_ALL_OK;

    /* Initialise error status */
    Actr_TransStageInput.stErr = 0;
#endif
	if(!(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_SWSHARING_BP)))
    {
     *msg->rAct = SrvX_PT1S16((SrvB_RangeLimiter_S16( msg->rDesVal, PRC_ZERO, PRC_100)),
                                          &stat->rDesValFltState,
                                          cal->tiDesValFlt_C,
                                          Dt);
	}


/**************************************************************************************************/
/**************************************************************************************************/
/*                                                                                                */
/*                     ######    ###   #######           ###   #     #                            */
/*                     #     #    #    #     #            #    ##    #                            */
/*                     #     #    #    #     #            #    # #   #                            */
/*                     #     #    #    #     #  #####     #    #  #  #                            */
/*                     #     #    #    #     #            #    #   # #                            */
/*                     #     #    #    #     #            #    #    ##                            */
/*                     ######    ###   #######           ###   #     #                            */
/*                                                                                                */
/**************************************************************************************************/
#if(COL_DIGINCAL_FEAT == 1)  
  if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIGINCAL_BP))
    {
        SrvB_PutBitU32(msg->stMonSens, DELIB_STDACTR_STMONDDSENS_STRAW_BP, msg->stRaw);

       DELib_GlbAdp_DDSens( &msg->stRaw,       /* -> zu entprellende Raw-Wert   */
                            (bool)SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_INVDIGIN_BP),
                            stat->stDebSens,  /* -> Static Struktur            */
                            *msg->DigInCal,    /* -> Parameter-Struktur         */
                            Dt);

       SrvB_PutBitU32(msg->stMonSens, DELIB_STDACTR_STMONDDSENS_STSENS_BP, msg->stRaw);
	   msg->stActmsg = msg->stRaw;
    }
	else 
#endif
	{
		if(!SrvB_GetBitU32_B(swtConf2_C, DELIB_STDACTR_SWTCONF2_DIGINSENS1EXT_BP))
		{
		msg->stActmsg = msg->stDesValmsg;
		}
	}
/*****************************************************************************************************************/
#if(COL_DIGINCAL2_FEAT == 1)    
	if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIGINCAL2_BP))
    {
        SrvB_PutBitU32(msg->stMonSens, DELIB_STDACTR_STMONDDSENS_STRAW2_BP, msg->stRaw2);

       DELib_GlbAdp_DDSens( &msg->stRaw2,          /* -> zu entprellende Raw-Wert   */
                            (bool)SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_INVDIGIN2_BP),
                            stat->stDebSens2,     /* -> Static Struktur            */
                            *msg->DigInCal2,       /* -> Parameter-Struktur         */
                            Dt);

       SrvB_PutBitU32(msg->stMonSens, DELIB_STDACTR_STMONDDSENS_STSENS2_BP, msg->stRaw2);
	   *msg->stAct2msg = msg->stRaw2;
    }

#endif

/* update debounced digital input from Stdsens to StdActr*/
#if(COL_DIGINSENS1EXT_FEAT == 1)
if(SrvB_GetBitU32_B(swtConf2_C, DELIB_STDACTR_SWTCONF2_DIGINSENS1EXT_BP))
{
  SrvB_PutBitU32(msg->stMonSens, DELIB_STDACTR_STMONDDSENS_STSENS_BP, msg->stAct1);
  msg->stRaw = msg->stAct1;
}
#endif

#if(COL_DIGINSENS2EXT_FEAT == 1)
if(SrvB_GetBitU32_B(swtConf2_C, DELIB_STDACTR_SWTCONF2_DIGINSENS2EXT_BP))
{
  SrvB_PutBitU32(msg->stMonSens, DELIB_STDACTR_STMONDDSENS_STSENS2_BP, msg->stAct2);
  msg->stRaw2 = msg->stAct2;
}

#endif


	//Endstop sensor active.

    if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_ENDSTOPSENS_BP))
    {
       if(msg->stRaw)
       {
          *msg->rAct = PRC_100;
       }
       else
       {
           *msg->rAct   = SrvB_Min_S16(*msg->rAct,PRC_100-1);
       }
    }

    if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_ENDSTOPSENS2_BP))
    {
       if(msg->stRaw2)
       {
          *msg->rAct = PRC_ZERO;
       }
       else
       {
           *msg->rAct   = SrvB_Max_S16(*msg->rAct,PRC_ZERO+1);
       }
    }

		//Plausibility
	#if(COL_PLAUSIBILITY_FEAT == 1)
		if((SrvB_GetBitU32_B(swtConf_C,DELIB_STDACTR_SWTCONF_PLAUSIBILITY_BP)) )
		{
			if(SrvB_GetBitU8_B(msg->stPlaus,CTRLDEMIN_BP))
			{
				*msg->rAct   = SrvB_Min_S16(*msg->rAct,PRC_100-1);
			}
			else if(SrvB_GetBitU8_B(msg->stPlaus,CTRLDEMAX_BP))
			{
			    *msg->rAct   = SrvB_Max_S16(*msg->rAct,PRC_ZERO+1);
			}
			else
			{

			}

			if(SrvB_GetBitU32_B(msg->stMon, DELIB_STDACTR_STMON_PLAUSINHIBIT_BP))
			{
				//What should be the value of rAct when the plausibility is diabled ??
				*msg->rAct   = SrvB_Max_S16(*msg->rAct,PRC_ZERO+1);
			}
		}
		#endif
     /* RCMS00781446: Autosar naming convention for DELib Labels.*/
#if(DELIB_RQONE00446098_SC == 1 && COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
    if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAGGRDKEY_BP))
    {
        *msg->rSens = *msg->rAct;
        Actr_TransStageInput.ModVal = NULL;
        Actr_TransStageInput.InVal = *msg->rSens;

        if (!DSM_GetDscPermission(msg->FidQlySensFrzn))
        {
            if (!DSM_GetDscPermission(msg->FidQlySensInvld))
            {
                SrvB_SetBitU8(&Actr_TransStageInput.stErr, FINAL_DEFECT);
            }
            SrvB_SetBitU8(&Actr_TransStageInput.stErr, TEMP_DEFECT);
        }

        *msg->rAct = DevLib_TransStage(&stat->TransStageState /* static state structure */
        , &Actr_TransStageInput /* Input structure        */
        , msg->TransStage /* Parameter Structure    */
        , msg->RmpSlp /* Ramp slopes            */
        , Dt /* Sampling time          */
        );

        *msg->stSensDSQ = Actr_TransStageInput.stSig;
    }
#endif /*DELIB_RQONE00446098_SC end*/
     *msg->ratActPosnmsg = SrvX_IpoCurveS16(*msg->rAct, msg->ratActLinCur);

}//stdactrDDSens
#endif //colstdactr feat

#endif //ifdef
#endif //ifdef file
