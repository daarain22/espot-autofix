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

#if(VDDISBL_FEAT == 0)
 
#include "common.h"
#include "ats.h"
#include "stdactr.h"
#include "sctpmp2_msg.h"

#include "sctpmp2Vd_auto.h"
#include "delib_stdactr_auto.h"
#include "delib_stdactr_dat.h"
#include "sctpmp2_delib_StdActrVd_dat.h"
#if(DELIB_TWINFLOW == DELIB_TWINFLOWB2)
#include "sctpmp2_delib_StdActrVdb1_dat.h"
#endif //DELIB_TWINFLOW == DELIB_TWINFLOWB1
#include "delib_stdactrvd.h"
#include "delib_stdactrlib_inf.h"
#include "delib_stdactrlib.h"
/**************************************************************************************************/
/*                                                                                                */
/*    Static variables                                                                            */
/*                                                                                                */
/**************************************************************************************************/


/**************************************************************************************************/
//Proc Call
/**************************************************************************************************/


void SCtPmp2_StdActrVd_Proc(void)
{

#if(DELIB_TWINFLOW == DELIB_TWINFLOWB2)
    if ((HESrv_swtScndFlwActv_C != FALSE) || (HESRV_ENASCNDFLW_SY != 0))
#endif
    {/*For master slave*/
		if (SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_ENABLE_31))
		{
		SCtPmp2_rActr = SCtPmp2_rDesVal;
		}
	}/*For master slave*/
} /*Proc End*/

void SCtPmp2_StdActrVd_Proc_Ini(void)
{
		if (SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_ENABLE_31))
		{
		SCtPmp2_rActr = 0;
		}
} //Proc ini  End

#endif /*VDDISBL_FEAT*/
