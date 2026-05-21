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

#include "delib_stdactrsnsrddlib_inf.h"
#include "sctpmp2_msg.h"
#include "sctpmp2_auto.h"
#include "sctpmp2snsrdd_auto.h"
#include "sctpmp2_delib_stdactrsnsrdd_dat.h"
#if(DELIB_TWINFLOW == DELIB_TWINFLOWB2)
#include "sctpmp2_delib_stdactrsnsrddb1_dat.h"
#endif //DELIB_TWINFLOW == DELIB_TWINFLOWB1
#include "de_conf.h"
#include "delib_stdactrsnsrdd.h"
#include "delib_stdactrlib.h"
#include "delib_stdactrsnsrddlib.h"

/**************************************************************************************************/
/*                                                                                                */
/*    Static variables                                                                            */
/*                                                                                                */
/**************************************************************************************************/

ActrElec_DDSensStat SCtPmp2_DDSensStat;

#if(DIGINCAL_FEAT == 1)
DELib_DigIn_stat SCtPmp2_stDebSens;
#endif //digincalfeat
#if(DIGINCAL2_FEAT == 1)
DELib_DigIn_stat SCtPmp2_stDebSens2;
#endif //digincal2feat
/*****************************************************************************************************/

void SCtPmp2_StdActrSnsrDd_Proc(void)
{
    /**************************************************************************************************/
    /*                                                                                                */
    /*    Locals declaration                                                                          */
    /*                                                                                                */
    /**************************************************************************************************/

    ActrElec_DDSens DDSens;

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
                DDSens.stMonSens = &SCtPmp2_stMonDDSens;
#if(VDDISBL_FEAT == 0)				
                DDSens.rDesVal = SCtPmp2_rDesVal;
#else
                DDSens.rDesVal = 0;
#endif				
                DDSens.stMon = SCtPmp2_stMon;
                DDSens.rAct = &SCtPmp2_rAct;
                DDSens.ratActLinCur = SCtPmp2_ratActLin_CUR;
#if (DIGINCAL_FEAT == 1)
                DDSens.stRaw = Dio_Get(SCtPmp2_I_D);
                DDSens.DigInCal = &SCtPmp2_DigInCal;
                SCtPmp2_DDSensStat.stDebSens = &SCtPmp2_stDebSens;	      	
#endif //Diginfeat

                DDSens.stActmsg = SCtPmp2_stAct;			
				
				#if (((DELIB_STDACTR_ASWTYPTWINFLWSTD_FEAT) == HESRV_TWFLW) && (COORDISBL_FEAT == 0))    
	DDSens.stDesValmsg = SCtPmp2_stDesVal;
#elif (((DELIB_STDACTR_ASWTYPTWINFLWSTD_FEAT) == HESRV_SNGLFLW) &&(COORDISBL_FEAT == 0))
    DDSens.stDesValmsg = SCtPmp2_stDesVal;   
#else
  DDSens.stDesValmsg = 0;
#endif		
				

#if (DIGINCAL2_FEAT == 1)
                DDSens.stRaw2 = Dio_Get(SCtPmp2_I2_D);
                DDSens.DigInCal2 = &SCtPmp2_DigInCal2;
                SCtPmp2_DDSensStat.stDebSens2 = &SCtPmp2_stDebSens2;
		DDSens.stAct2msg = &SCtPmp2_stAct2;                                                                                                                                
#endif //Diginfeat

#if(DIGINSENS1EXT_FEAT == 1)
				DDSens.stAct1 = SCtPmp2_stAct;
#endif

#if(DIGINSENS2EXT_FEAT == 1)
				DDSens.stAct2 = SCtPmp21_stAct;
#endif
#if (TWINFLOW_FEAT == 0)
                DDSens.ratActPosnmsg = &SCtPmp2_ratActPosnB1;
#else
                DDSens.ratActPosnmsg = &SCtPmp2_ratActPosn;
#endif //twinflowfeat
#if(PLAUSIBILITY_FEAT == 1)
                DDSens.stPlaus = SCtPmp2_stPlaus;
#endif // Plausibility
#if(DELIB_RQONE00446098_SC == 1 &&  DELIB_STDACTR_DGKCAL_FEAT >= 1)
                DDSens.FidQlySensFrzn = FId_SCtPmp2QlySensFrzn;
                DDSens.FidQlySensInvld = FId_SCtPmp2QlySensRplVal;
                DDSens.stSensDSQ = &SCtPmp2_stSensDSQ;
                DDSens.rSens = &SCtPmp2_rSens;
                DDSens.TransStage = &SCtPmp2_StdActrTransStg;
                DDSens.RmpSlp = &SCtPmp2_StdActrRmpSlp;
#endif
                //Library function for DDSens Read

                DELib_StdActrDDSens(&DDSens, &SCtPmp2_DDSensStat, SCtPmp2_swtConfC, SCtPmp2_swtConf2C, &SCtPmp2_StdCal, DT);
#if(DIGINSENS1EXT_FEAT == 0)	
/* This is implemented this way so that when FEAT == 1 and swtconf_c == 0, SW trap can be avoided */	
SCtPmp2_stAct = DDSens.stActmsg;
#endif				
            }/*MSLOC*/
        } //Swtconf_C
    }/*For MasterSlave*/
} //Proc

void SCtPmp2_DDSens_Ini(void)
{

    /**************************************************************************/
    //Message Initilizations
    /**************************************************************************/
    SCtPmp2_stMonDDSens = 0;

#if(SWSHARING_FEAT == 0)
    SCtPmp2_rAct = PRC_ZERO;
#endif
#if(DELIB_RQONE00446098_SC == 1 && DELIB_STDACTR_DGKCAL_FEAT >= 1)
    SCtPmp2_DDSensStat.TransStageState.OldVal = 0;
    SCtPmp2_DDSensStat.TransStageState.StateVal = 0;
    SCtPmp2_rSens = PRC_ZERO;
#endif
#if (TWINFLOW_FEAT == 0)
    SCtPmp2_ratActPosnB1 = PRC_ZERO;
#else
    SCtPmp2_ratActPosn = PRC_ZERO;
#endif //twinflowfeat
#if(DIGINCAL_FEAT == 1)
    SCtPmp2_stAct = 0;
#endif // DIGINCAL_FEAT
#if(DIGINCAL2_FEAT == 1)
    SCtPmp2_stAct2 = 0;
#endif // DIGINCAL2_FEAT
    /**************************************************************************/
    //Static Variable Initilizations
    /**************************************************************************/

#if(DIGINCAL_FEAT == 1)
    SCtPmp2_stDebSens.stDebDigIn.XOld = FALSE;
    SCtPmp2_stDebSens.stDebDigIn.Timer = 0;
#endif

#if(DIGINCAL2_FEAT == 1)
    SCtPmp2_stDebSens2.stDebDigIn.XOld = FALSE;
    SCtPmp2_stDebSens2.stDebDigIn.Timer = 0;
#endif

} //Ini_End
