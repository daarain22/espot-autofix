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

#ifndef _DELIB_STDACTRVDMONLIB_C
#define _DELIB_STDACTRVDMONLIB_C  /* Used by own header to determine that it is included by its owner.    */

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/


#include "delib_stdactr_auto.h"


#if defined ( COL_STDACTR_FEAT )
#if (COL_STDACTR_FEAT == 1)
#include "delib_glbdefac_pub.h"
#include "delib_stdactrvdmonlib_inf.h"
#include "delib_stdactrvdmon.h"
#include "delib_stdactrlib.h"
#include "delib_stdactrVDMonLib.h"



/**************************************************************************************************/
/*                                                                                                */
/* INTERNAL VARIABLES:                                                                            */
/*                                                                                                */
/**************************************************************************************************/


/*******************************************Init***************************************************/
/**************************************************************************************************/
/* Function Name        : DELib_StdActr()                                                         */
/* Function description :                                                                         */
/* Input parameters     : Name                 Description                                        */
/*                        None                                                                    */
/* Return value         : Name                 Description                                        */
/*                        None                                                                    */
/**************************************************************************************************/


  void DELib_StdActrVDMon( DELib_StdActr_VDMonMsg         *msg,
                      #if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_STDACTR_MSERRCOM_FEAT == 1)
                      DELib_ElecActr_MSErrCal_t     const *MSErrCal,
                      #endif
                      DELib_StdActr_Cal_t          const *cal,
                      uint32                              swtConf_C,
					  uint32                              swtConf2_C,
                      DELib_StdActr_VDMonstat             *stat,
					  DELib_StdActr_VDMon_mp				  *mp,
                      sint32 Dt)

{

    #if (COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
        uint8                stDGKDis;
    #endif
	#if ((COL_PWMOUTCAL_FEAT) == 1 || (COL_DIGOUTCAL_FEAT) == 1)
	    uint32              tiMaxPwrStgDebDef;  /*Max debounce time for OL, SCB, SCG*/
        uint32              tiDebDef;           /*Debounce to defect time*/
        uint32              tiDebOk;           /*Debounce to heal time*/
		bool                stCommonCond;
		sint16              tiDiaDtyCyc;
	#endif	
    #if(((COL_OBD_RHUSTD_FEAT == 1) || (COL_STDACTRCLDSTRT_FEAT == 1)) && (COL_DELIB_STDACTR_DGKCAL_FEAT == 1) && (COL_PWMOUTCAL_FEAT == 1))
        uint8                 numDFCSel;
    #endif
    #if ((COL_DELIB_STDACTR_DGKCAL_FEAT == 1) && ((COL_STDACTRCLDSTRT_FEAT == 1) || (COL_CODAVL_FEAT == 1)))
        uint8                 numDFCdgk;    
    #endif
    #if(COL_OBD_RHUSTD_FEAT == 1)
    bool                  stObd;
    #endif
    #if ((COL_PWMOUTCAL_FEAT) == 1 )
    #endif
    DSM_DFCType         OL_DFC;
    uint8               stPwrStgDiaDis;     /* Powerstage diagnosis status check                        */
    uint8               stDSQ;              /* local variable for signal quality                        */
    uint8               stDSQSens;          /*Local variable for sensor signal quality*/
    uint8                 stRaw;
    uint8                 stRaw2;
    uint8                 stPlaus;
	uint8				 stDevlibShOff;
	
	 #if((COL_PWMOUTCAL_FEAT == 1) || (COL_DIGOUTCAL_FEAT == 1))
	 uint32				stErrInfo;
	 uint8				stPwrStgTrnOnDly;
	 #if ((COL_PWMOUTCAL_FEAT) == 1 )
	 DiaActr_SigPrmClass_t	stdPwmOutPsDiag_local = {0,0,0};
	 #endif
	 #if ((COL_DIGOUTCAL_FEAT) == 1 )
	 DiaActr_SigPrmClass_t	stdDigOutPsDiag_local = {0,0,0};
	 #endif
	 #endif

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_STDACTR_MSERRCOM_FEAT == 1)
     uint8 bpMSErr_u8;
#endif
	 bool stActrActv;
	 bool stATSRls;
     bool stPSOff;
	 
#if (COL_STDACTRCLDSTRT_FEAT == 1)   
	 sint16	tiAftStrt;
	 sint16	tEngCld;
     #if (COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
     DSM_DFCType DFCJamVlv;
     DELib_Snsr_Info Engtemp_S;
     #endif
#endif

#if ((COL_STDACTRCLDSTRT_FEAT == 1) || (COL_STDACTRATSRLS_FEAT == 1))
	bool   stCldStrt;
#endif

	 #if (COL_STDACTRATSRLS_FEAT == 1)  
	 sint16 TECUt_loc;
	 #endif
	 
	 uint8 stDSQActr;
	 
#if (COL_DIAFADEOUT_FEAT)
     bool                      stFIdOLActv;
     DELIB_DIAFADOUTMSG_IMPL DiaFadmsg;
     DELib_Snsr_Info sensinfo;
#endif

#if ((COL_HBROUTCAL_FEAT ==1))
    uint8       temp;
#endif
	bool	stHysBattVoltLo;
	uint8     AtsPwrStgActv;
	SrvX_DebounceParam_t tiDebChkPsMonr;


/****************************************************************************************************/
/***************************************** Initialize locals ****************************************/
/*                                  ###                                                             */
/*                                   #     #    #     #     #####                                   */
/*                                   #     ##   #     #       #                                     */
/*                                   #     # #  #     #       #                                     */
/*                                   #     #  # #     #       #                                     */
/*                                   #     #   ##     #       #                                     */
/*                                  ###    #    #     #       #                                     */
/****************************************************************************************************/
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_STDACTR_MSERRCOM_FEAT == 1)
     bpMSErr_u8 = 0;
#endif
stDSQ         = DSM_QUAL_ALL_OK;     /* Initialize the signal quality to be OK */
stPlaus          = 0;
stPSOff        =   TRUE;
#if ((COL_STDACTRCLDSTRT_FEAT == 1) || (COL_STDACTRATSRLS_FEAT == 1))
stCldStrt	  = FALSE; /*Gives status that cold start condtion*/
#endif
stDSQActr 	  = cal->DSQActrAbsnt_C;
stDevlibShOff = FALSE;
#if((COL_PWMOUTCAL_FEAT == 1) || (COL_DIGOUTCAL_FEAT == 1))
	stErrInfo = 0;
#endif
#if (COL_DIAFADEOUT_FEAT)
stFIdOLActv = FALSE;
#endif
#if ((COL_HBROUTCAL_FEAT ==1))
temp  = 0;
#endif
#if(COL_OBD_RHUSTD_FEAT == 1)
stObd = 0;
#endif
AtsPwrStgActv = TRUE;
mp->selfDiagPostDrv_mp = FALSE;
	#if((COL_DIAGCURRENA_FEAT == 1) && (ECU_GENR_SY == 6))
	mp->stOlCurrReq_mp = E_NOT_OK;
	#endif //(COL_DIAGCURRENA_FEAT == 1) && (ECU_GENR_SY == 6)

#if ((COL_PWMOUTCAL_FEAT) == 1)
     if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
     {
			stdPwmOutPsDiag_local = *(msg->stdPwmOutPsDiag);
     }


#endif

#if(COL_DIGOUTCAL_FEAT == 1)
            if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
            {
			stdDigOutPsDiag_local = *(msg->stdDigOutPsDiag);
    }
#endif

 OL_DFC = msg->ol;

 //SrvB_SetBit(*msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP);

/****************************************************************************************************/

                        // Diagnosis FadeOut Function

/****************************************************************************************************/
#if (COL_DIAFADEOUT_FEAT == 1)
        if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP))   /* select Diagnosis FadeOut-Mode (BIT2:  1=ON  0=OFF) */
        {

            OL_DFC = msg->olTmp;
            DiaFadmsg.ActrElec_rpsOld = stat->rPsOld;
            DiaFadmsg.rps_curr = msg->rPs;
            DiaFadmsg.ActrElec_stMon = *msg->stMon;
            /* Check for falling edge in bit 8 of DevLib_stPwrStgEnaCond to detect MoCSOP Test is finished */
            /* Store the old value of bit 8 of DevLib_stPwrStgEnaCond*/
            DiaFadmsg.DevLib_stPwrStgEnaCond_loc = msg->DevLib_stPwrStgEnaCond_loc;
            DiaFadmsg.ActrElec_stOLActv = *msg->stOLActv;
            DiaFadmsg.diafadeout_snsrInfo = &sensinfo;

            DELIB_DIAFADOUT_IMPL_DiaFadOut(msg->diafadeout ,
                                     &DiaFadmsg,
                                     msg->diafadeoutcal,
                                     cal->rPsOff_C,
                                     swtConf_C
                                     );

            *msg->stMon = DiaFadmsg.ActrElec_stMon;


                }

#endif //DIAFADEOUT


/****************************************************************************************************/

/*Detection of Actuator for CodAvl functionality*/

/****************************************************************************************************/

#if (COL_CODAVL_FEAT == 1)
if( (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_FULLDEACTV_BP)|| 
     SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_OLDEACTV_BP)  
     || SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PNPACTV_BP) 
	 ) && (msg->bCodAvl == FALSE))
{
    SrvB_ClrBitU32(msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP);
}
else
{
    SrvB_SetBitU32(msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP);
}
#endif
/*******************************************************************************************************/

//Detection of Actuator for Plug and Play Functionality

/*******************************************************************************************************/
#if (COL_STDACTRPNP_FEAT == 1)
        if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PNPACTV_BP))
        {
            if(SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP) == FALSE)
            {
                #if(COL_PWMOUTCAL_FEAT == 1)
                    if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
                    {
					stdPwmOutPsDiag_local.nrTstPls_C = 0xFFFFFFFF;
                    }
                #endif

                #if(COL_DIGOUTCAL_FEAT == 1)
                    if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
                    {
					stdDigOutPsDiag_local.nrTstPls_C = 0xFFFFFFFF;
                    }
                #endif
            }
        }
#endif  //PNPFEAT

/*******************************************************************************************************/

/*Disable Power stage Monitoring during low battery voltages*/

/*******************************************************************************************************/

	stHysBattVoltLo = SrvB_SwitchHystLR_S32_B(msg->BattU_u_loc, cal->uLoBattThd_C, 
												cal->uHiBattThd_C, &stat->stHysBattVolt);
	
	SrvX_DebounceSetparam( &tiDebChkPsMonr,
                            cal->tiDebBattVoltDfct_C ,     /*  Healing time of Battery voltage Defect */
                            cal->tiDebBattVoltOk_C );     /*  Debounce time to sense Battery voltage Defect*/
	
	stHysBattVoltLo = SrvX_Debounce(stHysBattVoltLo, &stat->stBattVoltDeb, &tiDebChkPsMonr, Dt);	/*Debouncing Hysteresis Output*/
	
	SrvB_PutBitU32(msg->stMon, DELIB_STDACTR_STMON_BATTVOLTLO_BP, !stHysBattVoltLo);	

/*******************************************************************************************************/
		 if((SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_OLDEACTV_BP)) 
		 &&(!SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP)))
         {
			#if(COL_PWMOUTCAL_FEAT == 1)
			if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
			{
				(void)DiaActr_ElecPsDiagErrorCfgOL(msg->stdPwmPsDiag,FALSE,TRUE);
			}
			#endif //COL_PWMOUTCAL_FEAT == 1
			#if(COL_DIGOUTCAL_FEAT == 1)
			if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
			{
				(void)DiaActr_ElecPsDiagErrorCfgOL(msg->stdDigPsDiag,FALSE,TRUE);
			}
			#endif //COL_DIGOUTCAL_FEAT == 1
         }
		 else
		 {
			#if(COL_PWMOUTCAL_FEAT == 1)
			if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
			{
			    (void)DiaActr_ElecPsDiagErrorCfgOL(msg->stdPwmPsDiag,FALSE,FALSE);
			}
			#endif //COL_PWMOUTCAL_FEAT == 1
			#if(COL_DIGOUTCAL_FEAT == 1)
			if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
			{
				(void)DiaActr_ElecPsDiagErrorCfgOL(msg->stdDigPsDiag,FALSE,FALSE);
			}
			#endif //COL_DIGOUTCAL_FEAT == 1
		 }

    //Unused DFC is sent to DEDia in case of OL deactive to avoid unwanted FCM entry in DSM.
		 




/****************************************************************************************************/
/****************************************************************************************************/
/*                                                                                                  */
/*    ######                   #####                          #     #                               */
/*    #     #  #    #  #####  #     #   #####   ####          ##   ##   ####   #    #               */
/*    #     #  #    #  #    # #           #    #    #         # # # #  #    #  ##   #               */
/*    ######   #    #  #    #  #####      #    #       #####  #  #  #  #    #  # #  #               */
/*    #        # ## #  #####        #     #    #  ###         #     #  #    #  #  # #               */
/*    #        ##  ##  #   #  #     #     #    #    #         #     #  #    #  #   ##               */
/*    #        #    #  #    #  #####      #     ####          #     #   ####   #    #               */
/*                                                                                                  */
/****************************************************************************************************/
/****************************************************************************************************/

     //Deactivation of Powerstage and Diagnosis in special conditions

/****************************************************************************************************/
     stPwrStgDiaDis = (uint8)(((msg->DevLib_stPwrStgEnaCond_loc & cal->stPwrStgDiaDis_C) >0)||(!DSM_GetDscPermission(msg->FidMon))
								|| SrvB_GetBitU32_B(*msg->stMon, DELIB_STDACTR_STMON_BATTVOLTLO_BP));

     if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_FULLDEACTV_BP))
     {
        stPwrStgDiaDis = stPwrStgDiaDis || ((!SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP))
											&& (!SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PNPACTV_BP)) 
											);
     }

     #if (COL_DIAFADEOUT_FEAT == 1)
     if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP))
     {
        stPwrStgDiaDis = stPwrStgDiaDis || (!SrvB_GetBitU32_B(*msg->stMon, DELIB_STDACTR_STMON_DIAACTV_BP));
     }
     #endif

/****************************************************************************************************/

        // Power stage Monitoring fuctions for Digital actuator

/****************************************************************************************************/

     /* select PwrStgMode (BIT0: 0 = Digital; 1 = PWM) */
#if ((COL_DIGOUTCAL_FEAT) == 1)
     if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
     {
            #if(COL_STDACTRPNP_FEAT == 1)
		    if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PNPACTV_BP))
			{
			  if(SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP) == FALSE)
			  {
			    DiaActr_ElecPsDiagErrorCfgOLExt(msg->stdDigPsDiag,FALSE,FALSE,DSM_ATTR_NON_REPORT);
			  }
			  else
			  {
			    DiaActr_ElecPsDiagErrorCfgOL(msg->stdDigPsDiag,FALSE,FALSE);
			  }
			}
	        #endif
		#if((COL_DIAGCURRENA_FEAT == 1) && (ECU_GENR_SY == 6))
        if(SrvB_GetBit(swtConf_C, DELIB_STDACTR_SWTCONF_DIAGCURR_BP))
        {
            if(SrvB_GetBitU8_B(msg->stDiagCurr, DELIB_STDIAGCURR_SWT_BP) && SrvB_GetBitU8_B(msg->swtDiagCurrMsk_C, DELIB_STDIAGCURR_SWT_BP))
            {
             	stat->stOLcurrSwOn = 0xFF;
				if(stat->stOLcurrSwOff == E_NOT_OK)
                {
                    stat->stOLcurrSwOff = rba_IoDiagPs_CfgDgnsCrnt(msg->sig_O_D, RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO, STD_OFF);
                }
				mp->stOlCurrReq_mp = stat->stOLcurrSwOff;
            }
            else
            {
                stat->stOLcurrSwOff = E_NOT_OK ;
				if(stat->stOLcurrSwOn == E_NOT_OK)
                {
                    stat->stOLcurrSwOn = rba_IoDiagPs_CfgDgnsCrnt(msg->sig_O_D, RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO, STD_ON);
                }
					mp->stOlCurrReq_mp = stat->stOLcurrSwOn;
                }
            if(SrvB_GetBitU8_B(msg->stDiagCurr, DELIB_STDIAGCURR_OLSCG_BP) && SrvB_GetBitU8_B(msg->swtDiagCurrMsk_C, DELIB_STDIAGCURR_OLSCG_BP))
            {
                (void)DiaActr_ElecPsDiagErrorCfgOL(msg->stdDigPsDiag,TRUE,TRUE);
                (void)DiaActr_ElecPsDiagErrorCfgSCG(msg->stdDigPsDiag,TRUE,TRUE);
            }
            else
            {
                (void)DiaActr_ElecPsDiagErrorCfgOL(msg->stdDigPsDiag,FALSE,FALSE);
                (void)DiaActr_ElecPsDiagErrorCfgSCG(msg->stdDigPsDiag,FALSE,FALSE);
            }
        }
		#endif //(COL_DIAGCURRENA_FEAT == 1) && (ECU_GENR_SY == 6)

			/* enable/disable power stage diagnosis*/    
			DiaActr_ElecPsDiagCfgDiag(msg->stdDigPsDiag, stPwrStgDiaDis); 
	 
			/* enable/disable test pulse diagnosis*/   
			DiaActr_ElecPsDiagCfgTstPls(msg->stdDigPsDiag, (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_TSTIMPLDEACTV_BP))); 
	 
			/* power stage diagnosis normal function */
			(void)DiaActr_ElecPsDiag(msg->stdDigPsDiag, &stdDigOutPsDiag_local, Dt); 
			
			stErrInfo = DiaActr_ElecPsDiag_stErrInfo(msg->stdDigPsDiag);
			
			*msg->stErrInfo = stErrInfo;
                                      /*MISRA RULE 9.1 VIOLATION: The structure is initialized in the top*/
                                      /*MISRA RULE 9.1 VIOLATION: The structure is initialized in the top*/
     }
#endif //DIGOUTCAL

/****************************************************************************************************/

    //Power stage Montioring fuction for PWM actuator

/****************************************************************************************************/

#if ((COL_PWMOUTCAL_FEAT) == 1)
     if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
     {


			
			#if(COL_STDACTRPNP_FEAT == 1)
			if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PNPACTV_BP))
			{
				if(SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP) == FALSE)
				{
					DiaActr_ElecPsDiagErrorCfgOLExt(msg->stdPwmPsDiag,FALSE,FALSE,DSM_ATTR_NON_REPORT);
				}
				else
				{
					DiaActr_ElecPsDiagErrorCfgOL(msg->stdPwmPsDiag,FALSE,FALSE);
				}
	
			}
	        #endif
			
			
	 		#if(COL_DIAGCURRENA_FEAT == 1)
			if(SrvB_GetBit(swtConf_C, DELIB_STDACTR_SWTCONF_DIAGCURR_BP))
			{
				if(SrvB_GetBitU8_B(msg->stDiagCurr, DELIB_STDIAGCURR_SWT_BP) && SrvB_GetBitU8_B(msg->swtDiagCurrMsk_C, DELIB_STDIAGCURR_SWT_BP))
				{
					stat->stOLcurrSwOn = 0xFF;
				#if(ECU_GENR_SY == 6)
				if(stat->stOLcurrSwOff == E_NOT_OK )
                {
                    stat->stOLcurrSwOff = rba_IoDiagPs_CfgDgnsCrnt(msg->sig_O_P, RBA_IODIAGADAPT_PMD_SIGNALTYPE_PWM, STD_OFF);
                }
				mp->stOlCurrReq_mp = stat->stOLcurrSwOff;				
				#else
					if((stat->stOLcurrSwOff != 0x00) && (stat->stOLcurrSwOff != 0x02))
					{
						stat->stOLcurrSwOff = PwmOut_OLcurr_SwOff(msg->sig_O_P);
					}
				#endif//ECU_GENR_SY == 6
				}
				else
				{
                stat->stOLcurrSwOff = E_NOT_OK;
				#if(ECU_GENR_SY == 6)
				if(stat->stOLcurrSwOn == E_NOT_OK )
                {
                    stat->stOLcurrSwOn = rba_IoDiagPs_CfgDgnsCrnt(msg->sig_O_P, RBA_IODIAGADAPT_PMD_SIGNALTYPE_PWM, STD_ON);
                }
				mp->stOlCurrReq_mp = stat->stOLcurrSwOn;
				#else
					if((stat->stOLcurrSwOn != 0x00) && (stat->stOLcurrSwOn != 0x02))
					{
						stat->stOLcurrSwOn = PwmOut_OLcurr_SwOn(msg->sig_O_P);
					}
				#endif//ECU_GENR_SY ==6
				}
				if(SrvB_GetBitU8_B(msg->stDiagCurr, DELIB_STDIAGCURR_OLSCG_BP) && SrvB_GetBitU8_B(msg->swtDiagCurrMsk_C, DELIB_STDIAGCURR_OLSCG_BP))
				{
				    (void)DiaActr_ElecPsDiagErrorCfgOL(msg->stdPwmPsDiag,TRUE,TRUE);
                	(void)DiaActr_ElecPsDiagErrorCfgSCG(msg->stdPwmPsDiag,TRUE,TRUE);
				}
				else
				{
				    (void)DiaActr_ElecPsDiagErrorCfgOL(msg->stdPwmPsDiag,FALSE,FALSE);
				    (void)DiaActr_ElecPsDiagErrorCfgSCG(msg->stdPwmPsDiag,FALSE,FALSE);
				}
			}
			#endif
			
			
			/* enable/disable power stage diagnosis*/    
			DiaActr_ElecPsDiagCfgDiag(msg->stdPwmPsDiag, stPwrStgDiaDis); 
	 
			/* enable/disable test pulse diagnosis*/   
			DiaActr_ElecPsDiagCfgTstPls(msg->stdPwmPsDiag, (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_TSTIMPLDEACTV_BP))); 
	 
			/* power stage diagnosis normal function */
			(void)DiaActr_ElecPsDiag(msg->stdPwmPsDiag, &stdPwmOutPsDiag_local, Dt); 
			
			stErrInfo = DiaActr_ElecPsDiag_stErrInfo(msg->stdPwmPsDiag);
			
			*msg->stErrInfo = stErrInfo;

     }
#endif //PWMOUTCAL

/****************************************************************************************************/

    //Power stage Monitoring Function for Hbrigges

/****************************************************************************************************/

    #if ((COL_HBROUTCAL_FEAT) == 1)
    if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGHBR_BP))
    {
        if(DiaActr_ElecHBrdgDiag_GetOpenLoadMod((stat->StdHbrgSig)) == DIAACTR_ELECHBRDGDIAG_OLMODSWTOFF)
        {
            if(msg->stHbrOLDiagExtReq)
            {
                /* if timer is stopped */
                if(SrvB_TestSWTmrS16(stat->tmrOpnLd))
                {
                    SrvB_StartSWTmrS16(stat->tmrOpnLd);
                    temp=DiaActr_ElecHBrdgDiag_OpenLoadDiagReq((stat->StdHbrgSig));
                    SrvB_SetBitU32(msg->stMon,DELIB_STDACTR_STMON_HBROPNLDDSR_BP);
                }

                /* Toggle between OL-DIAG and OTHER POWERSTAGE DIAG (scb,scg) */
                if(!SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_HBROPNLDDSR_BP))  /* if OL-diag currently not desired */
                {
                    if(SrvB_DiffSWTmrS16(stat->tmrOpnLd) > msg->StdHbrCal->tiBtwOpnLd_C) /* Should be more than the maximum of the debounce times of hbrg_scb, hbrg_scg, ...   */
                    {
                        SrvB_StartSWTmrS16(stat->tmrOpnLd);
                        /* Set open load diagnosis as desired */
                        temp=DiaActr_ElecHBrdgDiag_OpenLoadDiagReq((stat->StdHbrgSig));
                        SrvB_SetBitU32(msg->stMon,DELIB_STDACTR_STMON_HBROPNLDDSR_BP);
                    }
                }
                else   /* if OL-diag currently desired */
                {
                    temp = DiaActr_ElecHBrdgDiag_OpenLoadDiagReq((stat->StdHbrgSig));
                    if(SrvB_DiffSWTmrS16(stat->tmrOpnLd) > SrvB_Add_S32S32_S16(msg->StdHbrDiaCal->tiExtdOpenLoadDiagDurn_C , msg->StdHbrDiaCal->tiOpenLoadDiagDurn_C ))
                    {
                        SrvB_StartSWTmrS16(stat->tmrOpnLd);
                        /* Reset open load diagnosis as desired */
                        temp=DiaActr_ElecHBrdgDiag_OpenLoadDiagAbort((stat->StdHbrgSig));
                        SrvB_ClrBitU32(msg->stMon,DELIB_STDACTR_STMON_HBROPNLDDSR_BP);
                    }
                }
            }
            else
            {
                /* No OL-diag requested, because actuator is active */
                temp=DiaActr_ElecHBrdgDiag_OpenLoadDiagAbort((stat->StdHbrgSig));
                SrvB_StopSWTmrS16(stat->tmrOpnLd);
                SrvB_ClrBitU32(msg->stMon,DELIB_STDACTR_STMON_HBROPNLDDSR_BP);
            }
        }

        SrvB_ClrBitU32(msg->stMon, DELIB_STDACTR_STMON_HBRCTLDEDIA_BP);

        /* Function to handle H-Bridge diagnosis */
        temp = DiaActr_ElecHBrdgDiag((stat->StdHbrgSig),
                                     msg->StdHbrDiaCal,
                                     stPwrStgDiaDis,
                                     Dt);

        *msg->stHbrOLDiagStMac = DiaActr_ElecHBrdgDiag_GetOpenLoadDiagSts((stat->StdHbrgSig));

        /*check if Hbridge is controlled by DEDia*/
        /*MISRA RULE 12.4 VIOLATION: Both functions returns only the status of Powerstages
        hence it ok to have both functions in logical OR statement*/
        if((DiaActr_ElecHBrdgDiag_GetDiagCtrl((stat->StdHbrgSig))!=0) || (Hbr_GetStatus(msg->sig_O_HBR)==0xFF))
        {
            SrvB_SetBitU32(msg->stMon, DELIB_STDACTR_STMON_HBRCTLDEDIA_BP);
        }


        /*Function to return the current quality of the Bridge*/
        stDSQ = (uint8) DiaActr_ElecHBrdgDiag_GetSigQly((stat->StdHbrgSig));


    }
    #endif    //end of COL_HBROUTCAL_FEAT

/****************************************************************************************************/

        // Alternate OL diagnosis for Water pump
        // To avoid wong detection of Open load in WUP2 Pumps

/****************************************************************************************************/


        #if (COL_DIAFADEOUT_FEAT == 1)
        if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP))   /* select Diagnosis FadeOut-Mode (BIT2:  1=ON  0=OFF) */
        {
            DiaFadmsg.ActrElec_ctOLCnf =  *msg->ctOLCnf;
            DiaFadmsg.ActrElec_stOLCnf =  *msg->stOLCnf;
            DiaFadmsg.ActrElec_tiSwtOff = *msg->tiSwtOff;
            DiaFadmsg.ActrElec_stOLActv = *msg->stOLActv;
            DiaFadmsg.ActrElec_stFidOlActv = 0;
            /************************************************************/

            /*****************************   Open Load detection strategy   *******************************/
            if(DSM_GetDscPermission(msg->FidDiaFadeOut))
            {
            DELIB_DIAFADOUT_IMPL_OlDiagnosis(msg->diafadeout,
                                             &DiaFadmsg,
                                             msg->diafadeoutcal,
                                             &msg->StdActrDiag);
            }

           else
            {
                    DELIB_DIAFADOUT_IMPL_OlDiagRst(msg->diafadeout);
            }
            *msg->ctOLCnf =  DiaFadmsg.ActrElec_ctOLCnf ;
            *msg->stOLCnf =  DiaFadmsg.ActrElec_stOLCnf ;
                        /* Copy tested flag status of Temporary DFC to Final DFC */


            *msg->tiSwtOff = DiaFadmsg.ActrElec_tiSwtOff ;
                                /* Stop the timer if the time is elapsed */
            *msg->stOLActv = DiaFadmsg.ActrElec_stOLActv   ;
            stFIdOLActv =  DiaFadmsg.ActrElec_stFidOlActv;




        }

        #endif //DIAFADEOUT
		
	 	  
/****************************************************************************************************/
		
#if (COL_STDACTRATSRLS_FEAT == 1)

	if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_ATSRLS_BP))
	 {
	 
#if(TECU_TMSGFMT_SC == 2)
	 {
		TECUt_loc = msg->TECU_t_loc[msg->numECUTSel_C];
	 }
#else
	 {
		TECUt_loc = msg->TECU_t_loc;
	 }
#endif
		msg->ATSParam.TECU_t_loc = TECUt_loc;
	}
		
#endif	

stActrActv =  SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP);	

#if (COL_STDACTRCLDSTRT_FEAT == 1)       
     if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_CLDSTRT_BP))
	 {	 
		 tiAftStrt = SrvX_IpoCurveS16(msg->EnvT_t_loc, msg->tiAftStrt_CUR);
		 tEngCld = SrvX_IpoCurveS16(msg->EnvT_t_loc, msg->tEngCld_CUR);
		 
		 stCldStrt = DELib_GlbDef_CldStrt ( *msg->CldStrtCal,
											&msg->CldStrtParam,
											tEngCld,
											tiAftStrt );
	 }
#endif

#if (COL_STDACTRATSRLS_FEAT == 1)
	
	if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_ATSRLS_BP))
	 {
	 

	 stATSRls = DELib_GlbDef_ATSRls (  *msg->ATSCal, 
									   &msg->ATSParam, 
									   stActrActv,
									   stCldStrt );
	
	 }
	 else
	 {
		stATSRls = stActrActv;
	 }
#else
	 stATSRls = stActrActv;
#endif

	 if(!SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_COORDISBL_BP))
     {
	 ATS_UpdEnaCond (stATSRls, msg->o_s_Ats);
	 }	
	 
	 ATS_UpdEnaCond (stATSRls, msg->o_dtycyc_s_Ats);
	 
	if( stATSRls )
	{
		SrvB_SetBitU32(msg->stMon,DELIB_STDACTR_STMON_ATSACTV_BP);
	}
	else
	{
		SrvB_ClrBitU32(msg->stMon,DELIB_STDACTR_STMON_ATSACTV_BP);
	}
	 
/****************************************************************************************************/

    // Diagnostic Ground Key Functionality for Acutors which send diagnostic info through Ground line

/****************************************************************************************************/

#if ((COL_PWMOUTCAL_FEAT) == 1)
     if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
     {
         #if (COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
         if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAGGRDKEY_BP))
         {
             stDGKDis = (!DSM_GetDscPermission(msg->FidMon) || SrvB_GetBitU32_B(*msg->stMon, DELIB_STDACTR_STMON_BATTVOLTLO_BP));
             
			#if (COL_CODAVL_FEAT == 1)
               if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_FULLDEACTV_BP) && (SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP) == FALSE))
			   {
			      stDGKDis = 1;
			   }
			#endif
             

             
             #if ((COL_OBD_RHUSTD_FEAT) == 1)
             if (SrvB_GetBit(swtConf_C, DELIB_STDACTR_SWTCONF_OBDRHUSTD_BP))
             {
             stObd = SrvB_GetBit(msg->stObd,DELIB_RHUACTV_BP);
             for(numDFCSel=0; numDFCSel < msg->DGKDiagmsg.numDiagGrdKeyWin; numDFCSel++) 
             {
             msg->DGKDiagmsg.DFCDiagGrdKey[numDFCSel] = DELib_DFCSel(msg->DGKDiagmsg.DFCDiagGrdKey[numDFCSel],msg->DFCSelmsg.DFCDiagGrdKeyRHU[numDFCSel],stObd);
             
              }
             msg->DGKDiagmsg.DFCDiagGrdKeyErr = DELib_DFCSel(msg->DGKDiagmsg.DFCDiagGrdKeyErr,msg->DFCSelmsg.DFCDiagGrdKeyErrRHU,stObd);
             }
             #endif
             
			 #if (COL_STDACTRCLDSTRT_FEAT == 1)
             if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_CLDSTRT_BP))
			 {
                #if ((COL_OBD_RHUSTD_FEAT) == 1)
                if ((SrvB_GetBit(swtConf_C, DELIB_STDACTR_SWTCONF_OBDRHUSTD_BP)) && stObd)
                {
                    DFCJamVlv = msg->DFCJamVlvRHU;
                }
                else
                {
                    DFCJamVlv = msg->DFCJamVlv;
                }
                #else
                DFCJamVlv = msg->DFCJamVlv;
                #endif
                /*If the permanent DFC is not set, then start*/
                if (DSM_GetSFCErr(DSM_GetCheckStatus(msg->DFCJamVlvAltv)) == DSM_FAULT_PERCENT_00)
                {
                    /*If FId for the coldstart is set, then we check what to set*/
                    if (!DSM_GetDscPermission(msg->FIdAdvDGKJam))
                    {
                       /*Coldstart*/
                       if(  (stCldStrt == TRUE)
                          &&(DSM_GetSFCErr(DSM_GetCheckStatus(DFCJamVlv)) == DSM_FAULT_PERCENT_00)/*JamVlv not set*/
                          &&(DSM_GetSFCErr(DSM_GetCheckStatus(msg->CtrlDeCld)) == DSM_FAULT_PERCENT_00)/*CtrlDeCld not yet set*/
                         )
                       {
                           PARAM_UNUSED(DSM_DebRepCheck(msg->CtrlDeCld,
                                        DSM_CHECK_RESULT_DEF,
                                        0,
                                        (uint32)DT))
                       }
                       else if (stCldStrt == FALSE)
                       {
                       /*heal*/
                           PARAM_UNUSED(DSM_DebRepCheck(msg->CtrlDeCld,
                                        DSM_CHECK_RESULT_OK,
                                        0,
                                        (uint32)DT))                       }
                       else
                       {
                          ;/*MISRA*/
                       }
                       
                       DELib_Snsr_Read((*msg->CldStrtCal).numEngTSel_C, &Engtemp_S);
                       /*Permanent jammed*/
                       if( (msg->VehV > msg->vVehMax_C) || 
                           (Engtemp_S.phyval > SrvX_IpoCurveS16(msg->EnvT_t_loc, msg->tEngHeat_CUR)))
                       {
                           PARAM_UNUSED(DSM_DebRepCheck(msg->DFCJamVlvAltv,
                                        DSM_CHECK_RESULT_DEF,
                                        0,
                                        (uint32)DT))                       
                       }
                       
                       /*Jammed valve*/
                       if(  (DSM_GetSFCErr(DSM_GetCheckStatus(DFCJamVlv)) == DSM_FAULT_PERCENT_00)/*JamVlv not yet set*/
                          &&( (stCldStrt == FALSE) || (msg->stHotLmp > 0) || (DSM_GetSFCErr(DSM_GetCheckStatus(msg->DFCJamVlvAltv)) != DSM_FAULT_PERCENT_00) )
                         )
                       {
                           PARAM_UNUSED(DSM_DebRepCheck(DFCJamVlv,
                                        DSM_CHECK_RESULT_DEF,
                                        0,
                                        (uint32)DT))
                       }
                    }
                }

                for(numDFCSel=0; numDFCSel < msg->DGKDiagmsg.numDiagGrdKeyWin; numDFCSel++) 
                {
                    if ((DSM_GetDebStatus(msg->DGKDiagmsg.DFCDiagGrdKey[numDFCSel]) & DSM_ST_DEB_TST_MSK) != 0)
                    {
                        numDFCSel = 250;                            
                    }
                }
                if ((numDFCSel > 249) || (((DSM_GetDebStatus(msg->DGKDiagmsg.DFCDiagGrdKeyErr) | (DSM_GetDebStatus(msg->scg))) & (DSM_ST_DEB_TST_MSK)) != 0))
                {
				    if ((DSM_GetSFCErr(DSM_GetCheckStatus(msg->CtrlDeCld)) == DSM_FAULT_PERCENT_00) || (DSM_GetDscPermission(msg->FIdAdvDGKJam)))
                    {
						PARAM_UNUSED(DSM_DebRepCheck(msg->CtrlDeCld,
                                DSM_CHECK_RESULT_OK,
                                0,
                                (uint32)DT))
					}
					
					if ((DSM_GetSFCErr(DSM_GetCheckStatus(DFCJamVlv)) == DSM_FAULT_PERCENT_00) || (DSM_GetDscPermission(msg->FIdAdvDGKJam)))
                    {
                        PARAM_UNUSED(DSM_DebRepCheck(DFCJamVlv,
                                DSM_CHECK_RESULT_OK,
                                0,
                                (uint32)DT))
					}
					
					if (DSM_GetSFCErr(DSM_GetCheckStatus(msg->DFCJamVlvAltv)) == DSM_FAULT_PERCENT_00)
                    {
                        PARAM_UNUSED(DSM_DebRepCheck(msg->DFCJamVlvAltv,
                                DSM_CHECK_RESULT_OK,
                                0,
                                (uint32)DT))
					}
                }
             
             
             
             }
             #endif

			 msg->DGKDiagmsg.stPrevTstRslt = SrvB_GetBitU32_B(stErrInfo,DEVLIB_SCG_BP);
			 DELib_DiagGrdKey(msg->DGKSelf,
				msg->DGKDiagmsg,
                stDGKDis,
                Dt);
         }

         #endif
     }
#endif //PWMOUTCAL

/****************************************************************************************************/

    // Calculation of Signal Quality status

/****************************************************************************************************/

    #if(COL_STDACTRPNP_FEAT == 1)

    if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PNPACTV_BP))
    {
		if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PNPSCGDIS_BP))
		{
			if(((((bool)((DSM_GetDebStatus(OL_DFC) | DSM_GetDebStatus(msg->scb)) &
			(DSM_ST_DEB_PRELIM_DEF_MSK | DSM_ST_DEB_DEFECT_MSK | DSM_ST_DEB_PRELIM_HEAL_MSK))) == FALSE) &&
			(((bool)(DSM_GetDebStatus(OL_DFC) & DSM_ST_DEB_TST_MSK)) != FALSE)))
			{
				PARAM_UNUSED(CodVar_SetSelfRecStatus(msg->CodVarMsk));
			}
		}	
		else
		{
			if(((((bool)((DSM_GetDebStatus(OL_DFC) | DSM_GetDebStatus(msg->scb) | DSM_GetDebStatus(msg->scg)) &
			(DSM_ST_DEB_PRELIM_DEF_MSK | DSM_ST_DEB_DEFECT_MSK | DSM_ST_DEB_PRELIM_HEAL_MSK))) == FALSE) &&
			(((bool)(DSM_GetDebStatus(OL_DFC) & DSM_ST_DEB_TST_MSK)) != FALSE)))
			{
				PARAM_UNUSED(CodVar_SetSelfRecStatus(msg->CodVarMsk));
			}
		}
    }

    #endif //PNP
	
	/* ***************************************************************************** */
    /*             			DSQ interface for ActrActv                               */
    /* ***************************************************************************** */
	
	 if(stActrActv)
	  {
			stDSQActr = cal->DSQActrPrs_C;
	  }

	  DSM_RepSignalQuality(msg->dsqactr, stDSQActr);
/****************************************************************************************************/
	 if (ATS_GetStatus(msg->o_dtycyc_s_Ats) == ATS_ST_ACT )
     {
         /* update the signal quality to indicate tester intervention */
         stDSQ = DSM_QUAL_TESTER;
     }
	 
	 
	 if(!SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_COORDISBL_BP))
    {
     /* is tester demand active for the actuator ? */
     if (ATS_GetStatus(msg->o_s_Ats) == ATS_ST_ACT )
     {
         /* update the signal quality to indicate tester intervention */
         stDSQ = DSM_QUAL_TESTER;
     }
	}
#if ((COL_PWMOUTCAL_FEAT) == 1)
     if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
     {
         /* battery voltage is out of limits */
         if ((msg->DevLib_stPwrStgEnaCond_loc & DEVLIB_BATT_ERR_BMSK) == FALSE)
         {
             /* battery voltage correction is required but not activated */
             /*MISRA RULE 9.1 VIOLATION: the entry condtion are the same above and here */
             if ((SrvB_GetBitU16_B(msg->DevLib_stPwrStgEnaCond_loc, DEVLIB_PSDISBL_BATTCORFAC_BP) != FALSE)
                 &&(msg->pwmout->swtBattCor_C == FALSE))
             {
                 /* the actuator may exhibit a reduced performance */
                 stDSQ = DSM_QUAL_2;
             }
         }
         else
         {
             /* battery voltage is HIGH/LOW - The actuator may exhibit a reduced performance */
             stDSQ = DSM_QUAL_REDUCED;
         }
     }
     else
     {

     }
#endif //PWMOUT
    /* DELIB_RQONE00446098_SC start*/
#if(DELIB_RQONE00446098_SC == 1 && COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
    if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAGGRDKEY_BP))
    {
        if (!DSM_GetDscPermission(msg->FidQlyActrRed))
        {
            stDSQ = SrvB_Max_U8(stDSQ,DSM_QUAL_REDUCED );
        }
    }
#endif
    /* DELIB_RQONE00446098_SC end*/

#if (COL_DIAFADEOUT_FEAT)
    if(((SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
      || (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP)))
      &&(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP))
      &&(*msg->stOLActv))
    {
         stDSQ = DSM_QUAL_12;
    }
#endif

#if(DELIB_RQONE00446098_SC == 1 && COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
    if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAGGRDKEY_BP))
    {
        if (!DSM_GetDscPermission(msg->FidQlyActrInvld))
        {
            stDSQ = SrvB_Max_U8(stDSQ,DSM_QUAL_INVALID );
        }
    }
#endif
    /****************************************************************************************************/

    // Power stage switch off control in case of errors , un detected actuator etc

/****************************************************************************************************/

    SrvB_SetBitU32(msg->stMon, DELIB_STDACTR_STMON_PWRSTGACTV_BP);
	
	 if(!SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_COORDISBL_BP))
     {
	   if(ATS_GetStatus(msg->o_s_Ats) != ATS_ST_ACT )
	    {
			AtsPwrStgActv = TRUE;
		}
		else
		{
		   AtsPwrStgActv = FALSE;
		}
	 }
	
			#if (COL_PWMOUTCAL_FEAT == 1)
			if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
			{
		if (DiaActr_ElecPsDiag_EvlnShtOff(msg->stdPwmPsDiag))
		{
		stDevlibShOff = TRUE;
		}
			}
			#endif //COL_PWMOUTCCAL_FEAT == 1
			#if(COL_DIGOUTCAL_FEAT == 1)
			if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
			{
				if (DiaActr_ElecPsDiag_EvlnShtOff(msg->stdDigPsDiag))
				{
					stDevlibShOff = TRUE;
				}
			/* Do Nothing */
		}
		#endif
		
        if(((AtsPwrStgActv) || (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_ATSNOPRIO_BP)))
         &&(((msg->DevLib_stPwrStgEnaCond_loc & cal->stPwrStgDis_C) != FALSE)
         || (!DSM_GetDscPermission(msg->FidPwrStg)) //Actuator shhould be disabled due to any exteranal reasons
         || stDevlibShOff
         #if(COL_HBROUTCAL_FEAT ==1 )
         ||( SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGHBR_BP) && SrvB_GetBitU32_B(*msg->stMon, DELIB_STDACTR_STMON_HBRCTLDEDIA_BP) ) //Hbrige controlled by DEDia
         #endif
         ||(!SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP) && (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_FULLDEACTV_BP))) // Actuator not available still (PNP,BcodAcvl did not detect a actuator).
         ))
     {

             /* update the signal quality */
             if(!SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGHBR_BP)) //For Hbridge the signal quality is givn by DEDia
               {
                  stDSQ = DSM_QUAL_INVALID;
               }

            #if(COL_DIAFADEOUT_FEAT == 1)
            if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP))
            {
                if(stFIdOLActv && (*msg->stOLCnf != DELIB_STDACTR_OL_CONFIRMED))
                {
                    stDSQ = DSM_QUAL_12;
                    if (SrvB_GetBitU32_B(msg->stMonCo, DELIB_STDACTR_STMONCO_MINRUNTIMEACT_BP))
                    {
                        stPSOff = FALSE;
                    }
                }
            }
            #endif

            if(stPSOff)
            {
                SrvB_ClrBitU32(msg->stMon, DELIB_STDACTR_STMON_PWRSTGACTV_BP);
            }


       }

/****************************************************************************************************/

       //Dutycycle limitation functionality

/****************************************************************************************************/

#if ((COL_PWMOUTCAL_FEAT) == 1 || (COL_DIGOUTCAL_FEAT) == 1 )

	if((SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP)) || (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP)))    
	{
		if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DTYLIMON_BP))
		{
						 /*Check SCB, SCG, OL tested flags*/
						 SrvB_PutBitU32(msg->stMon, DELIB_STDACTR_STMON_ALLPWRSTGTSTD_BP,
						   (  DSM_GetSFCTst(DSM_GetCheckStatus(msg->scb))
						   && DSM_GetSFCTst(DSM_GetCheckStatus(msg->scg))
						   && DSM_GetSFCTst(DSM_GetCheckStatus(msg->ol))));
						   
				SrvB_PutBitU8(msg->stPwrStgEnaCond, ACTR_COENG_READY_BP, (msg->CoEng_st_loc == (uint8)COENG_READY));
				SrvB_PutBitU8(msg->stPwrStgEnaCond, ACTR_COENG_CRANKING_BP, (msg->CoEng_st_loc == (uint8)COENG_CRANKING));
				SrvB_PutBitU8(msg->stPwrStgEnaCond, ACTR_COENG_STOPPING_BP, (msg->CoEng_st_loc == (uint8)COENG_STOPPING));
				SrvB_PutBitU8(msg->stPwrStgEnaCond, ACTR_COENG_FINISH_BP, (msg->CoEng_st_loc == (uint8)COENG_FINISH));

						 /*Dia limit duty cycle limitation*/
						 /*SW Timer start*/
        stCommonCond = (!stPwrStgDiaDis && SrvB_GetBitU32_B(*msg->stMon, DELIB_STDACTR_STMON_PWRSTGACTV_BP) && !SrvB_GetBitU32_B(*msg->stMon, DELIB_STDACTR_STMON_ALLPWRSTGTSTD_BP) 
		&& ( (SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP)) || (!SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_FULLDEACTV_BP))));
		
		stPwrStgTrnOnDly = SrvX_TrnOnDlyBoolean_B(((*msg->stPwrStgEnaCond & cal->stAllPwrStgDiaEna_C) > 0), &stat->tmrPwrStg, SrvB_Mul_S32S32_S32((sint32)cal->tiSelfDiagStrt_C, TIME_DEB_10MS), Dt);
		
		
		
				if ((((SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP)) && ((msg->rPs > cal->rPsOff_C) && (stat->rPsOld <= cal->rPsOff_C))) 
		        || (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP) && stPwrStgTrnOnDly)) 
				&& ((stat->ststate) == DELIB_STDACTRVDMON_DIGPWRSTGDIAG_START) && stCommonCond )							
				{
						SrvB_StartSWTmrS16(stat->tmrDiaLimDtyCyc);
						stat->ststate = DELIB_STDACTRVDMON_DIGPWRSTGDIAG_TON;  
					}					                    
                 
            if(!stCommonCond
			        || ((cal->rPsOff_C >= msg->rPs) && (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))) 
					|| ((SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP)) && !(((*msg->stPwrStgEnaCond) & (cal->stAllPwrStgDiaEna_C)) > 0)))
					{
						SrvB_StopSWTmrS16(stat->tmrDiaLimDtyCyc);
						SrvB_ClrBitU32(msg->stMon,DELIB_STDACTR_STMON_DTYLIMOFF_BP);
						SrvB_ClrBitU32(msg->stMon,DELIB_STDACTR_STMON_DTYLIMON_BP);	
				stat->ststate = DELIB_STDACTRVDMON_DIGPWRSTGDIAG_START;   
					}
					
				 /*Calculate max debounce time for OL, SCB, SCG*/
                     PARAM_UNUSED(DSM_GetDFCDebTmr(msg->ol, &tiDebDef, &tiDebOk));
                     tiMaxPwrStgDebDef = tiDebDef;
                     PARAM_UNUSED(DSM_GetDFCDebTmr(msg->scb, &tiDebDef, &tiDebOk));
                     tiMaxPwrStgDebDef = SrvB_Max_U32(tiMaxPwrStgDebDef, tiDebDef);
                     PARAM_UNUSED(DSM_GetDFCDebTmr(msg->scg, &tiDebDef, &tiDebOk));
                     tiMaxPwrStgDebDef = SrvB_Max_U32(tiMaxPwrStgDebDef, tiDebDef) * 2;
                     /*tiMaxPwrStgDebDef is in us-->conversion*/
                     tiMaxPwrStgDebDef = SrvB_RangeLimiter_U32((tiMaxPwrStgDebDef / NORM_TIME_MS_US),(uint32) 0, (uint32)MAXSINT16 - 1);
					 
					
			switch (stat->ststate)
			{
					/* DELIB_STDACTRVDMON_DIGPWRSTGDIAG_TON */
				case DELIB_STDACTRVDMON_DIGPWRSTGDIAG_TON :
						/* seq 1 */
						SrvB_ClrBitU32(msg->stMon,DELIB_STDACTR_STMON_DTYLIMOFF_BP);
						/* seq 2 */                 			
                       tiDiaDtyCyc = SrvB_DiffSWTmrS16(stat->tmrDiaLimDtyCyc);               			
				if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
					{
					if((SrvB_GetBitU32_B(msg->stMonCo, DELIB_STDACTR_STMONCO_OFFTIMEACT_BP)))
						{
						SrvB_StartSWTmrS16(stat->tmrDiaLimDtyCyc);
						}
						/* seq 3 */
					if((SrvB_EdgeFalling(SrvB_GetBitU32_B(msg->stMonCo, DELIB_STDACTR_STMONCO_OFFTIMEACT_BP), &stat->stofftimeactOld)))
						{								
						SrvB_StartSWTmrS16(stat->tmrDiaLimDtyCyc);													
						}
					}
						/* seq 4 */
						SrvB_SetBitU32(msg->stMon,DELIB_STDACTR_STMON_DTYLIMON_BP);
						/* seq 5 */
				if(((sint16)(tiMaxPwrStgDebDef)) <= tiDiaDtyCyc) 
						{
				 if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
						    {
						SrvB_StartSWTmrS16(stat->tmrDiaLimDtyCyc);
						stat->ststate = DELIB_STDACTRVDMON_DIGPWRSTGDIAG_TOFF;
						    }
					else
							{
					    stat->ststate = DELIB_STDACTRVDMON_DIGPWRSTGDIAG_START;
						SrvB_StopSWTmrS16(stat->tmrDiaLimDtyCyc);
							}
                        }							
						break;

				case DELIB_STDACTRVDMON_DIGPWRSTGDIAG_TOFF :
						/* seq 1 */
						SrvB_ClrBitU32(msg->stMon,DELIB_STDACTR_STMON_DTYLIMON_BP);	
						/* seq 2 */			
                        tiDiaDtyCyc = SrvB_DiffSWTmrS16(stat->tmrDiaLimDtyCyc);						
				if((SrvB_GetBitU32_B(msg->stMonCo, DELIB_STDACTR_STMONCO_MINRUNTIMEACT_BP)) )
						{
					 SrvB_StartSWTmrS16(stat->tmrDiaLimDtyCyc);
						}
						/* seq 3 */
				if((SrvB_EdgeFalling(SrvB_GetBitU32_B(msg->stMonCo, DELIB_STDACTR_STMONCO_MINRUNTIMEACT_BP), &stat->stminruntimeactOld)))
						{								
							   SrvB_StartSWTmrS16(stat->tmrDiaLimDtyCyc);							
						}
						/* seq 4 */
						SrvB_SetBitU32(msg->stMon,DELIB_STDACTR_STMON_DTYLIMOFF_BP);
						/* seq 5 */
				if((((sint16)(tiMaxPwrStgDebDef)) <= tiDiaDtyCyc))
						{
					SrvB_StartSWTmrS16(stat->tmrDiaLimDtyCyc);
					stat->ststate = DELIB_STDACTRVDMON_DIGPWRSTGDIAG_WAIT;
						}
						break ;

				case DELIB_STDACTRVDMON_DIGPWRSTGDIAG_WAIT :
					  if(stat->digDiagTry <= cal->numDiagTry_C)
					  {					
					      stat->digDiagTry  = SrvB_Add_U32U32_U8(stat->digDiagTry, 1);
					  }
				    /* seq 1 */
						if((SrvB_GetBitU32_B(*msg->stMon, DELIB_STDACTR_STMON_ALLPWRSTGTSTD_BP)) || ((stat->digDiagTry >= cal->numDiagTry_C) && (cal->numDiagTry_C != 255 )))
						{
							SrvB_ClrBitU32(msg->stMon,DELIB_STDACTR_STMON_DTYLIMON_BP);	
					SrvB_ClrBitU32(msg->stMon,DELIB_STDACTR_STMON_DTYLIMOFF_BP);
						}
						else
						{
							SrvB_SetBitU32(msg->stMon,DELIB_STDACTR_STMON_DTYLIMON_BP);
					stat->ststate = DELIB_STDACTRVDMON_DIGPWRSTGDIAG_TON;
								SrvB_StartSWTmrS16(stat->tmrDiaLimDtyCyc);
							}							

						/* seq 2 */
						break;
			
					default :
				    stat->ststate = DELIB_STDACTRVDMON_DIGPWRSTGDIAG_START;
					break;
			}
			if ( (SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_DTYLIMON_BP) || SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_DTYLIMOFF_BP)) &&
			  (SrvB_GetBitU32_B((*msg->stPwrStgEnaCond & cal->stAllPwrStgDiaEna_C), ACTR_COENG_STOPPING_BP) || SrvB_GetBitU32_B((*msg->stPwrStgEnaCond & cal->stAllPwrStgDiaEna_C),ACTR_COENG_FINISH_BP)) )
			 {
				 #if(ECU_GENR_SY != 6)
				 SyC_WaitPostDrv();
				 #endif
				 mp->selfDiagPostDrv_mp = TRUE;
			 }
		}
    }		
 #endif //PWMOUTCAL

/****************************************************************************************************/

    //BCODAVL

/****************************************************************************************************/

     #if (COL_CODAVL_FEAT == 1)
         if(((SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_FULLDEACTV_BP))
            ||(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_OLDEACTV_BP)))
            &&(SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP) == FALSE)
           )
         {
            /* update the signal quality */
			
            stDSQ = DSM_QUAL_ALL_OK;
			
			if(!SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PNPACTV_BP))
			{
				
           DSM_RepCheck (msg->ol
                        ,DSM_FAULT_PERCENT_00
                        ,DSM_TST_READY
                        ,DSM_DEBOUNCE_PERCENT_00
                        ,0
                        );

            if(!SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_OLDEACTV_BP))
            {
                DSM_RepCheck (msg->scb
                             ,DSM_FAULT_PERCENT_00
                             ,DSM_TST_READY
                             ,DSM_DEBOUNCE_PERCENT_00
                             ,0
                             );

                DSM_RepCheck (msg->scg
                             ,DSM_FAULT_PERCENT_00
                             ,DSM_TST_READY
                             ,DSM_DEBOUNCE_PERCENT_00
                             ,0
                             );
                DSM_RepCheck (msg->ovrTemp
                             ,DSM_FAULT_PERCENT_00
                             ,DSM_TST_READY
                             ,DSM_DEBOUNCE_PERCENT_00
                             ,0
                             );
				}
			
			}
			else
			{
				stDSQ = msg->stActrAvlDSQ_C;
			}
         #if (COL_DELIB_STDACTR_DGKCAL_FEAT == 1)

               if ((SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_FULLDEACTV_BP)) && (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAGGRDKEY_BP)))
               {
                  for(numDFCdgk =0; numDFCdgk < msg->DGKDiagmsg.numDiagGrdKeyWin; numDFCdgk = numDFCdgk +1)
                  {
                    DSM_RepCheck (msg->DGKDiagmsg.DFCDiagGrdKey[numDFCdgk]
                             ,DSM_FAULT_PERCENT_00
                             ,DSM_TST_READY
                             ,DSM_DEBOUNCE_PERCENT_00
                             ,0
                             );
                             
                    #if (COL_OBD_RHUSTD_FEAT == 1)    
                    if (SrvB_GetBit(swtConf_C, DELIB_STDACTR_SWTCONF_OBDRHUSTD_BP))
                    {
                        DSM_RepCheck (msg->DFCSelmsg.DFCDiagGrdKeyRHU[numDFCdgk]
                                 ,DSM_FAULT_PERCENT_00
                                 ,DSM_TST_READY
                                 ,DSM_DEBOUNCE_PERCENT_00
                                 ,0
                                 );
					}
				    #endif
				  }
		          DSM_RepCheck (msg->DGKDiagmsg.DFCDiagGrdKeyErr
                             ,DSM_FAULT_PERCENT_00
                             ,DSM_TST_READY
                             ,DSM_DEBOUNCE_PERCENT_00
                             ,0
                             );
				#if (COL_OBD_RHUSTD_FEAT == 1)	
                    if (SrvB_GetBit(swtConf_C, DELIB_STDACTR_SWTCONF_OBDRHUSTD_BP))
				    {
		                DSM_RepCheck (msg->DFCSelmsg.DFCDiagGrdKeyErrRHU
                                 ,DSM_FAULT_PERCENT_00
                                 ,DSM_TST_READY
                                 ,DSM_DEBOUNCE_PERCENT_00
                                 ,0
                                 );
				    }
				#endif			 
                #if (COL_STDACTRCLDSTRT_FEAT == 1)
                    if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_CLDSTRT_BP))
                    {
                        #if ((COL_OBD_RHUSTD_FEAT) == 1)
                        if (SrvB_GetBit(swtConf_C, DELIB_STDACTR_SWTCONF_OBDRHUSTD_BP))
                        {
                               PARAM_UNUSED(DSM_DebRepCheck(msg->DFCJamVlvRHU,
                                            DSM_CHECK_RESULT_OK,
                                            0,
                                            (uint32)DT))
                        }
                        #endif
                       
                           PARAM_UNUSED(DSM_DebRepCheck(msg->CtrlDeCld,
                                        DSM_CHECK_RESULT_OK,
                                        0,
                                        (uint32)DT))
                           PARAM_UNUSED(DSM_DebRepCheck(msg->DFCJamVlv,
                                        DSM_CHECK_RESULT_OK,
                                        0,
                                        (uint32)DT))
                           PARAM_UNUSED(DSM_DebRepCheck(msg->DFCJamVlvAltv,
                                        DSM_CHECK_RESULT_OK,
                                        0,
                                        (uint32)DT))
                    }
               #endif
			   }

			#endif
         }
     #endif

     /****************************************************************************************************/

     /* Report the Signal Quality to the DSM */
     DSM_RepSignalQuality(msg->dsq, stDSQ);
     stat->rPsOld = msg->rPs;




     /********************************************************************************************************/
     /* ******************Master Slave DFC's Update for All the powerstages***********************************/
     /********************************************************************************************************/
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_STDACTR_MSERRCOM_FEAT == 1)
if(SrvB_GetBitU32_B(swtConf_C , DELIB_STDACTR_MSERRCOM_BP))
{

     bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_SCB_BP);
     if(bpMSErr_u8 != MSERR_NO_BITPOS)
     {
         SrvB_PutBitU32(msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->scb)));
     }

     bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_SCG_BP);
     if(bpMSErr_u8 != MSERR_NO_BITPOS)
     {
         SrvB_PutBitU32(msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->scg)));
     }

     bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_OL_BP);
     if(bpMSErr_u8 != MSERR_NO_BITPOS)
     {
         SrvB_PutBitU32(msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->ol)));
     }

     bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_OVRTMP_BP);
     if(bpMSErr_u8 != MSERR_NO_BITPOS)
     {
         SrvB_PutBitU32(msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->ovrTemp)));
     }

    #if (COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
       if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
       {
            if(msg->DGKDiagmsg.numDiagGrdKeyWin > 0)
            {
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY1_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBitU32(msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[0])));
                }
            }
            
            if(msg->DGKDiagmsg.numDiagGrdKeyWin > 1)
            {
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY2_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBitU32(msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[1])));
                }
            }
            
            if(msg->DGKDiagmsg.numDiagGrdKeyWin > 2)
            {
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY3_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBitU32(msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[2])));
                }
            }
            if(msg->DGKDiagmsg.numDiagGrdKeyWin > 3)
            {
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY4_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBitU32(msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[3])));
                }
            }

            if(msg->DGKDiagmsg.numDiagGrdKeyWin > 4)
            {
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY5_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBitU32(msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[4])));
                }
            }
            
            if(msg->DGKDiagmsg.numDiagGrdKeyWin > 5)
            {
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY6_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBitU32(msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[5])));
                }
            }

            if(msg->DGKDiagmsg.numDiagGrdKeyWin > 6)
            {
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY7_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBitU32(msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[6])));
                }
            }
            
            if(msg->DGKDiagmsg.numDiagGrdKeyWin > 7)
            {
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY8_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBitU32(msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[7])));
                }
            }

            if(msg->DGKDiagmsg.numDiagGrdKeyWin > 8)
            {
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY9_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBitU32(msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[8])));
                }
            }
            
            if(msg->DGKDiagmsg.numDiagGrdKeyWin > 9)
            {
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY10_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBitU32(msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[9])));
                }
            }
            
            if(msg->DGKDiagmsg.numDiagGrdKeyWin > 10)
            {
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY11_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBitU32(msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[10])));
                }
            }
            
            if(msg->DGKDiagmsg.numDiagGrdKeyWin > 11)
            {
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY12_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBitU32(msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[11])));
                }
            }
		#if (COL_STDACTRCLDSTRT_FEAT == 1)
		if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_CLDSTRT_BP) && 
			SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAGGRDKEY_BP))
		{	
			bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_CTRLDECLD_BP);
			if(bpMSErr_u8 != MSERR_NO_BITPOS)
			{
				SrvB_PutBitU32(msg->stMSErr,
							bpMSErr_u8,
							DSM_GetSFCErD(DSM_GetCheckStatus(msg->CtrlDeCld)));
			}
		}
		#endif //COL_STDACTRCLDSTRT_FEAT	
    }
    #endif //DGK

    #if ((COL_HBROUTCAL_FEAT) == 1)
    if(SrvB_GetBitU32(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGHBR_BP))
    {

        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_HBROVRCURR_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgOvrCurr)));
        }
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_HBRTMPOVRCURR_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgTempOvrCurr)));
        }
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_HBROVRTMP_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgOvrTemp)));
        }
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_HBRUNDVTG_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgUndrVltg)));
        }
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_HBRSCOVRLD_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgShCirOvrLd)));
        }
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_HBRSCBATT1_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgShCirBatt1)));
        }
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_HBRSCBATT2_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgShCirBatt2)));
        }
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_HBRSCGND1_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgShCirGnd1)));
        }
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_HBRSCGND2_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgShCirGnd2)));
        }
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_HBROPNLD_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgOpnLd)));
        }
        

                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_JAMVLV_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCJamVlv)));
        }

                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_JAMVLVRHU_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCJamVlvRHU)));
        }

                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_JAMVLVALTV_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCJamVlvAltv)));
        }

    }
    #endif    //end of COL_HBROUTCAL_FEAT
}
    #endif //end of HESRV_MASTERSLAVE

    /********************************************Monitoring for Actuator position sensors*********************/


    stDSQSens = DSM_QUAL_MEAS;
    stRaw = SrvB_GetBitU32_B(msg->stMonDDSens, DELIB_STDACTR_STMONDDSENS_STSENS_BP);
    stRaw2 = SrvB_GetBitU32_B(msg->stMonDDSens, DELIB_STDACTR_STMONDDSENS_STSENS2_BP);

    /*Plausibilty check for Acutors with endstop sensors*/
    #if(COL_PLAUSIBILITY_FEAT == 1)
    if((SrvB_GetBitU32_B(swtConf_C,DELIB_STDACTR_SWTCONF_PLAUSIBILITY_BP)) )
    {

     if(!DSM_GetDscPermission(msg->FidPy))
     {
         SrvB_SetBitU32(msg->stMon, DELIB_STDACTR_STMON_PLAUSINHIBIT_BP);
     }
     else
     {
         SrvB_ClrBitU32(msg->stMon, DELIB_STDACTR_STMON_PLAUSINHIBIT_BP);
     }

        if(!SrvB_GetBitU32_B(*msg->stMon, DELIB_STDACTR_STMON_PLAUSINHIBIT_BP))
      {
            SrvB_ClrBitU8(&stPlaus,CTRLDEMIN_BP);
            SrvB_ClrBitU8(&stPlaus,CTRLDEMAX_BP);
        if(!(SrvB_GetBitU32_B(*msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP)))
        {
            DSM_RepCheck (msg->CtrlDeMax
                             ,DSM_FAULT_PERCENT_00
                             ,DSM_TST_READY
                             ,DSM_DEBOUNCE_PERCENT_00
                             ,0
                             );
            DSM_RepCheck (msg->CtrlDeMin
                             ,DSM_FAULT_PERCENT_00
                             ,DSM_TST_READY
                             ,DSM_DEBOUNCE_PERCENT_00
                             ,0
                             );
            DSM_RepCheck (msg->PyFbSigErr
                             ,DSM_FAULT_PERCENT_00
                             ,DSM_TST_READY
                             ,DSM_DEBOUNCE_PERCENT_00
                             ,0
                             );
        }
        else
        {
            if(((SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIGINCAL_BP)) && (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIGINCAL2_BP)))
			   || (SrvB_GetBitU32_B(swtConf2_C, DELIB_STDACTR_SWTCONF2_DIGINSENS1EXT_BP) && SrvB_GetBitU32_B(swtConf2_C, DELIB_STDACTR_SWTCONF2_DIGINSENS2EXT_BP)))
            {
                (void)DSM_DebRepCheck(msg->CtrlDeMax
                                ,((msg->stPs == 1) && (stRaw == 0)) ?
                                DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                                ,0
                                ,(uint32)DT
                                );
                (void)DSM_DebRepCheck(msg->CtrlDeMin
                                ,((msg->stPs == 0) && (stRaw2 == 0))?
                                DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                                ,0
                                ,(uint32)DT
                                );
                (void)DSM_DebRepCheck(msg->PyFbSigErr
                                ,((stRaw == 1) && (stRaw2 == 1)) ?
                                DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                                ,0
                                ,(uint32)DT
                                );
            }
            else if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIGINCAL2_BP) || SrvB_GetBitU32_B(swtConf2_C, DELIB_STDACTR_SWTCONF2_DIGINSENS2EXT_BP))
            {
                (void)DSM_DebRepCheck(msg->CtrlDeMax
                           ,((msg->stPs == 1) && (stRaw2 == 0)) ?
                            DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                           ,0
                           ,(uint32)DT
                            );
                (void)DSM_DebRepCheck(msg->CtrlDeMin
                           ,((msg->stPs == 0) && (stRaw2 == 1)) ?
                            DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                           ,0
                           ,(uint32)DT
                            );
                DSM_RepCheck (msg->PyFbSigErr
                             ,DSM_FAULT_PERCENT_00
                             ,DSM_TST_READY
                             ,DSM_DEBOUNCE_PERCENT_00
                             ,0
                             );
            }
            else
            {
                   (void)DSM_DebRepCheck(msg->CtrlDeMax
                           ,((msg->stPs == 1) && (stRaw == 0)) ?
                            DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                           ,0
                           ,(uint32)DT
                            );
                (void)DSM_DebRepCheck(msg->CtrlDeMin
                           ,((msg->stPs == 0) && (stRaw == 1)) ?
                            DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                           ,0
                           ,(uint32)DT
                            );
                DSM_RepCheck (msg->PyFbSigErr
                             ,DSM_FAULT_PERCENT_00
                             ,DSM_TST_READY
                             ,DSM_DEBOUNCE_PERCENT_00
                             ,0
                             );
            }
        }
      }
      else
      {
            DSM_ResetDebounce(msg->PyFbSigErr);
            DSM_ResetDebounce(msg->CtrlDeMin);
            DSM_ResetDebounce(msg->CtrlDeMax);
            stPlaus = TRUE;
      }

    //If Case of Error in plausiblization set the bits of control deviation max and min .
    // This will be used for updating the rAct in DDSens function

    if((DSM_GetDebStatus(msg->CtrlDeMin) & DSM_ST_DEB_DEFECT_MSK) ==  DSM_ST_DEB_DEFECT_MSK)
    {
        SrvB_SetBitU8(&stPlaus,CTRLDEMIN_BP);
    }
    else if(((DSM_GetDebStatus(msg->CtrlDeMax) | DSM_GetDebStatus(msg->PyFbSigErr)) & DSM_ST_DEB_DEFECT_MSK) ==  DSM_ST_DEB_DEFECT_MSK)
    {
        SrvB_SetBitU8(&stPlaus,CTRLDEMAX_BP);
    }
    else
    {

    }

    *msg->stPlaus = stPlaus;

    }//DELIB_STDACTR_SWTCONF_PLAUSIBILITY_BP

    /*********************************************************************************************************/
#endif //COL_PLAUSIBILITY_FEAT

    if(!stPlaus)
    {

     if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_ENDSTOPSENS_BP))
     {
       if(stRaw)
       {
          stDSQSens = DSM_QUAL_ALL_OK;
       }

     }

    if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_ENDSTOPSENS2_BP))
     {
       if(stRaw2)
       {
          stDSQSens = DSM_QUAL_ALL_OK;
       }

     }

    }
	#if(COL_PLAUSIBILITY_FEAT == 1)
    else
    {
      stDSQSens = DSM_QUAL_INVALID;
    }
	#endif

    //Signal Quality of Acutuator Position Sensor
    //Signal quality is given from StdSens in case SWsharing is active.
    if(!(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_SWSHARING_BP)))
    {
#if(DELIB_RQONE00446098_SC == 1 && COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
        if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAGGRDKEY_BP))
        {
        stDSQSens = SrvB_Max_U8(stDSQSens,msg->stSensDSQ);
        }
#endif

        DSM_RepSignalQuality(msg->dsqSens, stDSQSens);
    }
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_STDACTR_MSERRCOM_FEAT == 1)
    {
        if (SrvB_GetBit(swtConf_C , DELIB_STDACTR_MSERRCOM_BP))
        {
#if(COL_PLAUSIBILITY_FEAT == 1)
            if((SrvB_GetBitU32_B(swtConf_C,DELIB_STDACTR_SWTCONF_PLAUSIBILITY_BP)) )
            {
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_CTRLDEMIN_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBit(*msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->CtrlDeMin)));
                }

                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_CTRLDEMAX_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBit(*msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->CtrlDeMax)));
                }
                bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_PYFBSIGERR_BP);
                if(bpMSErr_u8 != MSERR_NO_BITPOS)
                {
                    SrvB_PutBit(*msg->stMSErr,
                            bpMSErr_u8,
                            DSM_GetSFCErD(DSM_GetCheckStatus(msg->PyFbSigErr)));
                }
            }
#endif

#if (COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
            if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
            {
#if (COL_OBD_RHUSTD_FEAT == 1)
                if (SrvB_GetBit(swtConf_C, DELIB_STDACTR_SWTCONF_OBDRHUSTD_BP))
                {
                    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 0)
                    {
                        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY1RHU_BP);
                        if(bpMSErr_u8 != MSERR_NO_BITPOS)
                        {
                            SrvB_PutBitU32(msg->stMSErr,
                                    bpMSErr_u8,
                                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCSelmsg.DFCDiagGrdKeyRHU[0])));
                        }
                    }

                    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 1)
                    {
                        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY2RHU_BP);
                        if(bpMSErr_u8 != MSERR_NO_BITPOS)
                        {
                            SrvB_PutBitU32(msg->stMSErr,
                                    bpMSErr_u8,
                                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCSelmsg.DFCDiagGrdKeyRHU[1])));
                        }
                    }

                    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 2)
                    {
                        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY3RHU_BP);
                        if(bpMSErr_u8 != MSERR_NO_BITPOS)
                        {
                            SrvB_PutBitU32(msg->stMSErr,
                                    bpMSErr_u8,
                                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCSelmsg.DFCDiagGrdKeyRHU[2])));
                        }
                    }
                    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 3)
                    {
                        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY4RHU_BP);
                        if(bpMSErr_u8 != MSERR_NO_BITPOS)
                        {
                            SrvB_PutBitU32(msg->stMSErr,
                                    bpMSErr_u8,
                                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCSelmsg.DFCDiagGrdKeyRHU[3])));
                        }
                    }

                    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 4)
                    {
                        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY5RHU_BP);
                        if(bpMSErr_u8 != MSERR_NO_BITPOS)
                        {
                            SrvB_PutBitU32(msg->stMSErr,
                                    bpMSErr_u8,
                                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCSelmsg.DFCDiagGrdKeyRHU[4])));
                        }
                    }

                    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 5)
                    {
                        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY6RHU_BP);
                        if(bpMSErr_u8 != MSERR_NO_BITPOS)
                        {
                            SrvB_PutBitU32(msg->stMSErr,
                                    bpMSErr_u8,
                                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCSelmsg.DFCDiagGrdKeyRHU[5])));
                        }
                    }

                    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 6)
                    {
                        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY7RHU_BP);
                        if(bpMSErr_u8 != MSERR_NO_BITPOS)
                        {
                            SrvB_PutBitU32(msg->stMSErr,
                                    bpMSErr_u8,
                                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCSelmsg.DFCDiagGrdKeyRHU[6])));
                        }
                    }

                    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 7)
                    {
                        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY8RHU_BP);
                        if(bpMSErr_u8 != MSERR_NO_BITPOS)
                        {
                            SrvB_PutBitU32(msg->stMSErr,
                                    bpMSErr_u8,
                                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCSelmsg.DFCDiagGrdKeyRHU[7])));
                        }
                    }

                    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 8)
                    {
                        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY9RHU_BP);
                        if(bpMSErr_u8 != MSERR_NO_BITPOS)
                        {
                            SrvB_PutBitU32(msg->stMSErr,
                                    bpMSErr_u8,
                                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCSelmsg.DFCDiagGrdKeyRHU[8])));
                        }
                    }

                    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 9)
                    {
                        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY10RHU_BP);
                        if(bpMSErr_u8 != MSERR_NO_BITPOS)
                        {
                            SrvB_PutBitU32(msg->stMSErr,
                                    bpMSErr_u8,
                                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCSelmsg.DFCDiagGrdKeyRHU[9])));
                        }
                    }

                    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 10)
                    {
                        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY11RHU_BP);
                        if(bpMSErr_u8 != MSERR_NO_BITPOS)
                        {
                            SrvB_PutBitU32(msg->stMSErr,
                                    bpMSErr_u8,
                                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCSelmsg.DFCDiagGrdKeyRHU[10])));
                        }
                    }

                    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 11)
                    {
                        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEY12RHU_BP);
                        if(bpMSErr_u8 != MSERR_NO_BITPOS)
                        {
                            SrvB_PutBitU32(msg->stMSErr,
                                    bpMSErr_u8,
                                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCSelmsg.DFCDiagGrdKeyRHU[11])));
                        }
                    }

                    {
                        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEYERRRHU_BP);
                        if(bpMSErr_u8 != MSERR_NO_BITPOS)
                        {
                            SrvB_PutBitU32(msg->stMSErr,
                                    bpMSErr_u8,
                                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DFCSelmsg.DFCDiagGrdKeyErrRHU)));

                        }
                    }
                }
#endif
                {
                    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_DIAGGRDKEYERR_BP);
                    if(bpMSErr_u8 != MSERR_NO_BITPOS)
                    {
                        SrvB_PutBitU32(msg->stMSErr,
                                bpMSErr_u8,
                                DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKeyErr)));

                    }
                }
            }
#endif //DGK
#if (COL_DIAFADEOUT_FEAT == 1)
    if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP)) /* select Diagnosis FadeOut-Mode (BIT2:  1=ON  0=OFF) */
    {
        {
            bpMSErr_u8 = ActrLib_MSErr(MSErrCal,STDACTR_DFC_OLTMP_BP);
            if(bpMSErr_u8 != MSERR_NO_BITPOS)
            {
                SrvB_PutBitU32(msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->olTmp)));

            }
        }
    }
#endif
        }

    }
#endif
}    //VDMon fucntion
#endif //COLSTDACTR
#endif //IFDEF
#endif //IFDEF C file
