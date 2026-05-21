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


#define     DMDLUA_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include    "dsm.h"
#include    "syc.h"
#include    "misfdet.h"
#include   <dmdlua.d>
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */

/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

#ifndef BUEK_SY
  #error >>>> 'BUEK_SY' not defined
#endif

#ifndef SY_DMDBTGT
  #error >>>> 'SY_DMDBTGT' undefined!
#endif

#ifndef SY_FANT
  #error >>>> 'SY_FANT' not defined
#endif

#ifndef SY_HMB
  #error >>>> 'SY_HMB' not defined
#endif

#ifndef SY_LUARMN
  #error >>>> 'SY_LUARMN' not defined
#endif

#ifndef MISFDET_REDFCT_SC
  #error >>>> 'MISFDET_REDFCT_SC' undefined!
#endif

#ifndef SY_SCH
  #error >>>> 'SY_SCH' not defined
#endif

#ifndef ECUNUM_SY
  #error >>>> 'ECUNUM_SY' not defined
#endif

#ifndef SY_VS
  #error >>>> 'SY_VS' not defined
#endif

#if(SY_VS == 1)
    #ifndef SY_VSDMD
      #error >>>> 'SY_VSDMD' not defined
    #endif
#endif

#ifndef MISFDET_NUMCYLMAX_SC
  #error >>>> 'MISFDET_NUMCYLMAX_SC' not defined
#endif

#if (NUMCYLCAL_SY == 0)
    #define _TSKDELAY_ TSKDELAY_SY+SY_DMDADAP
#endif
#if (NUMCYLCAL_SY == 1)
    #define _TSKDELAY_ tskdelay+SY_DMDADAP
#endif


/* Define-Constants                                                     */
/* ================                                                     */
#define FAKT_ONE            32768       /* = 1.0   16 Bit   0 ... < 2   */


/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/

void dmdlua_ini(void);
void dmdlua_syn(void);
void dmdlua_20ms(void);

/*=====================================================================*/

#define START_SECTION_Task_rini
#include "pragma.h"
void dmdlua_ini(void)
{
}
#define STOP_SECTION_Task_rini
#include "pragma.h"

/*=====================================================================*/

#define START_SECTION_Task_r20ms
#include "pragma.h"
void dmdlua_20ms(void)
{
	if (SyC_stSub == SYC_DRIVE)
	{
#if (MISFDET_VAR_SY == 11)
    bool temp_bool;
	temp_bool = FALSE;
#endif
	    if (!GET_B_mdstop)
	    {
	        if (GET_B_ll && (VehV_v == 0) && DSM_GetDscPermission(FId_MisfDetVehSpdDiag))
	        {
#if (SY_DMDBTGT > 0)
                fluarb_w = (PT_stTraType == TRA_DCT) ? KL_LUARMIDCT : ((PT_stTraType == TRA_MT) ? KL_LUARMIMT : KL_LUARMIAT);
#else
    	        fluarb_w = KL_LUARMI;
#endif
        	}
	        else
    	    {
#if (SY_SCH==1)
        	    if (GET_CoEOM_flgStrat)
            	{
	                fluarb_w = GKF_KFLUARS;
    	        }
        	    else
#endif
            	{
#if (SY_VS==1)
  #if (SY_VSDMD==1)
                	if (GET_B_vs)
	                {
    	                fluarb_w = GKF_KFLUARV;
        	        }
            	    else
  #endif
#endif
                	{
#if (SY_HMB > 0)
                    	if (GET_CoEng_bHEM)
	                    {
    	                    fluarb_w = GKF_KFLUARHM;
        	            }
            	        else
#endif
#if (SY_DMDBTGT > 0)
                	    if (PT_stTraType == TRA_DCT)
                    	{
                        	fluarb_w = GKF_KFLUAR4;  /* For double clutch transmision */
	                    }
    	                else if (PT_stTraType == TRA_MT)
        	            {
            	            fluarb_w = GKF_KFLUAR3; /* For manual gear transmission */
                	    }
                    	else
#endif
#if (MISFDET_VAR_SY == 11)
                        {
							temp_bool  = GETBIT_B(CWLURKH,6) ? GET_B_wkr : (!(GETBIT_B(SwSABMW_StDrvAvl,2)));
							fluarb_w = (temp_bool) ? GKF_KFLUAR2 : (GET_B_wk ? GKF_KFLUAR1 : GKF_KFLUAR);
						}
#else
	  #if (MISFDET_REDFCT_SC == 0)
	                    if (GET_B_wkr)
    	                {
        	                fluarb_w = GKF_KFLUAR2;
            	        }
                	    else
                    	{
                        	if (GET_B_wk)
	                        {
    	                        fluarb_w = GKF_KFLUAR1;
        	                }
            	            else
	  #endif
                	        {
                    	        fluarb_w = GKF_KFLUAR;
                        	}
	                    }
#endif
    	            }
        	    }
	        }
    	    fluarc_w = SrvB_Add16((sint32)fluarb_w,(sint32)flurmin_w * 2);

        /*------------- Multiplication factor for catalyst heating ----------------------*/
	  #if (MISFDET_REDFCT_SC == 0)
        	if (GET_B_lurkhe_corr)
	        {
#if (SY_DMDBTGT > 0)
                fluarkhei_w = (PT_stTraType == TRA_DCT) ? KL_LUARKHEDCT : ((PT_stTraType == TRA_MT) ? KL_LUARKHEMT : KL_LUARKHEAT);
#else
    	        fluarkhei_w = KL_LUARKHE;  /* zwavgret is used as input to curve LUARKHE  */
#endif
        	}
	        else
	  #endif
    	    {
        	    fluarkhei_w = (uint16)FAKT_ONE; /* FAKT_ONE = 32768 dec. = 1.0 phys. */
	        }
    	    fluarc_w = mul_R15_S16U16_S16(fluarc_w, (uint16)fluarkhei_w);

        /*------------- Offset for end of line test with increased idle speed ----------*/
#if (SY_FANT > 0)
        	if ( GET_MisfDet_stNIncByTstrReq )
	        {
    	        fluarc_w = add_S16S16_S16( fluarc_w, MisfDet_dnFildThdOffsNInc_C );
        	}
#endif

        /*------------- Offset during 2 SG torque deviation after torque drop ------*/

#if (MISFDET_VAR_SY == 11)
    #if ( (ECUNUM_SY > 1) && (BUEK_SY > 0) )
	        if(GET_MisfDet_stBnkDeAftTqDrp)
    	    {
        	    fluarc_w = add_S16S16_S16( fluarc_w, KW_MisfDet_dnFildThdOffsBnkDeAftTqDrp_C );
	        }
    #endif
	#if (CVOCFG_SC > 0)
	        if(GET_B_cvoz)
    	    {
        	    fluarc_w = add_S16S16_S16( fluarc_w, KL_MisfDet_dnFildThdOffsCvoActv_T );
	        }
	#endif
#endif
    	}
	}
}
#define STOP_SECTION_Task_r20ms
#include "pragma.h"


#define START_SECTION_Task_rsyn
#include "pragma.h"
void dmdlua_syn(void)
{
    uint32 i;
    sint16 temp_S16; /* also used as "luar_tmp_w" */

    if (!GET_B_mdstop)
    {
        luarmn_w = flutskzy_w[0];
        for (i=1; i<MISFDET_NUMCYLENG_SC; i++)
        {
            if(flutskzy_w[i] < luarmn_w)
            {
                luarmn_w = flutskzy_w[i];
            }
        }

        /*--- calculation of luaroff_w ---*/
#if (SY_HMB > 0)
        if (GET_CoEng_bHEM)
        {
            temp_S16 = KW_DMXRFLHM;
        }
        else
#endif
        {
            temp_S16 = KW_DMXRFL;
        }

        if(sub_S16S16_S16(luaroffh_w, fluarc_w) > temp_S16)
        {
          luaroffh_w = sub_S16S16_S16(luaroffh_w, temp_S16);
        }
        else
        {
          luaroffh_w = fluarc_w;
        }

        luaroff_w = luaroff_arr[luaroff_delay];
        luaroff_arr[luaroff_delay] = luaroffh_w;

        luaroff_delay++;
        if( luaroff_delay >= (_TSKDELAY_) )
        {
            luaroff_delay = 0;
        }

        /* --- computation of luar_w --- */
#if(SY_LUARMN > 0)
        temp_S16 = add_S16S16_S16(luarmn_w, luaroff_w);
        kfluarmn_w = GKF_KFLUARMN;
        if(temp_S16 < kfluarmn_w)
        {
            luar_w = kfluarmn_w;
            SET_B_luarmn;
        }
        else
        {
            luar_w = temp_S16;
            CLR_B_luarmn;
        }
#else
        luar_w = add_S16S16_S16(luarmn_w, luaroff_w);
#endif

        /*--- calculation of B_luaerk ---*/
        if( (fofstat==2) && (Epm_nEng > KW_NMAXFLUTS))
        {
            CLR_B_luaerk;
        }
        else
        {
            PUT_B_luaerk((flutsk_w > luar_w) && (!GET_B_lustop));
        }
    }
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

