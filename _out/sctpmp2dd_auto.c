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

#include "delib_stdactrddlib_inf.h"
#include "sctpmp2_msg.h"
#include "sctpmp2_auto.h"
#include "sctpmp2dd_auto.h"

#include "sctpmp2_delib_stdactrdd_dat.h"
#if(DELIB_TWINFLOW == DELIB_TWINFLOWB2)
#include "sctpmp2_delib_stdactrddb1_dat.h"
#endif //#if(DELIB_TWINFLOW == DELIB_TWINFLOWB1)
#include "delib_stdactrdd.h"
#include "delib_stdactrlib.h"
#include "delib_stdactrddlib.h"

/**************************************************************************************************/
/*                                                                                                */
/*    Static variables                                                                            */
/*                                                                                                */
/**************************************************************************************************/

ActrElec_DDStat SCtPmp2_DDstat;
#if(STDACTRDITHER_FEAT)
static DELib_Dither_Stat_Struct SCtPmp2_Dither_Stat;
#endif

void SCtPmp2_StdActrDd_Proc(void)
{
    /**************************************************************************************************/
    /*                                                                                                */
    /*    Locals declaration                                                                          */
    /*                                                                                                */
    /**************************************************************************************************/

    ActrElec_DDMsg DDMsg;

    DELib_StdActrDD_mp StdActrmp;

#if(STDACTRDITHER_FEAT)
    DELib_Dither_Struct Dither_Local;
#endif
    /******************************************************************************************************/
#if(DELIB_TWINFLOW == DELIB_TWINFLOWB2)
    if ((HESrv_swtScndFlwActv_C != FALSE) || (HESRV_ENASCNDFLW_SY != 0))
#endif
    { //for master slave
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
                DDMsg.stPs = &SCtPmp2_stPs;
                DDMsg.rpsMax = &SCtPmp2_rMax;
                DDMsg.rpsMin = &SCtPmp2_rMin;
                DDMsg.rPs = &SCtPmp2_rPs;
                DDMsg.stMon = SCtPmp2_stMon;
                DDMsg.rCnv_MAP = SCtPmp2_rCnv_MAP;
				DDMsg.EnvP_p_loc = EnvP_p;
                DDMsg.BattU_facCor_loc = BattU_facCor;
				DDMsg.o_dtycyc_s_Ats = SCtPmp2_DTYCYC_O_S_ATS;
                /*DDMsg.rDesVal = SCtPmp2_rDesVal;*/
				DDMsg.rActr = SCtPmp2_rActr;
#if(DIGOUTCAL_FEAT == 1)
                DDMsg.sigdig_O_D = SCtPmp2_O_D;
#endif
#if (DIAFADEOUT_FEAT == 1)
                DDMsg.diafadeoutcal = &SCtPmp2_StdDiaCal;
#endif
                DDMsg.DevLib_stPwrStgEnaCond_loc = DevLib_stPwrStgEnaCond;
#if(PWMOUTCAL_FEAT || HBROUTCAL_FEAT)
                DDMsg.pwmout = &SCtPmp2_PwmOut;
#endif
#if(PWMOUTCAL_FEAT)
                DDMsg.sig_O_P = SCtPmp2_O_P;
                DDMsg.HldLmt = &SCtPmp2_HldCurLmt;
                DDMsg.HldLmtCal = &SCtPmp2_HldCal;
                DDMsg.frqPs_CUR = SCtPmp2_frqPs_CUR;
                DDMsg.pwm = &SCtPmp2_Pwm;
				DDMsg.Epm_nEng_loc = Epm_nEng;
				#if(EXTFRQDMD_FEAT)
                DDMsg.fActr = SCtPmp2_fActr;
				#endif
				DDMsg.stMonCo = SCtPmp2_stMonCo;
				#if(ECU_GENR_SY == 6)
                DDMsg.swtDutyCycInv_C = SCtPmp2_swtDutyCycInv_C;
                #endif
#endif
#if(HBROUTCAL_FEAT)
                DDMsg.StdHbrCal = &SCtPmp2_StdHbrCal;
                DDMsg.sig_O_HBR = SCtPmp2_O_HBR;
#endif
                DDMsg.stMonDD = &SCtPmp2_stMonDD;

                DDMsg.BattU_facCor_loc = BattU_facCor;
#if(STDACTRDITHER_FEAT)
                DDMsg.Dither_ptr = &Dither_Local;
                SCtPmp2_DDstat.Dither_Stat_ptr = &SCtPmp2_Dither_Stat;
                DDMsg.tDitherAmp_C = SCtPmp2_tDitherAmp_C;
                DDMsg.rDitherAmp_MAP = SCtPmp2_rDitherAmp_MAP;
#endif

                /**********************************************************************************************/
                /****************************** ASCET BYPASS for StdActr  *************************************/
                /**********************************************************************************************/
                /* If ASCET Bypass is active, the macro PRFXX(SCTPMP2, BXX1PAR(_END_BYP)) replaces the variables  */
                /* CoMsg.rPsByp and CoMsg.rDesValByp with the value received from ASCET Bypass      */
                DDMsg.rPsByp = 0x7fff;
#if(BYPASS_SY == 1)
                SCTPMP2_RPS_BYP
#endif
                /* End of ASCET BYPASS for StdActr              */

                //Library function for DD layer
                DELib_StdActrDD(&DDMsg, &SCtPmp2_StdCal, SCtPmp2_swtConfC, &SCtPmp2_DDstat, &StdActrmp, DT);

                //Dio output signal given
#if (DIGOUTCAL_FEAT == 1)
                if ( SrvB_GetBit(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
                {
                    if(SrvB_GetBit(SCtPmp2_stMon,DELIB_STDACTR_STMON_PWRSTGACTV_BP))
                    {
                        /* set the output signal to the desired status */
                        /*MISRA RULE 10.1 VIOLATION: Dio_set macro expansion problem*/
                        Dio_Set(SCtPmp2_O_D,*(DDMsg.stPs));
                    }
                }
#endif

#if (PWMOUTCAL_FEAT == 1)
                SCtPmp2_rPsDiaLim_mp = StdActrmp.rPsDiaLim_mp;
                SCtPmp2_tEngDaFrqPs_mp = StdActrmp.tEngDaFrqPs_mp;
                SCtPmp2_tiPeriod_mp = StdActrmp.tiPeriod_mp;
				#if(ECU_GENR_SY == 6)
		        SCtPmp2_rPsInv_mp = StdActrmp.rPsInv_mp;
                #endif
#endif

            }/*MSLOC*/

        } //Swtconf31_End
    } //for masterslave
} //Proc_End

/************************************************************************************************************/
// Ini Function for DD.
/*************************************************************************************************************/

void SCtPmp2_DD_Ini(void)
{
    /**************************************************************************/
    //Message Initilizations
    /**************************************************************************/
    SCtPmp2_stPs = FALSE;
#if(PWMOUTCAL_FEAT)
    SCtPmp2_rMax = SCtPmp2_PwmOut.rMax_C;
    SCtPmp2_rMin = SCtPmp2_PwmOut.rMin_C;
#endif
#if(DIGOUTCAL_FEAT)
    SCtPmp2_rMax = DTY_CYC_MAX;
    SCtPmp2_rMin = DTY_CYC_MIN;
#endif
    SCtPmp2_rPs = DTY_CYC_ZERO;
    SCtPmp2_stMonDD = 0;

    /**************************************************************************/
    //Static Variable Initilizations
    /**************************************************************************/

    // swtConfC Init
    SCtPmp2_DDstat.stHys = 0;
    SCtPmp2_DDstat.rActrOld = PRC_ZERO;
	
#if(STDACTRDITHER_FEAT)
    SrvX_RampInitState((&SCtPmp2_Dither_Stat.RampState), 0L);
#endif

    //HldCur Rst function call is needed

    /***********************************************************************************/
    //Ini Calculations
    /************************************************************************************/
#if(PWMOUTCAL_FEAT)
    DELIB_HLDCURLIMIT_IMPL_HldCurLimit_Ini(&SCtPmp2_HldCurLmt);
#endif

#if (HBROUTCAL_FEAT == 1)
    if (SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGHBR_BP))
    {
			SCtPmp2_numSigID_mp = SCtPmp2_O_HBR;
	}
#endif

#if (PWMOUTCAL_FEAT == 1)
    if (SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
    {
            SCtPmp2_numSigID_mp = SCtPmp2_O_P;
	}			
#endif

#if (DIGOUTCAL_FEAT == 1)
    if (SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
    {
            SCtPmp2_numSigID_mp = SCtPmp2_O_D;
	}			
#endif

} //Ini_End
