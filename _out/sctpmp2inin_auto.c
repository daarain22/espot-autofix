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

#include "common.h"
#include "ats.h"
#include "stdactr.h"
#include "sctpmp2_msg.h"
#include "sctpmp2_auto.h"
#include "sctpmp2Inin_auto.h"
#include "delib_stdactr_auto.h"
#include "delib_stdactr_dat.h"
#include "sctpmp2_delib_StdActrInin_dat.h"
#if(DELIB_TWINFLOW == DELIB_TWINFLOWB2)
#include "sctpmp2_delib_StdActrIninb1_dat.h"
#endif //DELIB_TWINFLOW == DELIB_TWINFLOWB1
#include "delib_stdactrlib_inf.h"
#include "delib_stdactrlib.h"

/**************************************************************************************************/
/*                                                                                                */
/*    Static variables                                                                            */
/*                                                                                                */
/**************************************************************************************************/

extern void SCtPmp2_DD_Ini(void);
#if(COORDISBL_FEAT == 0)	
extern void SCtPmp2_CO_Ini(void);
#endif
extern void SCtPmp2_DDSens_Ini(void);
extern void SCtPmp2_VDMon_Ini(void);
#if(VDDISBL_FEAT == 0)
extern void SCtPmp2_StdActrVd_Proc_Ini(void);
#endif
/**************************************************************************************************/
//Proc Call
/**************************************************************************************************/

void SCtPmp2_StdActrInin_Proc_Ini(void)
{
#if(DELIB_TWINFLOW == DELIB_TWINFLOWB2)
    if ((HESrv_swtScndFlwActv_C != FALSE) || (HESRV_ENASCNDFLW_SY != 0))
#endif
    {/*For master slave*/

        {/*MSLOC*/
            SCtPmp2_swtConfC = SCtPmp2_swtConf_C;
			SCtPmp2_swtConf2C = SCtPmp2_swtConf2_C;
#if (DIGOUTCAL_FEAT == 0)
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP);
#endif
#if (PWMOUTCAL_FEAT== 0)
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP);
#endif
#if (DIAGCURRENA_FEAT== 0)
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_DIAGCURR_BP);
#endif
#if (HBROUTCAL_FEAT== 0)
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGHBR_BP);
#endif
#if (DIAFADEOUT_FEAT == 0)
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP);
#endif

#if (DIGINSENS1EXT_FEAT == 0)
            SrvB_ClrBitU32(&SCtPmp2_swtConf2C, DELIB_STDACTR_SWTCONF2_DIGINSENS1EXT_BP);
            
#endif
#if (DIGINSENS2EXT_FEAT == 0)
            SrvB_ClrBitU32(&SCtPmp2_swtConf2C, DELIB_STDACTR_SWTCONF2_DIGINSENS2EXT_BP);
          
#endif
#if( (DIGINSENS1EXT_FEAT == 0) && (DIGINCAL_FEAT == 0) )
			SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_ENDSTOPSENS_BP);
#endif
#if( (DIGINSENS2EXT_FEAT == 0) && (DIGINCAL2_FEAT == 0) )
			SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_ENDSTOPSENS2_BP);
#endif
#if ((DIGINCAL_FEAT == 0) || (DIGINSENS1EXT_FEAT == 1) )
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_DIGINCAL_BP);
            
#endif
#if (DIGINCAL2_FEAT == 0)
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_DIGINCAL2_BP);
         
#endif
#if (CODAVL_FEAT == 0)
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_FULLDEACTV_BP);
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_OLDEACTV_BP);
#endif
#if (CODAVL_FEAT == 0 && STDACTRPNP_FEAT == 1)
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PNPACTV_BP);
#endif
#if (CODAVL_FEAT == 1 && STDACTRPNP_FEAT == 1)
if(SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PNPACTV_BP)==1 && SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_FULLDEACTV_BP)==0 && SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_OLDEACTV_BP)==0)
    {
	SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PNPACTV_BP);
	}
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT == 0)
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_DIAGGRDKEY_BP);
#endif
#if (STDACTRPNP_FEAT == 0)
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PNPACTV_BP);
#endif
#if (SWSHARING_FEAT == 0)
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_SWSHARING_BP);
#endif
#if ((PLAUSIBILITY_FEAT == 0) || ((DIGINCAL_FEAT == 0 && DIGINCAL2_FEAT == 0) && (DIGINSENS1EXT_FEAT == 0 && DIGINSENS2EXT_FEAT == 0 )))
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PLAUSIBILITY_BP);
#endif
#if(STDACTRDITHER_FEAT == 0)
			SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_DITHER_BP);
#endif
#if(OBD_RHUSTD_FEAT == 0)
			SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_OBDRHUSTD_BP);
#endif
#if (STDACTRCLDSTRT_FEAT == 0)    
            SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_CLDSTRT_BP);
#endif

  #if(COORDISBL_FEAT == 1)	
              SrvB_SetBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_COORDISBL_BP);
  #else
              SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_COORDISBL_BP);
  #endif
  #if(VDDISBL_FEAT == 1)
              SrvB_SetBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_VDDISBL_BP);
  #else
              SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_VDDISBL_BP);
  #endif
  #if(!((DELIB_STDACTR_MSERRCOM_FEAT == 1) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE)))
              SrvB_ClrBitU32(&SCtPmp2_swtConfC, DELIB_STDACTR_MSERRCOM_BP);
  #endif
  

            if (SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_ENABLE_31)
                    && ((SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP)
                            || SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP)
                            || SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGHBR_BP))))
            {
            #if(COORDISBL_FEAT == 0)	     
                ATS_UpdEnaCond(1, SCtPmp2_O_S_ATS);
			#endif
			ATS_UpdEnaCond(1, SCtPmp2_DTYCYC_O_S_ATS);
            }
            else
            {
			#if(COORDISBL_FEAT == 0)	
                ATS_UpdEnaCond(0, SCtPmp2_O_S_ATS);
			#endif
			ATS_UpdEnaCond(0, SCtPmp2_DTYCYC_O_S_ATS);
            }
            SCtPmp2_DD_Ini();
			#if(VDDISBL_FEAT == 0)
            SCtPmp2_StdActrVd_Proc_Ini();
			#endif
			#if(COORDISBL_FEAT == 0)	
            SCtPmp2_CO_Ini();
			#endif
            SCtPmp2_DDSens_Ini();
            SCtPmp2_VDMon_Ini();
        }/*MSLOC*/
    }/*For MasterSlave*/
	DELib_num_mp = DELIB_VERSION;
	DELib_numVar_mp = DELIB_VARIANT;
} //Proc End

