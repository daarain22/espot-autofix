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
#include "common.h"
                  
#include "srvb.h"
#include "srvx.h"
#include "byp.h"
#include "come_msg.h"                               /* 0 .. 1 include  of MCOP-header (own component)  */
#include "come_demcoord_dat.h"
#include "coeng.h"

 #if (TQCOORD_INHOUSE_SC == 0)
 
	#include "brk.h"
    #include "srvx.h"
    #include "avs.h"
    #include "avs_pub.h"
    #include "dsm.h"          /* diagnostic systems manager header file */
    #include "clth.h"

 #endif
 
/* start of system constant check */

#ifndef FULCOMP_SY
  #error '>>>> FULCOMP_SY not defined!'
#endif

/* End of system constant check */

/*
 *********************************************************************
 * Defines
 *********************************************************************
 */
  #if (TQCOORD_INHOUSE_SC == 0)
 
    #define COME_RMPFREEBRK_MSK       0x02     /* care about driver if brake is pressed           */
    #define COME_RMPFREEGEAR_MSK      0x04     /* care about driver if gear N or P                */
    #define COME_RMPFREECLTH_MSK      0x08     /* care about driver if clutch is open             */
    #define COME_RMPFREEINTER_MSK     0x10     /* care about driver if Interlock                  */
    #define COME_RMPFREESPD_MSK       0x20     /* care about driver if v/n <= threshold           */
    #define COME_RMPFREE_MSK          0x01     /* care about driver                               */

    #define COME_ENA_STP3_MSK         0x08     /* step3 request                                   */
    #define COME_ENA_STP2_MSK         0x04     /* step2 request                                   */
    #define COME_ENA_STP1_MSK         0x02     /* step1 request                                   */
    #define COME_ENA_BATTMIN_MSK      0x01     /* battery low request                             */
    #define COME_DRV_STP3_MSK         0x20     /* care about driver when step3 request            */
    #define COME_DRV_STP2_MSK         0x04     /* care about driver when step2 request            */
    #define COME_DRV_STP1_MSK         0x02     /* care about driver when step1 request            */
    #define COME_DRV_BATTMIN_MSK      0x01     /* care about driver when battery low request      */
    #define COME_DRV_ACDEM_MSK        0x08     /* care about driver when battery low request      */
    #define COME_DRV_TSDEM_MSK        0x10     /* care about demand from TS                       */
    #define COME_DRV_WAHT_BIT         0x08     /* BitPosition for WaterHeaterRequest WoDrv Involvment*/

#if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))

    #define COME_DRV_STRTSTOPDEM_MSK  0x40
#endif
    #define COME_ENA_OTHER_MSK        0x10     /* other requests                                  */
    #define COME_RMPTSK                 10          /* every COME_RMPTSK ramp is executed */
    #define COME_TX_LVL1_BP           0x00     /* Bit position for status of Transmit level 1 */
    #define COME_TX_LVL2_BP           0x01     /* Bit position for status of Transmit level 2 */
    #define COME_TX_SAIL_BP            0x02     /* Bit position for status of sailing mode */
    #define COME_AC_DEM_CAN_MSK        0x20     /* Air conditioner idle demand over CAN present   */
    #define COME_AC_CMP_ST_MSK         0x40     /* Air conditioner compressor state               */
    #define COME_AC_MN_SWT_MSK         0x80     /* Air conditioner main switch                    */
    #define COME_ENA_WAHT_BIT          0x08     /* Bit position for WaterHeater Request           */
    #define COME_ALWSTPDWN_AC_BP       0
    #define COME_NUMWAHTSPDREQ_ONE     1
    #define COME_ALWSTPDWN_AC_BP_TWO       2
    #define COME_ALWSTPDWN_AC_BP_THREE     3
    #define COME_ALWSTPDWN_STRTSTOP_BP 1

 #endif
 /*
 ***************************************************************************************************
 * Local Defines
 ***************************************************************************************************
 */

 /*
 ***************************************************************************************************
 * Local Type definitions
 ***************************************************************************************************
 */


 /*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
 /*
 ***************************************************************************************************
 * Description :    Initialization  for CoEM_DemCoord_Proc
 *
 * Input messages:
 *
 *
 * Output messages:
 *
 *
 *
 ***************************************************************************************************
 */
 
 /*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

void CoME_DemCoord_Proc(void);
void CoME_DemCoord_Proc_Ini(void);

#if (TQCOORD_INHOUSE_SC == 0)

#if (ECU_GENR_SY >= 6)
AVS_GetReturn_t CoME_GetAdj_Lvl1(AVS_BufMSB_t* myMSBdataBuffer, AVS_errorReason_t* myErrorReason );
AVS_GetReturn_t CoME_GetAdj_Lvl2(AVS_BufMSB_t* myMSBdataBuffer, AVS_errorReason_t* myErrorReason );
AVS_SetReturn_t CoME_SetAdj_Lvl1(AVS_BufMSB_t* myMSBdataBuffer, AVS_errorReason_t* myErrorReason );
AVS_SetReturn_t CoME_SetAdj_Lvl2(AVS_BufMSB_t* myMSBdataBuffer, AVS_errorReason_t* myErrorReason );

#else

uint8 CoME_SetAdj_Lvl1(uint8 *ptrAdj);
uint8 CoME_SetAdj_Lvl2(uint8 *ptrAdj);
uint8 CoME_GetAdj_Lvl1(uint8 *ptrAdj);
uint8 CoME_GetAdj_Lvl2(uint8 *ptrAdj);

#endif
#endif


  
  /*
 *********************************************************************
 * Type definition
 *********************************************************************
 */
   #if (TQCOORD_INHOUSE_SC == 0)
 
__PRAGMA_USE__coveh__20ms__RAM__s32__START
    static SrvX_RampParam_t CoME_Ramp;    /* ramp parameters for preemptive error */

    static SrvX_RampParam_t CoME_RampSail;    /* ramp parameters for preemptive error */
__PRAGMA_USE__coveh__20ms__RAM__s32__END
__PRAGMA_USE__coveh__20ms__RAM__x32__START
    static sint32  nrampnewState;              /* Current ramp value */
    static sint32  nsailrampState;             /* Current ramp value */
    static sint32  tmrDrvEngd;                 /* Timer for debounce */
__PRAGMA_USE__coveh__20ms__RAM__x32__END

__PRAGMA_USE__coveh__20ms__RAM__x16__START
    static sint16  nrampnew;    /* static to hold the LL - demand */
    static sint16  nSailRamp;     /* static to hold the sail mode demand */
    static sint16  nENGnewOld;  /* static to hold the LL - demand */
    static sint16  nRampEna;
    static sint16  nRampEnalocal;
    static sint16  nSail;
    static sint16 nEngMaxWoDrvMax;
    static sint16  nEngMaxWoWaHt;
__PRAGMA_USE__coveh__20ms__RAM__x16__END

__PRAGMA_USE__coveh__20ms__RAM__x8__START
    static bool    stMnSwtACOld;
    static bool    stWaHtSpdLvlReqold;
    #if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))
    static bool    stMnStrtStopOld;
    #endif
    static bool    bRampEna;
    static bool    bSailActvOld;
    static bool    bRmpWhHt;
    static uint8   rmpcnt;
    static uint8   sailrmpcnt;
    static uint8   stCoEngOld;
    static uint8    numWaHtSpdLvlReqold;
	
__PRAGMA_USE__coveh__20ms__RAM__x8__END

 #endif
 
__PRAGMA_USE__CODE__coveh__LowSpeed__START
void CoME_DemCoord_Proc_Ini(void)
{
#if (TQCOORD_INHOUSE_SC == 0)

    nrampnew    =   0;
    nRampEna    =   0;
    rmpcnt      =   0;
    nENGnewOld  =   0;
    nSail =   0;
    sailrmpcnt   =   0;
    nSailRamp =   0;
    nEngMaxWoWaHt = 0;

#endif
}
__PRAGMA_USE__CODE__coveh__LowSpeed__END

 /*
 ***************************************************************************************************
 * Description :    Torque Calculation
 *
 * Input messages:
 *                  ESS_nMax           Desired maximum speed from ESS
 *                  ESS_nMin           Desired minimum speed from ESS
 *                  ESS_trqDesAcs      Desired torque from ESS
 *                  ESS_trqResvAcs     Torque reserve of auxiliaries from ESS
 *                  PT_trqLosComp      Loss torque from PT
 *                  PT_trqResv         Torque reserve of auxiliaries from PT
 *                  TS_nMax            Desired maximum speed from TS
 *                  TS_nMin            Desired minimum speed from TS
 *                  TS_nMinAC          Desired minimum speed from TS from air condition
 *                  TS_trqDesAcs       Desired torque from TS
 *                  TS_trqResvAcs      Torque reserve of auxiliaries from TS
 *                  Strg_trqDesAcs     Desired torque from Steering Assist Pump
 *                  Strg_trqResv       Torque reserve of auxiliaries from Steering Assist Pump
 *					TS_stMnSwtAC
 *                  AirC_bNIdlDem
 *                  AirC_stCmprAct
 *                  Brk_st
 *                  Clth_st
 *                  Epm_nEng
 *                  ESS_nMin
 *                  EEM_bNIdlDemStg1
 *                  EEM_bNIdlDemStg2
 *                  Gbx_stGearLvr
 *                  PT_stTraType
 *                  SpdGov_nLimLo
 *                  SpdGov_nSetPLo
 *                  PT_rTraV2N
 *
 *
 * Output messages: CoME_nMin          desired minimum speed from auxiliaries
 *                  CoME_trqDesComp    torque desired for compensation
 *                  CoME_trqResv       torque reserve
 *                  CoVeh_trqAcs       torque desired of auxiliaries
 *					
 * Send Recieve messages:
 *					CoME_nAcsMinReq
 *
 *
 *
 * Remarks     :
 *
 * Exceptions  :
 *
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__coveh__NormalSpeed__START
void CoME_DemCoord_Proc(void)
{
 
	#if (TQCOORD_INHOUSE_SC == 0)
	
    bool    tmpbool_1;
    bool    bRmpAT;           /* sum of all ramp free from automatic */
    bool    bRmpMT;           /* sum of all ramp free from manuell   */
    bool    bRmpFree;         /* sum of all ramp free                */
    bool    bEnableStep3;    /* step3 request                       */
    bool    bEnableStep2;    /* step2 request                       */
    bool    bEnableStep1;    /* step1 request                       */
    bool    stEnableBatt;     /* low battery request                 */
    bool    stEnableAC;       /* AC requests                         */
    bool    stEnableACSelStp;  /* AC request value for consideration of step selection */
    bool    bStep1;
    bool    bAlwStpDwn;
    #if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))
    bool    bAlwStpDwnStrtStop;
    #endif
    bool    bnoHld;
    bool    bWoDrv1;
    bool    bWoDrv2;
    bool    bWoDrv3;
    bool    bWoDrvTS;         /*status of Demand from TS*/
    #if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))
    bool    bWoStrtStop;
    #endif
    bool    bWaHtSpdWoDrv;/* WaterHeaterRequest for idle speed increase without driver involvement*/
    bool    stFFSet;
    bool    stEng;
    bool    stFFReset;
    bool    bRampEnaOld;
    bool    stMnSwtAC;        /* AC status for disabling low idle increase */
    bool    bWaHtSpdLvlReq;
    bool    bDrvEngd;         /* Drive engaged */

    #if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))
    bool    stMnStrtStop;
    #endif
    bool    stCoEng;
    #if SWSVW_COPSPDDRVOFF_SY == 1
    bool    bDrvOff;
    #endif
	
	#endif

     /*Local variable used for torque calculations*/
    #if (TQCOORD_INHOUSE_SC == 0)
	 
	 uint8   stIdlSpdInc;          /* status of transmit Level 1 and 2 */
     uint8   numWaHtSpdLvlReq;   /* Water Heater Request Level for idle speed increase */
 
	 sint16  nMinAC;
     sint16  nMin;
     sint16  Dir;              /*direction of the ramp                */
     sint16  nENGStep1;
     sint16  nmax;
     sint16  nENGStep2;
     sint16  nENGStep3;
     sint16  nmaxLIGov;
     sint16  nENGnew;          /* actual demand for Eng_nAvrg */
     sint16  nrampState;
     sint16  nEngMaxWODrv;     /* maximum rpm request   */
     sint16  nEngMaxWODrv1;    /* maximum rpm request at level 1    */
     sint16  nEngMaxWODrv2;    /* maximum rpm request at level 2    */
     sint16  nEngMaxWODrv3;    /* maximum rpm request at level 3    */
     sint16  nEngMaxWODrvTS;
     sint16  nEngMaxWODrvWaHtSpdLvl; /* maximum rpm request (WoDrv) due to WaterHeaterRequest Level*/
     sint16  nWaHtSpdLvl;            /* idle speed setpoint based for Water Heater Request Level   */
     sint16  tStrtEnvSeln;  /* Tempory variable for the engine start or environment temperature */
     sint16  nMinSailLvl1;
     sint16  nMinSail;
     sint16  nMinTmp;
	 sint16 nEngSpd1 = EPM_N_ZERO;
	 sint16 nEngSpd2 = EPM_N_ZERO;
    #if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))
     sint16  nMinStrtStop;
	#endif
	 
     sint16 trqResv;
     sint16 trqDes;
	 /*Local variable used for calculations */
     sint16 tmpCal;
	 
    #endif
     sint16 trqDesAcs;
     sint16 trqCal;
	 
	 #if (TQCOORD_INHOUSE_SC == 0)
	 sint32  tiDlyDrvEngd;
	 #if (ECU_GENR_SY >= 6)
		uint8   ct_u8;
		AVS_GetReturn_t retVal;
		uint8 _CoMEMSBdataBuffer[2];
		
		uint16 nEngCoME1AVS = EPM_N_ZERO;
		uint16 nEngCoME2AVS = EPM_N_ZERO;
	 #endif 
	 
	 #endif

     /*Local variable used for torque calculations*/
     #if ((FULCOMP_SY > 0) && (TQCOORD_INHOUSE_SC == 0))
     sint16 trqLosFulComp;
    
     /*Local variable used for torque calculations*/
     sint16 trqFulResv;
     #endif

     /************************************************************************/
	#if (TQCOORD_INHOUSE_SC == 0)
	 bRmpAT        = FALSE;    /* sum of all ramp free from automatic */
     bRmpMT        = FALSE;    /* sum of all ramp free from manuell   */
     bEnableStep3  = FALSE;
     bEnableStep2  = FALSE;    /* step1 request                       */
     bEnableStep1  = FALSE;    /* step2 request                       */
     stEnableBatt  = FALSE;    /* low battery request                 */
     stEnableAC    = FALSE;    /* AC requests                         */
     bAlwStpDwn    = FALSE;
    #if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))
     bAlwStpDwnStrtStop = FALSE;
    #endif
     bnoHld        = FALSE;
     bWoDrv1       = FALSE;
     bWoDrvTS      = FALSE;
     bWoDrv2       = FALSE;
     bWoDrv2       = FALSE;
     bWoDrv3       = FALSE;
    #if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))
     bWoStrtStop   = FALSE;
    #endif
     bWaHtSpdWoDrv = FALSE;

     stEnableACSelStp = FALSE;
    #if SWSVW_COPSPDDRVOFF_SY == 1
     bDrvOff       = FALSE;
    #endif
     nMinAC        = ENG_N_ZERO;
     stIdlSpdInc   = 0;
     bRampEnaOld   = bRampEna;
     nEngMaxWODrv1 = ENG_N_ZERO;
     nEngMaxWODrv2 = ENG_N_ZERO;
     nEngMaxWODrv3 = ENG_N_ZERO;
     nEngMaxWODrvTS = ENG_N_ZERO;
     nWaHtSpdLvl = ENG_N_ZERO;
     nEngMaxWODrvWaHtSpdLvl = ENG_N_ZERO;
     tiDlyDrvEngd = SrvB_MulDiv32( CoME_tiDrvTrnOnDly_C,
                                  NORM_SEC_US,    /* Multiplying by 1000000, sec to us conversion */
                                  TIME_S_RES_REV);/* Dividing by 100 to cancel out Time_s */
	 
	#endif
      
    #if ((FULCOMP_SY > 0) && (TQCOORD_INHOUSE_SC == 0))
     
    trqLosFulComp =  PT_trqLosFulComp;
    CoME_trqDesFulComp = trqLosFulComp; 
    trqFulResv = (sint16)TRQ_ZERO;
    CoME_trqFulResv = trqFulResv; 
    #endif
 
     /************************************************************************/

    #if (STAPMP_SY > 0)
    trqDesAcs =  Strg_trqDesAcs;
    #else
    trqDesAcs =  TRQ_ZERO;
    #endif

     trqCal = SrvB_Add16(TS_trqDesAcs , trqDesAcs);

     /* Torque desired of auxiliaries updated*/
     CoVeh_trqAcs = SrvB_Add16(trqCal , ESS_trqDesAcs);

     #if defined(COME_DEMCOORD_CALC_BYP)
     COME_DEMCOORD_CALC_BYP
     #endif

#if (TQCOORD_INHOUSE_SC == 0)


     #if (STAPMP_SY > 0)
     trqDes =  Strg_trqDes;
     #else
     trqDes =  TRQ_ZERO;
     #endif


    trqCal = SrvB_Add16(((SrvB_GetBit(CoME_swtSelTrqDesComp_C, 1)) ? TS_trqDesAcs: TRQ_ZERO), 
                       ((SrvB_GetBit(CoME_swtSelTrqDesComp_C, 2)) ? trqDes : TRQ_ZERO )) ;
						
    trqCal = SrvB_Add16( trqCal, ((SrvB_GetBit(CoME_swtSelTrqDesComp_C, 3))  ? ESS_trqDesAcs :TRQ_ZERO )) ;

/* Torque desired for compensation updated  */
	 
    CoME_trqDesComp = SrvB_Add16( trqCal,  ((SrvB_GetBit( CoME_swtSelTrqDesComp_C,0))? PT_trqLosComp : TRQ_ZERO));
                      	
     /************************************************************************/


     /*********************************************/
     if(CoME_swtResvActvNoCond_C ||
          !(VehMot_stPrpCrCtl || VehMot_stPrpAccPed))
          {
              trqCal = SrvB_Max_S16 (PT_trqResv , TS_trqResvAcs);

              #if ((STAPMP_SY > 0) && (STAPMP_RESV_SY > 0))
              trqResv =  Strg_trqResv;
              #else
              trqResv =  TRQ_ZERO;
              #endif
              
              tmpCal = SrvB_Max_S16 (trqResv , ESS_trqResvAcs);

              /* Torque reserve updated */
              CoME_trqResv = SrvB_Max_S16 (trqCal , tmpCal);
          }
          else
          {
              CoME_trqResv = TRQ_ZERO;
          }
     /*****************************************/


     /*********************************************/
     /* Calculation of CoME_nMin and */
     
	     /* Check the type of transmission: 0 - Manual, 1 - Automatic */
    if(PT_stTraType != TRATYPE_MT_SY)
    {
        /* if brake is pressed and ramp is free ( Bit 1) */
        bRmpAT = (bool)(CoME_swtRmpFree_C & COME_RMPFREEBRK_MSK) &&
                 (Brk_st == BRK_ST_3);

        /* if gear is N or P and ramp is free ( Bit 2) */
        bRmpAT =  (bool)(bRmpAT ||
                  ((bool)(CoME_swtRmpFree_C & COME_RMPFREEGEAR_MSK) &&
                   ((Gbx_stGearLvr == GBX_GEARLVR_N) ||
                    (Gbx_stGearLvr == GBX_GEARLVR_P) ||
                    (bRmpWhHt != FALSE))
                  ));
        /* consider the covnerter clutch status information only in case of no error */
        /* if DCT-clutch is open and ramp is free ( Bit 3) */
        bRmpAT =  bRmpAT ||
                      ( DSM_GetDscPermission(FId_CoME_Convst) &&
                        ((bool)(CoME_swtRmpFree_C & COME_RMPFREECLTH_MSK) &&
                        (Gbx_stConvClth == FALSE))
                      );
    }
    else
    {

        /* if main switch for ramp free ( Bit 0 ) */
        bRmpMT = (CoME_swtRmpFree_C & COME_RMPFREE_MSK);

        /* if Interlock switch is pressed and ramp free ( Bit 4 ) */
        bRmpMT = bRmpMT ||
                 ( SrvB_GetBit(Clth_st,CLTH_ST_AUTOSTRT_BP) &&
                   (bool)(CoME_swtRmpFree_C & COME_RMPFREEINTER_MSK)
                 );

        /* if v/n is less or equal than CoME_rVnThreshold_C and ramp is free ( Bit 5 ) */
        bRmpMT = (bool)(bRmpMT ||
                 ((PT_rTraV2N <= CoME_rVnThres_C ) &&
                  (bool)(CoME_swtRmpFree_C & COME_RMPFREESPD_MSK)
                 ));
    }

    /* update ramp free status */
    bRmpFree = (bRmpAT || bRmpMT);

    /* Update the Measuring point */
    CoME_bRmpFree_mp = bRmpFree;

 /*****************************************************************************************/
 /* end come_demcoord__2: Conditions for ramp free                                     */
 /*****************************************************************************************/

 /*****************************************************************************************/
 /* begin come_demcoord__11                                                            */
 /*****************************************************************************************/

    #if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))
        if(SwsVW_stStrtStopSys >= 2)
            {
                CoME_nMinStrtStop = SrvX_IpoCurveS16(EngDa_tFld[CoME_numTEng_C], CoME_nMinStrtStop_CUR);
            }
        else
            {
                CoME_nMinStrtStop = ENG_N_ZERO;
            }
    #endif

 /*****************************************************************************************/
 /* end come_demcoord__11                                                               */
 /*****************************************************************************************/


 /*****************************************************************************************/
 /* begin come_demcoord__1                                                           */
 /*****************************************************************************************/
 /* calculate the AC status request for increase in step selection for low idle speed */

    stEnableACSelStp = (bool)((DSM_GetDscPermission(FId_CoME_AirC_bNIdlDem)) && AirC_bNIdlDem  &&
                          (bool)(CoME_swtEnaReq_C & COME_AC_DEM_CAN_MSK));

    tmpbool_1 = DSM_GetDscPermission(FId_CoME_IdlDem);
    /* if step2 requestion is free */
    if (CoME_swtEnaReq_C & COME_ENA_STP2_MSK)
    {
        bEnableStep2 = (tmpbool_1 && EEM_bNIdlDemStg2)||
                        ((CoME_swtLoIdlStpIncSel_C==1)&& (stEnableACSelStp));
    }

    /*Update the Measuring Point*/
    CoME_bStp2_mp = bEnableStep2;

    /* if step2 requestion is free */
    if (CoME_swtEnaReq_C & COME_ENA_STP3_MSK)
    {
        bEnableStep3 = tmpbool_1 && EEM_bNIdlDemStg3 ;
    }

    /*Update the Measuring Point*/
    CoME_bStp3_mp = bEnableStep3;


    /* if step1 requestion is free */
    if (CoME_swtEnaReq_C & COME_ENA_STP1_MSK)
    {
        bEnableStep1 = tmpbool_1 && EEM_bNIdlDemStg1 ;
    }

    /* if low battery */
    if ((ESS_nMin > ENG_N_ZERO) && (bool)(CoME_swtEnaReq_C & COME_ENA_BATTMIN_MSK))
    {
        stEnableBatt = TRUE;
    }

    /* if AC request */
    stEnableAC = (bool) (((CoME_swtLoIdlStpIncSel_C==0)&& (stEnableACSelStp))
                         ||(((AirC_stCmprAct)) && (bool)(CoME_swtEnaReq_C & COME_AC_CMP_ST_MSK))
                         ||((TS_stMnSwtAC) && (bool)(CoME_swtEnaReq_C & COME_AC_MN_SWT_MSK)));

    bStep1 = (bool) (bEnableStep1 || stEnableBatt || stEnableAC);

    /* if Water Heater request */

    #if ((WAHT_SY ==1) && (WAHTEL_SWTHWORCAN_SY != 1))
    if  (SrvB_GetBit(CoME_swtEnaReq_C, COME_ENA_WAHT_BIT))
    {
        numWaHtSpdLvlReq = WaHt_numIdlSpdReq ;
    }
    else
    {
        numWaHtSpdLvlReq = ZERO;
    }
    #else
    if((SrvB_GetBit(CoME_swtEnaReq_C, COME_ENA_WAHT_BIT)) && AirC_bWtHtrDem && (!AirC_bNoHtgPwrDem))
    {
        numWaHtSpdLvlReq = COME_NUMWAHTSPDREQ_ONE;

    }
    else
    {
        numWaHtSpdLvlReq = ZERO ;
    }
    #endif

    /*Update the Measuring Point*/
    CoME_bNIdlDemStg1_mp = bEnableStep1;
    CoME_bNIdlDemESS_mp = stEnableBatt;
    CoME_bNIdlDemAirC = stEnableAC;
    CoME_bStp1_mp = bStep1;
    CoME_numWaHtSpdLvlReq_mp = numWaHtSpdLvlReq;

    /*increase in idle speed without driver inclusion at level 1*/
    if  (  (bEnableStep1 && (bool)(CoME_swtDrv_C & COME_DRV_STP1_MSK ))
        || (stEnableBatt  && (bool)(CoME_swtDrv_C & COME_DRV_BATTMIN_MSK ))
        || (stEnableAC    && (bool)(CoME_swtDrv_C & COME_DRV_ACDEM_MSK )))
    {
        bWoDrv1 = TRUE;
    }
    /*increase in idle speed without driver inclusion at level 2 */
    if  ((bEnableStep2 && (bool)(CoME_swtDrv_C & COME_DRV_STP2_MSK)))
    {
        bWoDrv2 = TRUE;
    }
    /*increase in idle speed without driver inclusion at level 3 */
    if  ((bEnableStep3 && (bool)(CoME_swtDrv_C & COME_DRV_STP3_MSK)))
    {
        bWoDrv3 = TRUE;
    }


    /* increase in idle speed due to TS                            */
    if ((TS_nMinAC > ENG_N_ZERO ) && (bool)( CoME_swtDrv_C & COME_DRV_TSDEM_MSK))
    {
        bWoDrvTS = TRUE;
    }

    #if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))
    if ((CoME_nMinStrtStop > ENG_N_ZERO ) && (bool)( CoME_swtDrv_C & COME_DRV_STRTSTOPDEM_MSK))
    {
        bWoStrtStop = TRUE;
    }
    #endif

    /*increase in idle speed without driver inclusion due to WaterHeater elements */
    if ((SrvB_GetBit(CoME_swtDrv_C, COME_DRV_WAHT_BIT)) && (numWaHtSpdLvlReq > 0))
    {
        bWaHtSpdWoDrv = TRUE ;
    }

    /*Update the Measuring Point*/
    CoME_bWoDrv1_mp     = bWoDrv1;
    CoME_bWoDrv2_mp     = bWoDrv2;
    CoME_bWoDrv3_mp     = bWoDrv3;
    CoME_bWoDrvTS_mp    = bWoDrvTS;
    #if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))
    CoME_bWoStrtStop_mp = bWoStrtStop;
    #endif
    CoME_bWaHtSpdWoDrv_mp = bWaHtSpdWoDrv;

    /* To check TS_nMinAC is Positive non 0 or the main switch state*/
    stMnSwtAC = (bool)(TS_stMnSwtAC || (sint16)(TS_nMinAC > ENG_N_ZERO ));

    if ((stMnSwtAC == FALSE) && (stMnSwtACOld != FALSE) && (SrvB_GetBit(CoME_swtbAlwStpDwn_C,COME_ALWSTPDWN_AC_BP)) )
    {
        bAlwStpDwn = TRUE;
    }

    #if SWSVW_COPSPDDRVOFF_SY == 1
        bDrvOff = SwsVW_bCoPSpdDrvOff && CoME_swtCoPSpdDrvOffEna_C;
        bAlwStpDwn = bAlwStpDwn || bDrvOff;
    #endif

    /*Engine speed requirement in case of heating power requirement through CAN*/

    if (numWaHtSpdLvlReq >ZERO)
    {
       bWaHtSpdLvlReq = TRUE;
    }
    else
    {
       bWaHtSpdLvlReq = FALSE;
    }

    bAlwStpDwn =(bAlwStpDwn ||((SrvB_GetBit(CoME_swtbAlwStpDwn_C,COME_ALWSTPDWN_AC_BP_TWO)) &&

    ((bWaHtSpdLvlReq==FALSE)&&(stWaHtSpdLvlReqold))));

    bAlwStpDwn =(bAlwStpDwn ||((SrvB_GetBit(CoME_swtbAlwStpDwn_C,COME_ALWSTPDWN_AC_BP_THREE)) &&

    (numWaHtSpdLvlReq < numWaHtSpdLvlReqold)));

    /*updating the current status to static variable*/

    stWaHtSpdLvlReqold =bWaHtSpdLvlReq;

    numWaHtSpdLvlReqold =numWaHtSpdLvlReq;

    stMnSwtACOld =  stMnSwtAC;

    #if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))
    /* To check TS_nMinAC is Positive non 0 or the main switch state*/
    stMnStrtStop = (bool)(CoME_nMinStrtStop > (sint16)ENG_N_ZERO);

    if ((stMnStrtStop == FALSE) && (stMnStrtStopOld != FALSE) && (SrvB_GetBit(CoME_swtbAlwStpDwn_C,COME_ALWSTPDWN_STRTSTOP_BP)))
    {
        bAlwStpDwnStrtStop = TRUE;
    }

    stMnStrtStopOld =  stMnStrtStop;

    bAlwStpDwn = bAlwStpDwnStrtStop || bAlwStpDwn;

    #endif

    CoME_bAlwStpDwn_mp = bAlwStpDwn;

 /*****************************************************************************************/
 /* end come_demcoord__1                                                               */
 /*****************************************************************************************/

 /*****************************************************************************************/
 /* begin come_demcoord__4                                                             */
 /*****************************************************************************************/

    /* this switch is shown within come_demcoord_inl_8 */
    /* if step1 requestion */
    #if SWSVW_COPSPDDRVOFF_SY == 1
      if ( bStep1 && !bDrvOff )
    #else
      if ( bStep1 != FALSE )
    #endif
    {
    /* Limit the adjustment value */
	#if (ECU_GENR_SY >= 6)
		retVal = Avs_Get(AvsId_COME1_ADAP_VAL, _CoMEMSBdataBuffer);
		for (ct_u8 = 0;ct_u8 < 2;ct_u8++)
		{
			nEngSpd1 += (_CoMEMSBdataBuffer[ct_u8] << (8*ct_u8));
		}
	#else
		nEngSpd1 =AVS_COME1_ADAP_VAL_S16;
	#endif
	
    nENGStep1 = SrvB_RangeLimiter_S16 (nEngSpd1, CoME_nLvlMin_C, CoME_nLvlMax_C);
    /* Add the adjustment value to the Application data */
    nENGStep1 = SrvB_Add16( nENGStep1, CoME_nENGStp1_C);
    }
    else
    {
        nENGStep1 = EPM_N_ZERO;
    }

    /* if step2 requestion */
    if( bEnableStep2 != FALSE )
    {
        /* Limit the adjustment value */
		#if (ECU_GENR_SY >= 6)
			retVal = Avs_Get(AvsId_COME2_ADAP_VAL, _CoMEMSBdataBuffer);
			for (ct_u8 = 0;ct_u8 < 2;ct_u8++)
			{
				nEngSpd2 += (_CoMEMSBdataBuffer[ct_u8] << (8*ct_u8));
			}
		#else
			nEngSpd2 =AVS_COME2_ADAP_VAL_S16; 
		#endif
        nENGStep2 = SrvB_RangeLimiter_S16 (nEngSpd2, CoME_nLvlMin_C, CoME_nLvlMax_C);
        /* Add the adjustment value to the Application data */
        nENGStep2 = SrvB_Add16( nENGStep2, CoME_nENGStp2_C);
    }
    else
    {
        nENGStep2 = EPM_N_ZERO;
    }

    /* if step3 requestion */
    if( bEnableStep3 != FALSE )
    {
        /* Limit the adjustment value */
        nENGStep3 =  CoME_nENGStp3_C;
    }
    else
    {
        nENGStep3 = EPM_N_ZERO;
    }

    if(CoME_swtTSeln_C == 0)
    {
        tStrtEnvSeln = EngDa_tStrt;
    }
    else
    {
        tStrtEnvSeln = EnvT_t;
    }

    CoME_tSelnWaHtSpdLvl_mp = tStrtEnvSeln;

    /* if Water Heater requestion */
    switch(numWaHtSpdLvlReq)
    {
        case 1:
        nWaHtSpdLvl = SrvX_IpoMapS16S16(EngDa_tEng, tStrtEnvSeln, CoME_nWaHtSpdLvl1_MAP);  /* request level 1 */
        break;
        case 2:
        nWaHtSpdLvl = SrvX_IpoMapS16S16(EngDa_tEng, tStrtEnvSeln, CoME_nWaHtSpdLvl2_MAP);  /* request level 2 */
        break;
        case 3:
        nWaHtSpdLvl = SrvX_IpoMapS16S16(EngDa_tEng, tStrtEnvSeln, CoME_nWaHtSpdLvl3_MAP);  /* request level 3 */
        break;
        default:
        nWaHtSpdLvl = EPM_N_ZERO;           /* no request */
        break;
    }

    /* Checking if drive is engaged */
    bDrvEngd = (bool) ((PT_stTraType != TRATYPE_MT_SY)  &&
                       (Gbx_stGearLvr != GBX_GEARLVR_N) &&
                       (Gbx_stGearLvr != GBX_GEARLVR_P));

    bDrvEngd = (bool) SrvX_TrnOnDly( bDrvEngd, &tmrDrvEngd, tiDlyDrvEngd ,DT);
    bDrvEngd = (bool) (bDrvEngd && (nEngMaxWoWaHt < nWaHtSpdLvl));

    if(bDrvEngd)
    {
        switch(numWaHtSpdLvlReq)
        {
            case 1:
            nWaHtSpdLvl = SrvX_IpoMapS16S16(EngDa_tEng, tStrtEnvSeln, CoME_nWaHtLowSpdLvl1_MAP);
            break;
            case 2:
            nWaHtSpdLvl = SrvX_IpoMapS16S16(EngDa_tEng, tStrtEnvSeln, CoME_nWaHtLowSpdLvl2_MAP);
            break;
            case 3:
            nWaHtSpdLvl = SrvX_IpoMapS16S16(EngDa_tEng, tStrtEnvSeln, CoME_nWaHtLowSpdLvl3_MAP);
            break;
            default:
            nWaHtSpdLvl = EPM_N_ZERO;           /* no request */
            break;
        }

        nWaHtSpdLvl = (sint16) SrvB_Max_S16(nWaHtSpdLvl, nEngMaxWoWaHt);
    }

    /* this switch is shown within come_demcoord_inl_8 */
    #if SWSVW_COPSPDDRVOFF_SY == 1
        if ( bDrvOff )
        {
            nMinAC = ENG_N_ZERO;
        }
        else
    #endif
        {
            nMinAC = TS_nMinAC;
        }

    /*update the measuring point*/
	#if (ECU_GENR_SY >= 6)
		retVal = Avs_Get(AvsId_COME1_ADAP_VAL, _CoMEMSBdataBuffer);
		for (ct_u8 = 0;ct_u8 < 2;ct_u8++)
		{
			
			nEngCoME1AVS += (_CoMEMSBdataBuffer[ct_u8] << (8*ct_u8));
			
		}
		CoME_dnLvl1_mp = nEngCoME1AVS;
		retVal = Avs_Get(AvsId_COME2_ADAP_VAL, _CoMEMSBdataBuffer);
		for (ct_u8 = 0;ct_u8 < 2;ct_u8++)
		{
		
			nEngCoME2AVS += (_CoMEMSBdataBuffer[ct_u8] << (8*ct_u8));
			
		}		
		CoME_dnLvl2_mp = nEngCoME2AVS;
	#else
		CoME_dnLvl1_mp = AVS_COME1_ADAP_VAL_S16;
		CoME_dnLvl2_mp = AVS_COME2_ADAP_VAL_S16;
	#endif
	CoME_nLvl1_mp = nENGStep1;
    CoME_nLvl2_mp = nENGStep2;
    CoME_nLvl3_mp = nENGStep3;
    CoME_nWaHtSpdLvl_mp = nWaHtSpdLvl;
    CoME_bGearLvrDrv_mp = bDrvEngd;


 /*****************************************************************************************/
 /* end come_demcoord__4                                                               */
 /*****************************************************************************************/

 /*****************************************************************************************/
 /* begin come_demcoord__8                                                             */
 /*****************************************************************************************/


    /* maximum step1,step2 and mininmum request for AC */
    nmax = SrvB_Max_S16(nENGStep1,nMinAC);
    nmax = SrvB_Max_S16(nmax, nENGStep2);
    nmax = SrvB_Max_S16(nmax, nENGStep3);

    if( bWoDrv1 != FALSE)
    {
        nEngMaxWODrv1 = nENGStep1;
    }
    else
    {
        nEngMaxWODrv1 = EPM_N_ZERO;
    }

    if (bWoDrv2 != FALSE )
    {
        nEngMaxWODrv2 = nENGStep2;
    }
    else
    {
        nEngMaxWODrv2 = EPM_N_ZERO;
    }

    if (bWoDrv3 != FALSE )
    {
        nEngMaxWODrv3 = nENGStep3;
    }
    else
    {
        nEngMaxWODrv3 = EPM_N_ZERO;
    }

    if (bWoDrvTS != FALSE )
    {
        nEngMaxWODrvTS = nMinAC;
    }
    else
    {
        nEngMaxWODrvTS = EPM_N_ZERO;
    }

    if (bWaHtSpdWoDrv != FALSE )
    {
        nEngMaxWODrvWaHtSpdLvl = nWaHtSpdLvl;
    }
    else
    {
        nEngMaxWODrvWaHtSpdLvl = EPM_N_ZERO;
    }

    #if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))
    if (bWoStrtStop != FALSE )
    {
        nMinStrtStop = CoME_nMinStrtStop;
    }
    else
    {
        nMinStrtStop = EPM_N_ZERO;
    }
    #endif

    /*the maximum speed required from the accesiories without drivers inclusions*/
    nEngMaxWODrv = SrvB_Max_S16(nEngMaxWODrv1, nEngMaxWODrv2);
    nEngMaxWODrv = SrvB_Max_S16(nEngMaxWODrv, nEngMaxWODrv3);
    nEngMaxWODrv = SrvB_Max_S16(nEngMaxWODrv, nEngMaxWODrvTS);
    nEngMaxWODrv = SrvB_Max_S16(nEngMaxWODrv, nEngMaxWODrvWaHtSpdLvl);

    #if ((CMBTYP_SY == CMBTYP_DS) && (STSP_SY > 0))
        nmax = SrvB_Max_S16(nmax, CoME_nMinStrtStop);
        nEngMaxWODrv = SrvB_Max_S16(nEngMaxWODrv, nMinStrtStop);
    #endif

    nEngMaxWoWaHt = nmax;
    nmax = (sint16) SrvB_Max_S16(nmax, nWaHtSpdLvl);

    /*Updating the measurement points */
    CoME_nEngMaxWoWaHt_mp = nEngMaxWoWaHt;
    CoME_nEngMax_mp = nmax;
    CoME_nEngMaxWoDrv_mp = nEngMaxWODrv;

 /*****************************************************************************************/
 /* end come_demcoord__8                                                               */
 /*****************************************************************************************/

 /*****************************************************************************************/
 /* begin come_demcoord__6                                                             */
 /*****************************************************************************************/

    nmaxLIGov =SrvB_Max_S16(nmax, SpdGov_nLimLo);

    if ( ( Epm_nEng > SrvB_Add16(CoME_nEngOfs_C, nmaxLIGov)) ||
         ((nmax < SpdGov_nLimLo) && (bAlwStpDwn != FALSE))
       )
    {
        bnoHld = TRUE;
    }
    else
    {

    }

    CoME_bnoHld_mp =  bnoHld;

 /*****************************************************************************************/
 /* end come_demcoord__6                                                               */
 /*****************************************************************************************/

 /*****************************************************************************************/
 /* begin come_demcoord__7                                                             */
 /*****************************************************************************************/

    if((bRampEna != FALSE) && (CoME_stRmpWaHtEna_C != FALSE) && (bRmpFree !=FALSE))
    {
        nEngMaxWoDrvMax = SrvB_Max_S16(nEngMaxWODrv,nEngMaxWoDrvMax);
    }
    else
    {
        nEngMaxWoDrvMax = nEngMaxWODrv;
    }
    CoME_nEngMaxWoDrvMax_mp = nEngMaxWoDrvMax;

    if(nWaHtSpdLvl != nEngMaxWODrv)
    {
        bRmpWhHt = FALSE;
    }
    else if((nWaHtSpdLvl == nEngMaxWoDrvMax) && (CoME_stRmpWaHtEna_C != FALSE) && (bRmpFree !=FALSE))
    {
        bRmpWhHt = TRUE;
    }
    else
    {
        /* do nothing keep the previous values for flip flop */
    }
    CoME_stRmpWaHt_mp = bRmpWhHt;

    if(SrvB_GetBit(CoME_swtbTypeRmpInitVal_C,0))
    {
        if(CoEng_st == COENG_RUNNING)
            {
                stEng = TRUE;
            }
        else
            {
                stEng = FALSE;
            }
        }

    else
    {

        stEng = TRUE;
    }

    /* Ramp Functionality - Speed increase without driver's interference */

    /* set flipflop */
    stFFSet = (bool) ((bRmpFree != FALSE) && (stEng) && (nEngMaxWODrv > EPM_N_ZERO));

    /* reset flipflop */
    stFFReset = (bool)((bnoHld != FALSE) && (((bRmpWhHt != FALSE ) ? nrampnew : nRampEnalocal) > nEngMaxWODrv));

    if(stFFReset != FALSE )
    {
        bRampEna = FALSE;
    }
    else
    {
        if(stFFSet != FALSE)
        {
            bRampEna = TRUE;
        }
    }

    if(bRmpFree != FALSE)
    {
         if (bRampEna != FALSE)
         {
             if ( bRmpWhHt == FALSE )
             {
             nRampEnalocal =  SrvB_Max_S16( nEngMaxWODrv, nRampEnalocal );
             nRampEna  =  nRampEnalocal;
         }
             else
         {
                nRampEnalocal =  nEngMaxWODrv;
                nRampEna  =  nRampEnalocal;
             }
         }
        else
         {
             nRampEna = EPM_N_ZERO;
             nRampEnalocal = EPM_N_ZERO;
         }
    }
    else
    {
         nRampEna = EPM_N_ZERO;
    }

    stCoEng = CoEng_st;

    if( bRampEna != FALSE)
    {
        if(bRampEnaOld == FALSE)
        {
            /* limit start value for ramp with HLSDem_nSetPLo */
        if (SrvB_GetBit(CoME_swtbTypeRmpInitVal_C,1) && (stCoEngOld != COENG_RUNNING))
        {
            nrampState = nEngMaxWODrv;
        }
            else
        {
                nrampState = SrvB_Min_S16(SpdGov_nSetPLo[SPDGOV_NSETP_ARRAY_HLSDEM_POS], nEngMaxWODrv);
        }

        nrampnewState = (sint32)nrampState;

        }

        rmpcnt ++;
        /* to realize lower sample times */
        if( rmpcnt == COME_RMPTSK )
        {

            /* set the ramp slope */
            CoME_Ramp.SlopePos = (sint32)SrvB_Min_S16(CoME_dnRmpPos_C, COME_DRPNMAX);
            if((bRmpWhHt != FALSE) && (bRmpFree != FALSE))
            {
                if(bDrvEngd)
                {
                    CoME_Ramp.SlopeNeg = CoME_dnLvrRmpNeg_C;
                    CoME_Ramp.SlopePos = 0;
                }
                else
                {
                    CoME_Ramp.SlopeNeg = CoME_dnRmpNeg_C;
                }
            }
            else
            {
                CoME_Ramp.SlopeNeg = 0;
            }

            Dir = RAMP_END;
            nrampnew = (sint16) SrvX_Ramp( nRampEna,
                                           &nrampnewState,
                                           &Dir,
                                           &CoME_Ramp,
                                           DT*COME_RMPTSK);

            /* sample time */
            rmpcnt    = 0;
        }
    }
    else
    {
       nrampnew = EPM_N_ZERO;
       nRampEna = EPM_N_ZERO;
    }
    stCoEngOld    = stCoEng;
    CoME_stRmpEna_mp   = bRampEna;
    CoME_nMinRmp_mp    = nrampnew;

 /*****************************************************************************************/
 /* end come_demcoord__7                                                               */
 /*****************************************************************************************/

 /*****************************************************************************************/
 /* begin come_demcoord__3                                                             */
 /*****************************************************************************************/

    /* for transmit level1 */
    /* MAX of nHold and nRamp, greater or equal to CoME_nENGStep1_C + offset
       and the step1 is enabled */

    if((bnoHld)|| ((bRmpWhHt) && (nrampnew > nEngMaxWODrv)))
    {
        nENGnew   = nmax ;
    }
    else
    {
       nENGnew   = nENGnewOld;
    }
    nMinTmp = SrvB_Max_S16 (nENGnew, nrampnew);
 /*****************************************************************************************/
 /* begin come_demcoord__12                                                             */
 /*****************************************************************************************/
    if((Gbx_bSailActv != FALSE) && (EEM_stSail == 1) )
    {
        nMinSailLvl1 = CoME_nMinSailLvl1_C;
    }
    else
    {
        nMinSailLvl1 = 0;
    }
    if((Gbx_bSailActv != FALSE) && (EEM_stSail == 2) )
    {
        nSail = CoME_nMinSailLvl2_C;
    }
    else
    {
        nSail = nMinSailLvl1;
    }

    /* Rising edge of Gbx_bSailActv */
    if ((Gbx_bSailActv != FALSE) && (bSailActvOld == FALSE))
    {
        nsailrampState = (sint32)HLSDem_nSetPLo;
    }

    if (Gbx_bSailActv == FALSE)
    {
        nSail = 0;
    }
            sailrmpcnt ++;

        if( sailrmpcnt == COME_RMPTSK )
        {
        CoME_RampSail.SlopeNeg = (sint32)CoME_dnRampSailNeg_C;
        CoME_RampSail.SlopePos = (sint32)CoME_dnRampSailPos_C;

        Dir = RAMP_END;
        nSailRamp = (sint16) SrvX_Ramp(nSail,
                                          &nsailrampState,
                                          &Dir,
                                          &CoME_RampSail,
                                          DT*COME_RMPTSK);
                                        /* sample time */

        sailrmpcnt = 0;
    }


    if( DSM_GetDscPermission(FId_CoME_SailErr) &&
        (CoME_stSailEna_C != FALSE)            &&
        (PT_stTraType != TRATYPE_MT_SY))
    {
        nMinSail = nSailRamp;
    }
    else
    {
        nMinSail = 0;
    }

 /*****************************************************************************************/
 /* end come_demcoord__12                                                               */
 /*****************************************************************************************/

    nMin = SrvB_Max_S16(nMinTmp, nMinSail);

#if SWSVW_COMEMMNGAUXENGCMPN_SY == SWSVW_COMEMMNGAUXENGCMPN_V1
    nMin = SrvB_Max_S16(nMin, SwsVW_nIdlMin);
#endif

 /*****************************************************************************************/
 /* end come_demcoord__3                                                               */
 /*****************************************************************************************/

 /*****************************************************************************************/
 /* begin come_demcoord__5                                                             */
 /*****************************************************************************************/

    #if SWSVW_COPSPDDRVOFF_SY == 1
      if( (nMin >= nENGStep1) && (bStep1) && (!bDrvOff))
    #else
      if( (nMin >= nENGStep1) && (bStep1))
    #endif
    {
        SrvB_SetBit(stIdlSpdInc, COME_TX_LVL1_BP);
    }

    /* for transmit level2 */
    /* For transmit real level2 be used */
    if(CoME_bTxLvl2_C != FALSE)
    {
        /* MAX of nHold and nRamp, greater or equal to CoME_nENGStep2_C + offset
           and the step2 is enabled */
        if( (nMin >= nENGStep2) && (bEnableStep2) )
        {
            SrvB_SetBit(stIdlSpdInc, COME_TX_LVL2_BP);
        }
    }
    /* use transmit level1 for transmit level2 */
    else
    {
        /* if bit of level1 is set then only bit of level2 to be set */
        /* otherwise intial value will take care if bit reset */
        SrvB_PutBit(stIdlSpdInc, COME_TX_LVL2_BP, stIdlSpdInc);
    }

    /* Set the bit position 2 in case the sail mode is active*/
    if((CoME_stSailEna_C != FALSE) && ((nMin == nMinSail) && (nMin > 0)))
    {
        SrvB_SetBit(stIdlSpdInc, COME_TX_SAIL_BP);
    }

    else
    {
        /* Do Nothing */
    }

    /* status of the Low idle step demand */
    CoME_stIdlSpdInc = stIdlSpdInc;

 /*****************************************************************************************/
 /* end come_demcoord__5                                                               */
 /*****************************************************************************************/


    /* update static for using in next raster */
    nENGnewOld = nENGnew;
    bSailActvOld = Gbx_bSailActv;
    /* assigned to message CoME_nMin */
    	 
     CoME_nMin = nMin;
          
  /*********************************************/
	 
	 #if defined(COME_TRQRESV_END_BYP)
     COME_TRQRESV_END_BYP
     #endif

     #if defined(COME_TRQDESCOMP_END_BYP)
           COME_TRQDESCOMP_END_BYP
     #endif

     #if defined(COME_NMIN_END_BYP)
           COME_NMIN_END_BYP
     #endif
	 
#endif 

}
__PRAGMA_USE__CODE__coveh__NormalSpeed__END

     /*********************************************/	 
	 /* AVS Changes */
     /*********************************************/
	 
#if (TQCOORD_INHOUSE_SC == 0)	 

#if (ECU_GENR_SY >= 6)
	
	/*--- Define Function ------------------------------------------------------------------------------
	*     Name       CoME_GetAdj_Lvl1
	*-------------------------------------------------------------------------------------------------*/
	 

__PRAGMA_USE__CODE__coveh__NormalSpeed__START	
AVS_GetReturn_t CoME_GetAdj_Lvl1(AVS_BufMSB_t* myMSBdataBuffer, AVS_errorReason_t* myErrorReason )
	{
		AVS_GetReturn_t retVal;
	
		*myErrorReason = AVS_E_CONDITIONSNOTCORRECT;
	
		retVal = Avs_Get(AvsId_COME1_ADAP_VAL, myMSBdataBuffer);

		return(retVal);
	}
__PRAGMA_USE__CODE__coveh__NormalSpeed__END

	/*--- Define Function ------------------------------------------------------------------------------
	*     Name       CoME_GetAdj_Lvl2
	*-------------------------------------------------------------------------------------------------*/

__PRAGMA_USE__CODE__coveh__NormalSpeed__START	
AVS_GetReturn_t CoME_GetAdj_Lvl2(AVS_BufMSB_t* myMSBdataBuffer, AVS_errorReason_t* myErrorReason )
	{
		AVS_GetReturn_t retVal;
	
		*myErrorReason = AVS_E_CONDITIONSNOTCORRECT;
	
		retVal = Avs_Get(AvsId_COME2_ADAP_VAL, myMSBdataBuffer);
	
		return(retVal);
	}
__PRAGMA_USE__CODE__coveh__NormalSpeed__END
	
	/*--- Define Function ------------------------------------------------------------------------------
	*     Name       CoME_SetAdj_Lvl1
	*-------------------------------------------------------------------------------------------------*/
__PRAGMA_USE__CODE__coveh__NormalSpeed__START
AVS_SetReturn_t CoME_SetAdj_Lvl1(AVS_BufMSB_t* myMSBdataBuffer, AVS_errorReason_t* myErrorReason )
	{
		AVS_SetReturn_t retVal, retValSet;
		*myErrorReason = AVS_E_CONDITIONSNOTCORRECT;
	
		/* Read adjustment value from buffer */
		uint8   ct_u8;
		uint8	CnvByt[2];
		sint16 dAdjVal1 = 0;
		
		for (ct_u8 = 0;ct_u8 < 2;ct_u8++)
		{
			dAdjVal1 += (sint16) (myMSBdataBuffer[ct_u8] << (8*ct_u8));
		}

		/* Check adjustment value for limits */
		if (((sint16)dAdjVal1 >= CoME_nLvlMin_C) && (dAdjVal1 <= CoME_nLvlMax_C))
		{
			retVal = Avs_Set(AvsId_COME1_ADAP_VAL,myMSBdataBuffer);
	
		}
		else
		{
			dAdjVal1 = SrvB_RangeLimiter_S16(dAdjVal1, CoME_nLvlMin_C, CoME_nLvlMax_C);
		
			CnvByt[0] = (uint8)(dAdjVal1 & 0xff); 
			CnvByt[1] = (uint8)(dAdjVal1 >> 8);
		
			retValSet = Avs_Set(AvsId_COME1_ADAP_VAL, CnvByt);
			if(retValSet == AVS_SET_SUCCEEDED)
			{
				retVal = AVS_SET_ERROR;
			}
			else
			{
				retVal = retValSet;
			}
			
			*myErrorReason = AVS_E_REQUESTOUTOFRANGE;
		}
	
		return retVal;
	}
__PRAGMA_USE__CODE__coveh__NormalSpeed__END

	/*--- Define Function ------------------------------------------------------------------------------
	*     Name       CoME_SetAdj_Lvl2
	*-------------------------------------------------------------------------------------------------*/
__PRAGMA_USE__CODE__coveh__NormalSpeed__START
AVS_SetReturn_t CoME_SetAdj_Lvl2(AVS_BufMSB_t* myMSBdataBuffer, AVS_errorReason_t* myErrorReason )
	{
		AVS_SetReturn_t retVal, retValSet;
		*myErrorReason = AVS_E_CONDITIONSNOTCORRECT;
	
		uint8   ct_u8;
		uint8	CnvByt[2];
		sint16 dAdjVal2 = 0;

		for (ct_u8 = 0;ct_u8 < 2;ct_u8++)
		{
			dAdjVal2 += (sint16) (myMSBdataBuffer[ct_u8] << (8*ct_u8));
		}

		/* Check adjustment value for limits */
		if (((sint16)dAdjVal2 >= CoME_nLvlMin_C) && (dAdjVal2 <= CoME_nLvlMax_C))
		{
			retVal = Avs_Set(AvsId_COME2_ADAP_VAL,myMSBdataBuffer);       
		}
		else
		{
			dAdjVal2 = SrvB_RangeLimiter_S16(dAdjVal2, CoME_nLvlMin_C, CoME_nLvlMax_C);
		
			CnvByt[0] = (uint8)(dAdjVal2 & 0xff); 
			CnvByt[1] = (uint8)(dAdjVal2 >> 8);
		
			retValSet = Avs_Set(AvsId_COME2_ADAP_VAL,CnvByt);
			if(retValSet == AVS_SET_SUCCEEDED)
			{
				retVal = AVS_SET_ERROR;
			}
			else
			{
				retVal = retValSet;
			}
			
				*myErrorReason = AVS_E_REQUESTOUTOFRANGE;
			
			}
	
		return retVal;
	}
__PRAGMA_USE__CODE__coveh__NormalSpeed__END

#else

/*--- Define Function ------------------------------------------------------------------------------
*     Name       CoME_GetAdj_Lvl1
*-------------------------------------------------------------------------------------------------*/

__PRAGMA_USE__CODE__coveh__NormalSpeed__START
uint8 CoME_GetAdj_Lvl1(uint8 *ptrAdj)
{
    /* Return local level 1 offset value */
    uint8 ct_u8;
    sint16 trmVal_s16 = AVS_COME1_ADAP_VAL_S16;

    for (ct_u8 = 0; ct_u8 < 2;ct_u8++)
    {
        ptrAdj[ct_u8] = (uint8) (trmVal_s16 >> (8*ct_u8));
    }

    return AVS_GET_I_SUCCEEDED_E;
}
__PRAGMA_USE__CODE__coveh__NormalSpeed__END


/*--- Define Function ------------------------------------------------------------------------------
*     Name       CoME_GetAdj_Lvl2
*-------------------------------------------------------------------------------------------------*/
__PRAGMA_USE__CODE__coveh__NormalSpeed__START
uint8 CoME_GetAdj_Lvl2(uint8 *ptrAdj)
{
    /* Return local level 1 offset value */
    uint8 ct_u8;
    sint16 trmVal_s16 = AVS_COME2_ADAP_VAL_S16;

    for (ct_u8 = 0; ct_u8 < 2;ct_u8++)
    {
        ptrAdj[ct_u8] = (uint8) (trmVal_s16 >> (8*ct_u8));
    }
    return AVS_GET_I_SUCCEEDED_E;
}
__PRAGMA_USE__CODE__coveh__NormalSpeed__END

/*--- Define Function ------------------------------------------------------------------------------
*     Name       CoME_SetAdj_Lvl1
*-------------------------------------------------------------------------------------------------*/
__PRAGMA_USE__CODE__coveh__NormalSpeed__START
uint8 CoME_SetAdj_Lvl1(uint8 *ptrAdj)
{
    sint16 dAdjVal1 = 0;
    uint8 retVal;

    /* Read adjustment value from buffer */
    uint8   ct_u8;

    for (ct_u8 = 0;ct_u8 < 2;ct_u8++)
    {
        dAdjVal1 +=  (ptrAdj[ct_u8] << (8*ct_u8));
    }

    /* Initialize return value */
    retVal = 0;

    /* Check adjustment value for limits */
    if ((dAdjVal1 >= CoME_nLvlMin_C) && (dAdjVal1 <= CoME_nLvlMax_C))
    {
        AVS_COME1_ADAP_VAL_S16 = dAdjVal1;
        retVal = AVS_SET_I_SUCCEEDED_E;  /* external value within limits */
    }
    else
    {
        AVS_COME1_ADAP_VAL_S16 = (sint16)SrvB_RangeLimiter_S16(dAdjVal1, CoME_nLvlMin_C, CoME_nLvlMax_C);
        /* external value not within specified window      */
        retVal = AVS_SET_E_OUTOFRANGE_E;
    }

    return retVal;
}
__PRAGMA_USE__CODE__coveh__NormalSpeed__END

/*--- Define Function ------------------------------------------------------------------------------
*     Name       CoME_SetAdj_Lvl2
*-------------------------------------------------------------------------------------------------*/
__PRAGMA_USE__CODE__coveh__NormalSpeed__START
uint8 CoME_SetAdj_Lvl2(uint8 *ptrAdj)
{
    sint16 dAdjVal2 = 0;
    uint8 retVal;

    /* Read adjustment value from buffer */
    uint8   ct_u8;

    for (ct_u8 = 0;ct_u8 < 2;ct_u8++)
    {
        dAdjVal2 += (ptrAdj[ct_u8] << (8*ct_u8));
    }

    retVal = 0;

    /* Check adjustment value for limits */
    if ((dAdjVal2 >= CoME_nLvlMin_C) && (dAdjVal2 <= CoME_nLvlMax_C))
    {
        AVS_COME2_ADAP_VAL_S16 = dAdjVal2;
        retVal = AVS_SET_I_SUCCEEDED_E;  /* external value within limits */
    }
    else
    {
        AVS_COME2_ADAP_VAL_S16 = SrvB_RangeLimiter_S16(dAdjVal2, CoME_nLvlMin_C, CoME_nLvlMax_C);
        /* external value not within specified window      */
        retVal = AVS_SET_E_OUTOFRANGE_E;
    }
    return retVal;
}
__PRAGMA_USE__CODE__coveh__NormalSpeed__END

#endif
#endif
