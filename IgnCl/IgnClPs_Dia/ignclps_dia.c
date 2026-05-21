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

#define     IgnClPs_DIA_ModId                            /* module identifier */

/* Include Headerfiles */
/* =================== */

#include "common.h"
#include "rba_BswSrv.h"
#include "ignclps_dia_dat.h"              /* DAMOS definitions and declarations    */
#include "ignclps_msg.h"              /* MCOP definitions and declarations    */
#include "srvb.h"               /* Basic service library. */
#include "dsm.h"
#include "spi.h"
#include "rba_IoDiagPs.h"       /* Macros for L9779/CJ721 IoExt usage */
#include "ignclpsdd_priv.h"
#include "ignclps_pubconf.h"
#include "ignclps_dia.h"              /* Private Header-file of IGNCLPS driver */
#include "ignh.h"
#include "SYC.H"  /* Header file containing different ECU states */

/* variable mapping for <8 ignition channel and MDG1 message concept */
#if (IGNCLPS_CONF_IGN_CNT <= 8)
    #if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
    	#define ABMZND abmznd_msg
	#else
    	#define ABMZND abmznd
	#endif

    #define IGNCLPS_VALDIARES           ((uint8)IgnClPs_valDiaRes)

#if (IGNCLPS_CONF_ENABENCHERR > 0)
    #define IGNCLPS_VALDIARESBENCHERR   ((uint8)IgnClPs_valDiaResBenchErr)
#endif
#else
    #if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
    	#define ABMZND ambznd_w_msg
	#else
    	#define ABMZND abmznd_w
	#endif

    #define IGNCLPS_VALDIARES           IgnClPs_valDiaRes

#if (IGNCLPS_CONF_ENABENCHERR > 0)
    #define IGNCLPS_VALDIARESBENCHERR   IgnClPs_valDiaResBenchErr
#endif
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
    #define AZOFFMSK                    azoffmsk_w_msg
    #define MOCSOP_STRDY                MoCSOP_stRdyMsg

#if ((defined IGNCLPS_CONF_ENACOIL_MSI) || (defined IGNCLPS_CONF_ENACOIL_FFZ))
	#define IGCTL_NUMFOL                IgCtl_numfol_u8
#endif
    #define B_ZESYNC                    B_zesync_msg
	#define GET_B_ZESYNC				(GET_B_zesync_msg)
    #define BATT_U                      BattU_u
    #define IGNCLPS_BATTMINTHRES_C      IgnClPs_BattUmin_C
    #define IGNCLPS_BATTMAXTHRES_C      IgnClPs_BattUmax_C
#else
    #define AZOFFMSK    	            azoffmsk_w
    #define MOCSOP_STRDY                MoCSOP_stRdy

#if ((defined IGNCLPS_CONF_ENACOIL_MSI) || (defined IGNCLPS_CONF_ENACOIL_FFZ))
	#define IGCTL_NUMFOL                fubaanz
#endif
	#define B_ZESYNC    	            B_zesync
	#define GET_B_ZESYNC	            (GET_B_zesync)
    #define BATT_U      	            ubsq
    #define IGNCLPS_BATTMINTHRES_C      IgnClPs_uBattMin_C
    #define IGNCLPS_BATTMAXTHRES_C      IgnClPs_uBattMax_C
#endif

#ifdef IGNCLPS_ENADIA
    #define IGNCLPS_ENADIACOND (EcuM_PbCfgDigbtActv == 0)
#else
    #define IGNCLPS_ENADIACOND 1
#endif


/* Return value of method DSM_DebRepCheck
 *
 * bit 0: currently an error but not debounced (DSM_ST_DEB_PRELIM_DEF_MSK)
 * bit 1: debounced error and current status is error (DSM_ST_DEB_DEFECT_MSK)
 * bit 2: debounced error but current status OK (temporarily healed; bit 1 is not set in this case!)
 *        (DSM_ST_DEB_PRELIM_HEAL_MSK)
 * bit 3: test completed in current driving cylce (DSM_ST_DEB_TST_MSK)
 *
 * The return value is used as follows, to determine effect on injection cut off mask (abmznd):
 *  - DEB_DEFECT is checked to react on every deb. error, where current status is also error
 *  - DEB_TST is also necessary to have injection available at startup until enough tests are executed and
 *    TST flag is set
 *  - PRELIM_HEAL is not in mask, because no injection cut off when current test was OK    */
#define IGNCLPS_DEBOUNCED_ERROR (DSM_ST_DEB_DEFECT_MSK | DSM_ST_DEB_TST_MSK)

void IgnClPs_Dia_ResetIgnCnt(void)
{
    /* reset all internal ignition counters for all ignition channels */
        RBA_BSWSRV_GET_LOCK_COMMON();
        IgnClPs_IgnCntCurr = 0;
        IgnClPs_IgnCntOld = 0;
        RBA_BSWSRV_RELEASE_LOCK_COMMON();
}

 /*   ignclps_conck_proc_ini */
void IgnClPs_Dia_Proc_ini(void)
{
    uint8 i;

    /* initialization for CK2xx ICs */
#ifdef IGNCLPS_CONF_CK_MODE
     /* deactivate IC diagnosis */
     IgnClPs_DiaEnaIC = MINUINT8;

     /* register and initialize all available SPI sequences */
     if (IgnClPsDD_InitTx() != E_OK)
     {
         /* set error flag */
         SET_IgnClPs_SPIInitErr;
     }
     else
     {
         CLR_IgnClPs_SPIInitErr;
     }

     /* initialization of all variables with IC array index*/
     for (i=0; i < IGNCLPS_CONF_IC_CNT; i++)
     {
         IgnClPs_CntIdDiaSpiErr[i] = 0;
         IgnClPs_ResIDChk[i] = 0;

         /* initalization of CK200 only variables */
#ifdef IGNCLPS_CONF_ENAINIT
         IgnClPs_ResICInit[i] = 0;
         IgnClPs_ResICInitOld[i] = 0;
         IgnClPs_CntInitAttempts[i] = 0;
		 IgnClPs_CntInitAttemptsOld[i] = 0;
         IgnClPs_CntInitSpiErr[i] = 0;
#endif
         /* initalization of CK200 and coil diagnosis only variables */
#ifdef IGNCLPS_CONF_ENACOIL
         IgnClPs_ResOscCal[i] = 0;
         IgnClPs_CntOscCalAttempts[i]=0;
#endif
     }
#endif

     /* initialization for all configurations */
     for (i=0; i < IGNCLPS_CONF_IGN_CNT; i++)
     {
         /* initalization of line diagnosis result */
         IgnClPs_ResLineDiag[i] = IGNCLPS_LINEDIAG_OK;

         /* initalization of CK200 coil diagnosis result */
#ifdef IGNCLPS_CONF_ENACOIL
         IgnClPs_ResCoilDiag[i] = IGNCLPS_COILDIAG_OK;
#endif

     }

     IgnClPs_DiaEnaIgn = MINUINT16;
     IgnClPs_LineDiagExec = MINUINT16;
     IgnClPs_LineDiagErrMsk = MINUINT16;
     IgnClPs_valDiaRes = MINUINT16;

     /* initialization for activated bench errors */
#if (IGNCLPS_CONF_ENABENCHERR > 0)
     IgnClPs_valDiaResBenchErr = MINUINT16;
#endif

#if (defined(IGNCLPS_STADIAENBL_SY) && (IGNCLPS_STADIAENBL_SY > 0))
    SET_IgnClPs_bStaDiaEna;
#else
    CLR_IgnClPs_bStaDiaEna;
#endif

     /* reset all ignition counters */
     IgnClPs_Dia_ResetIgnCnt();
}


void IgnClPs_Dia_Proc_100ms(void)
{
     sint16 tmpnEng;
#ifdef IGNCLPS_CONF_CK_MODE
     uint8 tmpIC;
#endif
     uint8 tmpDSMCh;
     uint tmpDSMLineScb;
     uint tmpDSMLineScg;
     uint tmpDSMLineOl;
     uint8 i;

     /* Activate diagnosis when in DRIVE and when SPI initalization was succesfull (CK only)*/
     if((SyC_stSub == SYC_DRIVE) && (IGNCLPS_ENADIACOND)
#ifdef IGNCLPS_CONF_CK_MODE
     && (!GET_IgnClPs_SPIInitErr)
#endif
     )
     {
         /* IC diagnosis loop */
#ifdef IGNCLPS_CONF_CK_MODE
         for (i=0; i < IGNCLPS_CONF_IC_CNT; i++)
         {
             /* IC diagnosis activated? */
             if(GETBIT_B(IgnClPs_DiaEnaIC,i))
             {
                 /* Check for SPI transmission errors in 100ms raster */
                 if(IgnClPsDD_ChkIdDiaSeq(i) != E_OK)
                 {
                     IgnClPs_CntIdDiaSpiErr[i]++;
                 }
#ifdef IGNCLPS_CONF_ENAINIT
				 if (IgnClPs_ResICInit[i] == IGNCLPS_ICINIT_OK)
				 {
					 PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_DevInitErr,i), DSM_FAULT_PERCENT_00, 0,0));
					 IgnClPs_CntInitAttemptsOld[i] = 0;
					 IgnClPs_ResICInitOld[i] = IGNCLPS_ICINIT_OK;
				 }
				 else if (IgnClPs_ResICInit[i] == IGNCLPS_ICINIT_ERROR)
				 {
					 PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_DevInitErr,i), DSM_FAULT_PERCENT_100, 0,0));
					 IgnClPs_CntInitAttemptsOld[i] = IgnClPs_CntInitAttempts[i];
					 IgnClPs_ResICInitOld[i] = IGNCLPS_ICINIT_ERROR;
				 }
				 else
				 {
					if(IgnClPs_ResICInitOld[i] == IGNCLPS_ICINIT_ERROR)
					{
						PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_DevInitErr,i), DSM_FAULT_PERCENT_100, 0,0));
					}
					else
					{
						PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_DevInitErr,i), DSM_FAULT_PERCENT_00, 0,0));
					}
				 }

                 /*Set DFC when error is recognized */
                 if ((IgnClPs_CntIdDiaSpiErr[i] > 0) || (IgnClPs_CntInitSpiErr[i] > 0))
#else
                 if (IgnClPs_CntIdDiaSpiErr[i] > 0)
#endif
                 {
                     PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_DevSpiErr,i), DSM_FAULT_PERCENT_100, 0,0));
					 IgnClPs_CntIdDiaSpiErr[i] = 0;
                 }
                 /* no SPI error */
                 else
                 {
                     PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_DevSpiErr,i), DSM_FAULT_PERCENT_00, 0,0));

                     /* Check IC identification */
                     IgnClPs_ResIDChk[i] = (uint8) IgnClPsDD_ChkICId(i);

                     /* Set DFC when error is recognized */
                     if(IgnClPs_ResIDChk[i] != E_OK)
                     {
                         PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_DevIdentErr,i), DSM_FAULT_PERCENT_100, 0,0));
                     }
                     else
                     {
                         PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_DevIdentErr,i), DSM_FAULT_PERCENT_00, 0,0));
                     }

					 /* Check Osc calibration (CK200 and coil diagnosis only) */
#ifdef IGNCLPS_CONF_ENACOIL
                     /* Osc calibration attempts are exceeded - set errorflag and DFC */
                     if (IgnClPs_CntOscCalAttempts[i] > IGNCLPS_CONF_CK200_OSC_CALATTEMPTS)
                     {
                         IgnClPs_ResOscCal[i] = IGNCLPS_OSCCAL_ERROR;
                         PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_DevOscErr,i), DSM_FAULT_PERCENT_100, 0,0));
                         IgnClPs_CntOscCalAttempts[i] = 0;
                     }
                     /* Start Osc check */
                     else
                     {
					     if(IgnClPs_ResICInit[i] == IGNCLPS_ICINIT_OK)
					     {
	                         IgnClPs_CntOscCalAttempts[i]++;

	                         if(IgnClPsDD_ChkOscCal(i) != E_OK)
	                         {
	                             /* Osc calibration necessary - start calibration */
	                             IgnClPs_ResOscCal[i] = IGNCLPS_OSCCAL_REQCAL;
	                             IgnClPsDD_StrtOscCal(i);
	                         }
	                         else
	                         {
	                             /* Osc calibration OK - reset DFC */
	                             IgnClPs_ResOscCal[i] = IGNCLPS_OSCCAL_OK;
	                             IgnClPs_CntOscCalAttempts[i] = 0;
	                             PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_DevOscErr,i), DSM_FAULT_PERCENT_00, 0,0));
                             }
                         }
                     } /* OscCal condition end */
#endif
                 } /* SPI error condition end */
             } /* IC dignosis enable condition end */
         } /* IC diagnosis loop end */
#endif
         /* ignition channel diagnosis loop */
         for (i=0; i < IGNCLPS_CONF_IGN_CNT_USED; i++)
         {
             /* Check DFC assignment:
              *  - DFCs are assigned like configured by the sw ignition counter - e.g. IgnH_Chl01 is DFC_XYZ_1
              *  - If IgnClPs_enaAsgnLoglPhyCyl_C is 1 - DFCs are remapped by the physical assignment calibrated in Epm_numFireSeg_C
              */
             if(IgnClPs_enaAsgnLoglPhyCyl_C > 0)
             {
                 tmpDSMCh = Epm_numFireSeg_C[i];
             }
             else
             {
                 tmpDSMCh = i;
             }

#ifdef IGNCLPS_CONF_CK_MODE
             tmpIC = IgnClPsDD_GetIgnIC(i);

             if((IgnClPs_CntIdDiaSpiErr[tmpIC] == 0) && (IgnClPs_ResIDChk[tmpIC] == E_OK)
#ifdef IGNCLPS_CONF_ENAINIT
             && (IgnClPs_CntInitSpiErr[tmpIC] == 0) && (IgnClPs_ResICInit[tmpIC] == IGNCLPS_ICINIT_OK)
#endif
             )
#else
             if(1)
#endif
             {
                 /* IGNORE RULE 3415: When dignosis is not activated azoffmsk is not relevant - therefore the side effects have no influence on functional aspect */
                 if(GETBIT_W(IgnClPs_DiaEnaIgn,i) && (GETBIT_W(AZOFFMSK,i) == 0))
                 {
                     IgnClPs_ResLineDiag[i] = IgnClPsDD_ChkLineDiag(i);

#ifdef IGNCLPS_CONF_IOEXT_MODE
                     if (IgnClPs_ResLineDiag[i] >= IGNCLPS_LINEDIAG_COMERROR)
                     {
                         PARAM_UNUSED(DSM_DebRepCheck(DFC_IgnClPs_DevComErr, DSM_FAULT_PERCENT_100,0,0));
                     }
                     else
                     {
                         PARAM_UNUSED(DSM_DebRepCheck(DFC_IgnClPs_DevComErr, DSM_FAULT_PERCENT_00,0,0));
#endif

                         tmpDSMLineScb = DSM_DebRepCheck(   DSM_DFCArray(DFC_IgnClPs_LineScb,tmpDSMCh),
                                 (IgnClPs_ResLineDiag[i] == IGNCLPS_LINEDIAG_SCTOUBATT)?
                                         DSM_FAULT_PERCENT_100 : DSM_FAULT_PERCENT_00,0,0);

                         tmpDSMLineScg = DSM_DebRepCheck(   DSM_DFCArray(DFC_IgnClPs_LineScg,tmpDSMCh),
                                 (IgnClPs_ResLineDiag[i] == IGNCLPS_LINEDIAG_SCTOGND)?
                                         DSM_FAULT_PERCENT_100 : DSM_FAULT_PERCENT_00,0,0);

                         tmpDSMLineOl = DSM_DebRepCheck(   DSM_DFCArray(DFC_IgnClPs_LineOl,tmpDSMCh),
                                 (IgnClPs_ResLineDiag[i] == IGNCLPS_LINEDIAG_OPENLOAD)?
                                         DSM_FAULT_PERCENT_100 : DSM_FAULT_PERCENT_00,0,0);

#ifdef IGNCLPS_CONF_IOEXT_MODE
                     }
#endif
                     PUTBIT_W(IgnClPs_LineDiagExec,i,1);

                     if (IgnClPs_ResLineDiag[i] != IGNCLPS_LINEDIAG_OK)
                     {
                         PUTBIT_W(IgnClPs_LineDiagErrMsk,i,1);
                     }
                     else
                     {
                         PUTBIT_W(IgnClPs_LineDiagErrMsk,i,0);
                     }

                     if (   ((tmpDSMLineScb & IGNCLPS_DEBOUNCED_ERROR) == IGNCLPS_DEBOUNCED_ERROR) || \
                            ((tmpDSMLineScg & IGNCLPS_DEBOUNCED_ERROR) == IGNCLPS_DEBOUNCED_ERROR) || \
                            ((tmpDSMLineOl & IGNCLPS_DEBOUNCED_ERROR) == IGNCLPS_DEBOUNCED_ERROR))

                     {
                         PUTBIT_W(IgnClPs_valDiaRes,i,1);
                     }
                     else
                     {

                         PUTBIT_W(IgnClPs_valDiaRes,i,0);
                     }

#ifdef IGNCLPS_CONF_ENACOIL
                     if ((IgnClPs_iMode_C == 0) && (IgnClPs_ResOscCal[tmpIC] == IGNCLPS_OSCCAL_OK)
                                                && (IgnClPs_ResLineDiag[i] == IGNCLPS_LINEDIAG_OK)
#ifdef IGNCLPS_CONF_ENACOIL_FFZ
                     && (IGCTL_NUMFOL == 0)
#endif
#ifdef IGNCLPS_CONF_ENACOIL_MSI
                     && ((IGCTL_NUMFOL == 0) || (IgnClPs_enaDiagMsi_CW > 0))
#endif
                     )
                     {
                         IgnClPs_ResCoilDiag[i] = IgnClPs_ChkCoilDiag(i);

                         if(IgnClPs_ResCoilDiag[i] == IGNCLPS_COILDIAG_UNEXPERROR)
                         {
                             /* no healing of SC/OL coil errors in case of unexpected error */
                             PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_CoilUnExpt,tmpDSMCh), DSM_FAULT_PERCENT_100, 0,0));
                         }
                         else
                         {
                             PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_CoilUnExpt,tmpDSMCh), DSM_FAULT_PERCENT_00, 0,0));

                             PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_CoilOpen,tmpDSMCh),
                                                         (IgnClPs_ResCoilDiag[i] == IGNCLPS_COILDIAG_LOWCURR)?
                                                         DSM_FAULT_PERCENT_100 : DSM_FAULT_PERCENT_00,0,0));

                             PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_CoilShCir,tmpDSMCh),
                                                         (IgnClPs_ResCoilDiag[i] == IGNCLPS_COILDIAG_HIGHCURR)?
                                                         DSM_FAULT_PERCENT_100 : DSM_FAULT_PERCENT_00,0,0));
                         }
                     }
#endif
                 } /* Ign dignosis condition end */
                 else
                 {
                     PUTBIT_W(IgnClPs_LineDiagExec,i,0);
                 }
             } /* IC diagnosis condition */
             else
             {
                 PUTBIT_W(IgnClPs_LineDiagExec,i,0);
             }
         } /* Ign diagnosis loop end */

#if (IGNCLPS_CONF_ENABENCHERR > 0)
         IgnClPs_valDiaResBenchErr = 0;

         if (IgnClPs_mskInjOffBenchErr_CW > 0)
         {
             if (IgnClPs_ignChlsBench1_C != 0)
             {
                 if ((IgnClPs_ignChlsBench1_C & IgnClPs_LineDiagExec) == IgnClPs_ignChlsBench1_C)
                 {
                     if ((IgnClPs_ignChlsBench1_C & IgnClPs_LineDiagErrMsk) == IgnClPs_ignChlsBench1_C)
                     {
                         PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_BenchErr,0), DSM_FAULT_PERCENT_100, 0,0));
                     }
                     else
                     {
                         PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_BenchErr,0), DSM_FAULT_PERCENT_00, 0,0));
                     }
                 }

                 if ((DSM_GetDebStatus(DSM_DFCArray(DFC_IgnClPs_BenchErr,0)) & IGNCLPS_DEBOUNCED_ERROR) == IGNCLPS_DEBOUNCED_ERROR)
                 {
                     IgnClPs_valDiaResBenchErr |= (uint16) IgnClPs_ignChlsBench1_C;
                 }
             }
#if (IGNCLPS_CONF_ENABENCHERR > 1)
             if (IgnClPs_ignChlsBench2_C != 0)
             {
                 if ((IgnClPs_ignChlsBench2_C & IgnClPs_LineDiagExec) == IgnClPs_ignChlsBench2_C)
                 {
                     if ((IgnClPs_ignChlsBench2_C & IgnClPs_LineDiagErrMsk) == IgnClPs_ignChlsBench2_C)
                     {
                         PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_BenchErr,1), DSM_FAULT_PERCENT_100, 0,0));
                     }
                     else
                     {
                         PARAM_UNUSED(DSM_DebRepCheck(DSM_DFCArray(DFC_IgnClPs_BenchErr,1), DSM_FAULT_PERCENT_00, 0,0));
                     }
                 }

                 if ((DSM_GetDebStatus(DSM_DFCArray(DFC_IgnClPs_BenchErr,1)) & IGNCLPS_DEBOUNCED_ERROR) == IGNCLPS_DEBOUNCED_ERROR)
                 {
                     IgnClPs_valDiaResBenchErr |= (uint16) IgnClPs_ignChlsBench2_C;
                 }
             }
#endif
         } /* Bencherror codition end */
#endif

#if (SY_ABMZND == 0)
         ABMZND = 0;
#else
         /* only single line diagnosis for abmznd */
         if((IgnClPs_mskInjOff_CW > 0)
#if (IGNCLPS_CONF_ENABENCHERR > 0)
         && (IgnClPs_mskInjOffBenchErr_CW == 0)
#endif
         )
         {
             ABMZND = IGNCLPS_VALDIARES;
         }
#if (IGNCLPS_CONF_ENABENCHERR > 0)
         /* only bench / fuse diagnosis for abmznd */
         else if((IgnClPs_mskInjOff_CW == 0) && (IgnClPs_mskInjOffBenchErr_CW > 0))
         {
             ABMZND = IGNCLPS_VALDIARESBENCHERR;
         }
         /* single line and bench diagnosis for abmznd */
         else if((IgnClPs_mskInjOff_CW > 0) && (IgnClPs_mskInjOffBenchErr_CW > 0))
         {
             ABMZND = (IGNCLPS_VALDIARESBENCHERR | IGNCLPS_VALDIARES);
         }
#endif
         else
         {
             ABMZND = 0;
         }

#endif /* SY_ABMZND */

/* SEND - PART */

		tmpnEng = Epm_nEng;

#ifdef IGNCLPS_DEBUGGING
         if(1)
#else
         if ((BATT_U > IGNCLPS_BATTMINTHRES_C) && (BATT_U < IGNCLPS_BATTMAXTHRES_C) && (GET_B_ZESYNC)) /* transmission condition begin */
#endif
         {
			if (tmpnEng > IGNCLPS_CONF_NENGLIMIT)
            {
				IgnClPs_DiaEnaIgn = MAXUINT16;
				IgnClPs_IgnCntOld = IgnH_DrvGetIgnCtr();
			}
			else
			{
				 if ((GET_IgnClPs_bStaDiaEna && (tmpnEng < IgnClPs_nEngDiaEna_C)) || (tmpnEng >= IgnClPs_nEngDiaEna_C))
                 {
					 IgnClPs_IgnCntCurr = IgnH_DrvGetIgnCtr();

					 if(IgnClPs_IgnCntOld > IgnClPs_IgnCntCurr)
					 {
						if(((uint8)((MAXUINT16 - IgnClPs_IgnCntOld) + IgnClPs_IgnCntCurr)) > (uint8)IgnClPs_Count)
						{
							IgnClPs_DiaEnaIgn = MAXUINT16;
							IgnClPs_IgnCntOld = IgnClPs_IgnCntCurr;
						}
						else
						{
							IgnClPs_DiaEnaIgn = MINUINT16;
						}
					 }
					 else
					 {
						if(((uint8)(IgnClPs_IgnCntCurr - IgnClPs_IgnCntOld)) > (uint8)IgnClPs_Count)
						{
							IgnClPs_DiaEnaIgn = MAXUINT16;
							IgnClPs_IgnCntOld = IgnClPs_IgnCntCurr;
						}
						else
						{
							IgnClPs_DiaEnaIgn = MINUINT16;
						}
					 }
				 }
				 else
				 {
					 IgnClPs_DiaEnaIgn = MINUINT16;
					 IgnClPs_IgnCntOld = IgnH_DrvGetIgnCtr();
				 }
			}
#ifdef IGNCLPS_CONF_CK_MODE
             IgnClPs_DiaEnaIC = MAXUINT8;

             for (i=0; i < IGNCLPS_CONF_IC_CNT; i++)
             {
                 IgnClPsDD_GetRdId(i);
				 if (IgnClPs_DiaEnaIgn == MAXUINT16)
				 {
					IgnClPsDD_GetRdDiag(i);
				 }
             }
#endif
         }
         else
         {
#ifdef IGNCLPS_CONF_CK_MODE
             IgnClPs_DiaEnaIC = MINUINT8;
#endif
             IgnClPs_DiaEnaIgn = MINUINT16;
			 IgnClPs_IgnCntOld = IgnH_DrvGetIgnCtr();
         }
     }
}

void IgnClPs_Dia_Proc_10ms(void)
{
#ifdef IGNCLPS_CONF_ENAINIT
    uint8 i;
    uint8 tmpstRdy;
    static uint8 tmpstRdyOld;

    if((SyC_stSub == SYC_DRIVE) && (IGNCLPS_ENADIACOND) && (!GET_IgnClPs_SPIInitErr))
    {
        tmpstRdy = MOCSOP_STRDY;

        for (i=0; i < IGNCLPS_CONF_IC_CNT; i++)
        {
			if((tmpstRdyOld == 0) && (tmpstRdy != 0))
			{
				IgnClPs_ResICInit[i] = IGNCLPS_ICINIT_REQINIT;
				IgnClPsDD_StrtICInit(i);
				IgnClPsDD_GetICInit(i);
			}
			else
			{
	            /* - Check IC initialization attempts
	             * - If IGNCLPS_CONF_CK200_INIT_ATTEMPTS is exceeded, init status is set to error to prepare DSM failure entry.
	             * - If CntInitAttempts is equal to CntInitAttemptsOld, DSM failure entry was done in 100ms raster.
	             * - In this case CntInitAttempts is reset to allow reinitialization.  */
	            if(IgnClPs_CntInitAttempts[i] > IGNCLPS_CONF_CK200_INIT_ATTEMPTS)
	            {
	                if (IgnClPs_CntInitAttemptsOld[i] == IgnClPs_CntInitAttempts[i])
	                {
	                    IgnClPs_CntInitAttempts[i] = 0;
	                }
	                else
	                {
	                    IgnClPs_ResICInit[i] = IGNCLPS_ICINIT_ERROR;
	                }
	            }

				/* - Check IC initialization attempts
				 * - If CntInitAttempts is lower than IGNCLPS_CONF_CK200_INIT_ATTEMPTS, init is allowed.
				 * - CntInitAttempts is incremented.
				 * - Send result of init read sequence of last process call is evaluted for transmission errors.
				 * - If transmission error is detected, CntInitSpiErr is incremented to prepare DSM failure entry. Init check is aborted
				 * - If no transmission error is detected, CntInitSpiErr is reset and init check is allowed.
				 * - If init data within the IC is not correct, init write sequence is sent for reinit. */
				else
				{
					if (IgnClPs_CntInitAttempts[i] > 0)
					{
						if(IgnClPsDD_ChkInitSeq(i) != E_OK)
						{
							if(IgnClPs_CntInitSpiErr[i] < MAXUINT8)
							{
								IgnClPs_CntInitSpiErr[i]++;
							}
						}
						else
						{
							if(IgnClPsDD_ChkICInit(i) != E_OK)
							{
								IgnClPs_ResICInit[i] = IGNCLPS_ICINIT_REQINIT;
								IgnClPsDD_StrtICInit(i);
							}
							else
							{
								IgnClPs_ResICInit[i] = IGNCLPS_ICINIT_OK;
								IgnClPs_CntInitAttempts[i] = 0;
								IgnClPs_CntInitSpiErr[i] = 0;
							}
						}
					}
					/* send part */
					IgnClPsDD_GetICInit(i);
					IgnClPs_CntInitAttempts[i]++;

				} /* IC attempts condition end */
            } /* IC init condition end */
        } /* Ign init loop end */
        tmpstRdyOld = tmpstRdy;
    } /* Drive codition end */

#endif
}

void IgnClPs_Dia_Proc_SyncIni(void)
{
    if(IGNCLPS_ENADIACOND)
    {
    	IgnClPs_Dia_ResetIgnCnt();
    }
}

