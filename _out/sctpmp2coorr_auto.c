/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 ***************************************************************************************************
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
 ***************************************************************************************************
 </RBHead>*/

#include "sctpmp2_auto.h"
#if(COORDISBL_FEAT == 0)

#include "delib_stdactrcoorrlib_inf.h"
#include "sctpmp2_msg.h"
#include "sctpmp2_auto.h"
#include "sctpmp2coorr_auto.h"
#include "delib_stdactr_auto.h"
#include "delib_stdactr_dat.h"
#include "sctpmp2_delib_stdactrcoorr_dat.h"
#if (DELIB_TWINFLOW == DELIB_TWINFLOWB2)/*B2 includes B1 also, due to calibration definitions in B1*/
#include "sctpmp2_delib_stdactrcoorrB1_dat.h"
#endif

#include "delib_stdactrcoorr.h"
#include "delib_stdactrlib.h"
#include "delib_stdactrcoorrlib.h"


/**************************************************************************************************/
/*                                                                                                */
/*    Static variables                                                                            */
/*                                                                                                */
/**************************************************************************************************/

ActrElec_CoStat SCtPmp2_Costat;

void SCtPmp2_StdActrCoorr_Proc(void)
{
    /**************************************************************************************************/
    /*                                                                                                */
    /*    Locals declaration                                                                          */
    /*                                                                                                */
    /**************************************************************************************************/

    ActrElec_CoMsg CoMsg;

    /******************************************************************************************************/
#if(DELIB_TWINFLOW == DELIB_TWINFLOWB2)
    if ((HESrv_swtScndFlwActv_C != FALSE) || (HESRV_ENASCNDFLW_SY != 0))
#endif
    {/*For master slave*/

        if (SrvB_GetBit(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_ENABLE_31))
        {

            /* Position sensor connected to this ECU */
#if (((PWMOUTCAL_FEAT == 1) || (HBROUTCAL_FEAT == 1)) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE))

            if ((HESrv_stMSid == SCtPmp2_O_P_MSLOC)||
                    (SCtPmp2_O_P_MSLOC == HESRV_LOCAL))

#endif

            /* Position sensor connected to this ECU */
#if ((DIGOUTCAL_FEAT == 1) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE))
            if ((HESrv_stMSid == SCtPmp2_O_D_MSLOC) ||
                    (SCtPmp2_O_D_MSLOC == HESRV_LOCAL))

#endif
            {/*MSLOC*/

                CoMsg.o_s_Ats = SCtPmp2_O_S_ATS;
				
                CoMsg.rDesVal = &SCtPmp2_rDesVal;

		
                CoMsg.rPs = SCtPmp2_rPs;
                CoMsg.stMon = SCtPmp2_stMon;
                CoMsg.stMonCo = &SCtPmp2_stMonCo;
                CoMsg.FidOff = FId_SCtPmp2Off;
                CoMsg.DevLib_stPwrStgEnaCond_loc = DevLib_stPwrStgEnaCond;
                CoMsg.MinRncal = &SCtPmp2_MinRunCal;
                CoMsg.MinRn = &SCtPmp2_MinRun;
                CoMsg.FidPwrStgReEnaDis = FId_SCtPmp2PwrStgReEnaDis;
                CoMsg.rDesActr_CUR = SCtPmp2_rDesActr_CUR;
				CoMsg.stFirstEngStrt = &SCtPmp2_stFirstEngStrt;
				CoMsg.VehV_v_loc     = VehV_v;

				CoMsg.FidRls = FId_SCtPmp2Rls;
				CoMsg.RlsFunCal = &SCtPmp2_RlsFunCal;
				CoMsg.stRlsActv = &SCtPmp2_stRlsActv;
				CoMsg.rRls = &SCtPmp2_rRls;
				#if ((DELIB_STDACTR_ASWTYPTWINFLWSTD_FEAT) == HESRV_TWFLW)
                CoMsg.r = SCtPmp2_r;
                CoMsg.stDesVal = &SCtPmp2_stDesVal;
				#elif ((DELIB_STDACTR_ASWTYPTWINFLWSTD_FEAT) == HESRV_SNGLFLW)
                CoMsg.r = SCtPmp2_r;
                CoMsg.stDesVal = &SCtPmp2_stDesVal;
				#endif
				#if(DIAFADEOUT_FEAT == 1)
                CoMsg.stOLActv = SCtPmp2_stOLActv;
				#endif
				CoMsg.CoEng_st_loc = CoEng_st;
				CoMsg.CoEng_stOld_loc = CoEng_stOld;
				CoMsg.stCoEng = &SCtPmp2_stCoEng;
				#if(PWMOUTCAL_FEAT)
				#if(STDACTRCLDSTRT_FEAT)
				CoMsg.tiDlyActrDeactvn_MAP = SCtPmp2_tiDlyActrDeactvn_MAP;
				CoMsg.StdReFrzCal = &SCtPmp2_StdReFrzCal;
				#endif
				#endif
				
                /**********************************************************************************************/
                /****************************** ASCET BYPASS for StdActr  *************************************/
                /**********************************************************************************************/
                /* If ASCET Bypass is active, the macro PRFXX(SCTPMP2, BXX1PAR(_END_BYP)) replaces the variables  */
                /* CoMsg.rPsByp and CoMsg.rDesValByp with the value received from ASCET Bypass      */
                CoMsg.rDesValByp = 0x7fff;
#if(BYPASS_SY == 1)
                SCTPMP2_END_BYP
#endif
                /* End of ASCET BYPASS for StdActr              */

                /*Library function for Co ordinator*/

                DELib_StdActrCo(&CoMsg, &SCtPmp2_Costat, SCtPmp2_swtConfC, &SCtPmp2_StdCal, DT);
				
				#if(PWMOUTCAL_FEAT)
				#if(STDACTRCLDSTRT_FEAT)
				SCtPmp2_TDlyActrDeactvnXAxis_mp = CoMsg.TDlyActrDeactvnXAxis_mp;
				SCtPmp2_TDlyActrDeactvnYAxis_mp = CoMsg.TDlyActrDeactvnYAxis_mp;
				#endif
				#endif
            }/*MSLOC*/
        }/* Swtconf_C*/
    }/*for master slave*/
}/*Proc End*/

/************************************************************************************************************/
/* Ini Function for Co_ordinator.*/
/*************************************************************************************************************/

void SCtPmp2_CO_Ini(void)
{
    /**************************************************************************/
    /*Message Initilizations*/
    /**************************************************************************/

#if ((DELIB_STDACTR_ASWTYPTWINFLWSTD_FEAT) == HESRV_TWFLW)

    SCtPmp2_stDesVal = FALSE;
#elif ((DELIB_STDACTR_ASWTYPTWINFLWSTD_FEAT) == HESRV_SNGLFLW)

    SCtPmp2_stDesVal = FALSE;
#endif

    SCtPmp2_rDesVal = 0;
    SCtPmp2_stMonCo = 0;
	SCtPmp2_stRlsActv = 0;
	SCtPmp2_rRls = PRC_ZERO;
	SCtPmp2_stCoEng = 0;

    /**************************************************************************/
    /*Static Variable Initilizations*/
    /**************************************************************************/
    SCtPmp2_Costat.stHysDesVal = 0;
    SCtPmp2_Costat.stMoCSOPOld = 0;
    SCtPmp2_Costat.stFidOld_stc = 0;
	
    SCtPmp2_Costat.numRlsTryAbsDrvCyc = 0;
	SCtPmp2_Costat.stRlsActvTrnOffDly = 0;
	SCtPmp2_Costat.stRlsActvEdgRsngOld = 0;
	SCtPmp2_Costat.stRlsActvEdgFlngOld = 0;
	SCtPmp2_Costat.rDesValSlwRespState = 0;
	SCtPmp2_Costat.tmrRlsActvRsng = MAXSINT32;
	SCtPmp2_Costat.tmrRlsActvFlng = MAXSINT32;
    DELIB_MINRUN_IMPL_MinRunIni(&SCtPmp2_MinRun);
	#if(PWMOUTCAL_FEAT)
	SCtPmp2_Costat.tiActvnDly   = 0;
	SCtPmp2_Costat.stActvnTmpTrnOnDlyOld = FALSE;
	#if(STDACTRCLDSTRT_FEAT)
	SCtPmp2_Costat.tiDeactvnDly = 0;
	SCtPmp2_Costat.stDeactvnTmpTrnOffDlyOld = TRUE;
	#endif
	#endif

}/*Ini_End*/
#endif

