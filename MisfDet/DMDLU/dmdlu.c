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


#define     DMDLU_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include    "syc.h"
#include   "misfdet.h"
#include   <dmdlu.d>
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */


/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

#ifndef BUEK_SY
  #error >>>> 'BUEK_SY' not defined
#endif

#ifndef SY_DMDBTGT
  #error >>>> 'SY_DMDBTGT' undefined!
#endif

#ifndef SY_DMDSEGV
  #error >>>> 'SY_DMDSEGV' undefined!
#endif

#ifndef SY_FANT
  #error >>>> 'SY_FANT' not defined
#endif

#ifndef SY_HMB
  #error >>>> 'SY_HMB' not defined
#endif

#ifndef SY_HSP
  #error >>>> 'SY_HSP' not defined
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

#ifndef SY_SWE_S
  #error >>>> 'SY_SWE_S' not defined
#endif

#ifndef SY_VS
  #error >>>> 'SY_VS' not defined
#endif

#if(SY_VS == 1)
    #ifndef SY_VSDMD
      #error >>>> 'SY_VSDMD' not defined
    #endif
#endif

#ifndef SY_VVT
  #error >>>> 'SY_VVT' not defined
#endif

#ifndef MISFDET_NUMCYLMAX_SC
    #error >>>> 'MISFDET_NUMCYLMAX_SC' undefined!
#endif
#ifndef NUMCYLCAL_SY
    #error >>>> 'NUMCYLCAL_SY' undefined!
#endif

/*{system_constant_check...}*/

/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                     */
#define _15SEC_Q0P01        1500        /* = 15 s  16 Bit   q = 0,01 s  */
#define _1P0_Q3P0518EM5     0x8000u     /* = 1.0   16 Bit   0 ... < 2   */
#define _1P0_Q7P8125EM3     128         /* = 1.0    8 Bit   0 ... < 2   */
#define FAKT_ONE            32768       /* = 1.0   16 Bit   0 ... < 2   */

/*{constant_definition...}*/

/* Macros Local To This Module                                          */
/* ===========================                                          */

/*{macro_definition...}*/

#if(NUMCYLCAL_SY == 0)
    #define _TSKDELAY_SY_    TSKDELAY_SY+SY_DMDADAP
#else
    #define _TSKDELAY_SY_    tskdelay+SY_DMDADAP
#endif

/* Local Module RAM-Definitions (attribute static)                      */
/* ===============================================                      */

/* Definition of variables only local to this module. That is, not to   */
/* be exported to other modules and not relevant for calibration.       */


/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/

void dmdlu_syn(void);
void dmdlu_20ms(void);
void dmdlu_1_20ms(void);
void dmdlu_1000ms(void);

/****************************************************************
process: dmdlu_1000ms(void)
purpose:
****************************************************************/
#define START_SECTION_Task_r1000ms
#include "pragma.h"
void dmdlu_1000ms(void)
{
	if (SyC_stSub == SYC_DRIVE)
	{
	    if (!GET_B_mdstop)
    	{
        	flurktm_w = KL_LURKTM;
	        PUT_B_dmxrl( tnst_w > (100 * KW_TNSDMXRLU) );
    	}
	}
}
#define STOP_SECTION_Task_r1000ms
#include "pragma.h"

/****************************************************************
process: dmdlu_20ms(void)
purpose:
****************************************************************/
#define START_SECTION_Task_r20ms
#include "pragma.h"
void dmdlu_20ms(void)
{
	if (SyC_stSub == SYC_DRIVE)
	{
		sint16 temp_S16;
		#if (MISFDET_VAR_SY == 11)
			bool temp_bool;
			temp_bool = FALSE;
		#endif
    	temp_S16 = 0;

	    if (!GET_B_mdstop)
    	{
        	/*---------------------------------*/
	        /*    block dmdlu map_selection    */
    	    /*---------------------------------*/
        	if (GET_B_ll && GET_B_misaLI )
	        {
#if (SY_SCH > 0)
    	        if (GET_CoEOM_flgStrat)
        	    {
            	    temp_S16 = KL_LURBMIS;
	            }
    	        else
#endif
        	    {
            	    bool temp_bit;

                	temp_bit = (bool)(GET_B_kh && GET_B_khakt);
#if (SY_HSP > 0)
	                temp_bit = (bool)GETBIT_B(KW_CWLURKH,4) ? GET_CoEOM_flgHsp : temp_bit;
#endif
#if (SY_DMDSEGV > 0)
    	            temp_bit = GETBIT_B(KW_CWLURKH,5) ? GET_B_kamfzkh : temp_bit;
#endif
#if (SY_DMDBTGT > 0)
                    if(temp_bit == 1)
                    {
                        temp_S16 = (PT_stTraType == TRA_DCT) ? KL_LURBMIKHDCT : ((PT_stTraType == TRA_MT) ? KL_LURBMIKHMT : KL_LURBMIKHAT);                        
                    }
                    else
                    {
                        if (GET_B_koe)
                        {
                            temp_S16 = (PT_stTraType == TRA_DCT) ? KL_LURBMIKODCT : ((PT_stTraType == TRA_MT) ? KL_LURBMIKOMT : KL_LURBMIKOAT);
                        }
                        else
                        {
                            temp_S16 = (PT_stTraType == TRA_DCT) ? KL_LURBMIDCT : ((PT_stTraType == TRA_MT) ? KL_LURBMIMT : KL_LURBMIAT);
                        }
                    }
#else
        	        temp_S16 = (temp_bit == 1) ? KL_LURBMIKH : (GET_B_koe ? KL_LURBMIKO : KL_LURBMI);
#endif                    
            	}
	        }
    	    else
        	{
#if (SY_SCH > 0)
            	if (GET_CoEOM_flgStrat)
	            {
    	            temp_S16 = GKF_KFLURBS;
        	    }
            	else
#endif
	            {
#if ((SY_VS > 0))
    #if (SY_VSDMD > 0)
    	            if (GET_B_vs)
        	        {
            	        temp_S16 = GKF_KFLURBV;
                	}
	                else
    #endif
#endif
    	            {
#if (SY_HMB > 0)
        	            if (GET_CoEng_bHEM)
            	        {
                	        temp_S16 = GKF_KFLURBHM;  /* For cylinder deaktivation mode */
                    	}
	                    else
#endif
    	                {
#if (SY_DMDBTGT > 0)
        	                if (PT_stTraType == TRA_DCT)
            	            {
                	            temp_S16 = GKF_KFLURB4;  /* For double clutch transmision */
                    	    }
                        	else
#endif
	                        {
#if (SY_DMDBTGT > 0)
    	                        if (PT_stTraType == TRA_MT)
        	                    {
            	                    temp_S16 = GKF_KFLURB3; /* For manual gear transmission */
                	            }
                    	        else
#endif
                        	    {
#if (MISFDET_VAR_SY == 11)
									temp_bool  = GETBIT_B(CWLURKH,6) ? GET_B_wkr : (!(GETBIT_B(SwSABMW_StDrvAvl,2)));
									temp_S16 = (temp_bool) ? GKF_KFLURB2 : (GET_B_wk ? GKF_KFLURB1 : GKF_KFLURB);
#else

#if (MISFDET_REDFCT_SC == 0)
						    	    if(GET_B_wkr)
									{
										temp_S16 =  GKF_KFLURB2;
									}
									else if(GET_B_wk)
									{
										temp_S16 = GKF_KFLURB1;
									}
									else
#endif
								    {
						    	    	temp_S16 = GKF_KFLURB;
									}
#endif
	                            }
    	                    }
        	            }
            	    }
	            }
    	    }
        	flurb_w = temp_S16;

        /*----------------------------------*/
        /*    block dmdlu kl_correction     */
        /*----------------------------------*/
	        flurst_w = (tnst_w <= (uint16)_15SEC_Q0P01) ? KL_LURST : (uint16)_1P0_Q3P0518EM5;
    	    zwavgret = ((sint16)zwopt - (sint16)zwavglp);

        	if( (GET_B_ivzabg1 || (! GETBIT_B(KW_CWLURKH,0)) ) &&
            	(((GET_B_kh && GET_B_khakt) && GETBIT_B(KW_CWLURKH,1))
#if (SY_HSP == 1)
	            || (GET_CoEOM_flgHsp && GETBIT_B(KW_CWLURKH,2))
#endif
    	        )
#if (SY_DMDSEGV > 0)
        	    && ((! GET_B_kamfzkh ) || (! GETBIT_B(KW_CWLURKH,3)) )
#endif
	          )
    	    {
#if (SY_DMDBTGT > 0)
                flurkhei_w = (PT_stTraType == TRA_DCT) ? KL_LURKHEDCT : ((PT_stTraType == TRA_MT) ? KL_LURKHEMT : KL_LURKHEAT);  
#else            
        	    flurkhei_w = KL_LURKHE;  /* zwavgret is input for KL_LURKHE  */
#endif                
            	SET_B_lurkhe_corr;
	        }
    	    else
        	{
            	flurkhei_w = (uint16)FAKT_ONE;  /* FAKT_ONE = 32768 dec. = 1.0 phys. */
	            CLR_B_lurkhe_corr;
    	    }

        /*------------------------------*/
        /*    block dmdlu lurs_calc     */
        /*------------------------------*/
        	flurstmp_w = add_S16S16_S16(flurb_w, flurktm_w);

        /*--------------------------------*/
        /*    block dmdlu flurmin_calc    */
        /*--------------------------------*/
#if (SY_DMDBTGT > 0)
            flurmin1_w = (PT_stTraType == TRA_DCT) ? GKL_LURMIN1DCT : ((PT_stTraType == TRA_MT) ? GKL_LURMIN1MT : GKL_LURMIN1AT);  
	        flurmin2_w = (PT_stTraType == TRA_DCT) ? GKL_LURMIN2DCT : ((PT_stTraType == TRA_MT) ? GKL_LURMIN2MT : GKL_LURMIN2AT);  
  #if (SY_DMDSEGV > 0)
        	if (GET_B_kamfzkh)
	        {
    	        flurmin3_w = (PT_stTraType == TRA_DCT) ? GKL_LURMIN3KHDCT : ((PT_stTraType == TRA_MT) ? GKL_LURMIN3KHMT : GKL_LURMIN3KHAT);  
        	}
	        else
  #endif
    	    {
        	    flurmin3_w = (PT_stTraType == TRA_DCT) ? GKL_LURMIN3DCT : ((PT_stTraType == TRA_MT) ? GKL_LURMIN3MT : GKL_LURMIN3AT);  
	        }
#else        
	        flurmin1_w = GKL_LURMIN1;   /* calculation of flurmin1/2/3 */
    	    flurmin2_w = GKL_LURMIN2;
#if (SY_DMDSEGV > 0)
        	if (GET_B_kamfzkh)
	        {
    	        flurmin3_w = GKL_LURMIN3KH;
        	}
	        else
#endif
    	    {
        	    flurmin3_w = GKL_LURMIN3;
	        }
#endif            
#if(SY_HMB > 0)
    	    if( GET_CoEng_bHEM)
        	{
            	dmxrlu_w = GKL_KLDMXRLUHM;
	        }
    	    else
#endif
        	{
            	dmxrlu_w = GKL_KLDMXRLU;
	        }
#if (MISFDET_VAR_SY == 11)
    #if ( (ECUNUM_SY > 1) && (BUEK_SY > 0) )
    	    if(rlgas_w < MisfDet_MinTrqDropForBankDev_T((uint16)Epm_nEng))
        	{
            	cntB_mddrla = 50u;
	        }
    	    else
        	{
            	if(cntB_mddrla > 0u)
	            {
    	            cntB_mddrla--;
        	    }
	        }
    	    if( !GETBIT_B(stbabgl, 3u) )
        	{
            	CLR_MisfDet_stBnkDeAftTqDrp;
	        }
    	    else
        	{
            	if( (cntB_mddrla > 0) && GET_B_lustop)
	            {
    	            SET_MisfDet_stBnkDeAftTqDrp;
        	    }
	        }
    	    MisfDet_dnThdOffsBnkDeAftTqDrp = GET_MisfDet_stBnkDeAftTqDrp ? GKF_MisfDet_dnThdOffsBnkDeAftTqDrp_GM : 0;
    #endif
		#if (CVOCFG_SC > 0)	
    	    MisfDet_dnThdOffsCvoActv = GET_B_cvoz ? KL_MisfDet_dnThdOffsCvoActv_T : 0;
		#else
			MisfDet_dnThdOffsCvoActv = 0;
		#endif
#endif
	    } /* if (!GET_B_mdstop) */
	}
}
#define STOP_SECTION_Task_r20ms
#include "pragma.h"


/****************************************************************
process: dmdlu_1_20ms(void)
purpose:
****************************************************************/
#define START_SECTION_Task_r20ms
#include "pragma.h"
void dmdlu_1_20ms(void)
{
	if (SyC_stSub == SYC_DRIVE)
	{
	    if (!GET_B_mdstop)
    	{
#if (SY_VVT > 0)
        	fofstat_loc = (lurminstat == 3u) ? ((uint8)2u) : fofstat;
	        if((!GET_B_vvtnlf) && GET_B_fokstp)
    	    {
        	    fonstat_loc = (uint8)lurminstat;
	        }
    	    else
        	{
            	fonstat_loc = SrvB_Max_U8(lurminstat, fonstat);
	        }
#endif

		#if ( (MISFDET_REDFCT_SC == 0) && (MISFDET_NUMCYLMAX_SC >= 4))
	        IF_NUMCYL_GTEQ_4
           {
	        famalwk = GET_B_wkr ? GKF_KFAMAL2 : (GET_B_wk ? GKF_KFAMAL1 : GKF_KFAMAL);
		   }
		#endif

		#if ( (MISFDET_REDFCT_SC == 0) && (MISFDET_NUMCYLMAX_SC >= 4))
			if ( GET_B_wk
					#if (NUMCYLCAL_SY == 1)
				     && (MISFDET_NUMCYLENG_SC >= 4)
			        #endif
			   )
			{
				flurmwk_w = add_S16S16_S16(flurktm_w, GKF_KFLURM1);
			}
			else
		#endif
			{
        		flurmwk_w = add_S16S16_S16(flurktm_w, GKF_KFLURM);
			}
	    }
	}
}
#define STOP_SECTION_Task_r20ms
#include "pragma.h"


/****************************************************************
process: dmdlu_syn(void)
purpose:
****************************************************************/
#define START_SECTION_Task_rsyn
#include "pragma.h"
void dmdlu_syn(void)
{
    sint16 temp_S16;
    sint16 lursdel;
    sint16 lursbas_temp;
#if ( (MISFDET_REDFCT_SC == 0) && (MISFDET_NUMCYLMAX_SC >= 4))
	uint16 lpfimalu_temp;
    uint16 temp_U16;
#endif

    if (!GET_B_mdstop)
    {
        /*--------------------------------*/
        /*     block status_selection     */
        /*--------------------------------*/
#if (SY_VVT == 0)
        fofstat_loc = fofstat;
        fonstat_loc = (GET_B_fokstp) ? 0 : fonstat;
#endif

        /*-----------------------------*/
        /*     block flurmin_calc      */
        /*-----------------------------*/
        if(fofstat_loc > 0)
        {
            flurmin_w = flurmin3_w;
        }
        else
        {
            switch(fonstat_loc)
            {
                case 1:     flurmin_w = flurmin1_w;
                            break;
                case 2:     flurmin_w = flurmin2_w;
                            break;
                default:    flurmin_w = 0;
                            break;
            }
        }

        /*------------------------------*/
        /*     block b_swe_s_delay      */
        /*------------------------------*/
#if (SY_SWE_S == 1)
        if(GET_B_swe_s)
        {
            wswescntr = favralu;
        }
        else
        {
            if(wswescntr > 0)
            {
                wswescntr--;
            }
        }

        wswes_w <<= 1;
        if( wswescntr > 0)
        {
            wswes_w++;
        }

        PUT_B_wswesfOld(GET_B_wswesf);
        PUT_B_wswesf(GETBIT_W(wswes_w, _TSKDELAY_SY_));
        PUT_B_wswes( !GET_B_wswesf && GET_B_wswesfOld);
#else
        CLR_B_wswes;
#endif

    /*--------------------------*/
    /*     block lums_calc      */
    /*--------------------------*/
#if ( (MISFDET_REDFCT_SC == 0) && (MISFDET_NUMCYLMAX_SC >= 4))
	IF_NUMCYL_GTEQ_4
{
 #if (SY_HMB > 0)
        if( GET_CoEng_bHEM )
        {       /* This reset of lums is not depending on B_analu or B_lustop ! */
            lp_fimalu = 0;
            lums_w = 0;
        }
        else
 #endif
        {
            if (!GET_B_analu)
            {
                if (!(!GET_B_lustop && GET_B_lustop_old)) /*--- detection of falling edge of B_lustop ---*/
                {
                            /*--- calculation of lums ---*/
                            /* FIAMALU  0..4    8Bit    0.0156 /inc */
                            /* lutskzyl_w      16Bit    lu_MEx/inc */
                            /* lums            16Bit    lu_MEx/inc */
                    if(zzyllfb == 0)    /* lutsknm1_w and lutsknm2_w not used */
                    {
                        /* temp_S16 = (lutsk(n-2) + lutsk(n)) / 2   */
                        temp_S16 = add_S16S16_S16( (sint16)lutskzyl_w[(uint8)MISFDET_NUMCYLENG_SC - 2], (sint16)lutskzyl_w[0]) >> 1;
                        temp_S16 = sub_S16S16_S16( lutskzyl_w[(uint8)MISFDET_NUMCYLENG_SC - 1], temp_S16);
                    }
                    else if(zzyllfb == 1)
                    {
                            /* temp_S16 = (lutsk(n-2) + lutsk(n)) / 2   */
                        temp_S16 = add_S16S16_S16( lutskzyl_w[(uint8)MISFDET_NUMCYLENG_SC - 1], lutskzyl_w[1]) >> 1;
                            /* temp_S16 = lutsk(n-1) - temp_S16 */
                        temp_S16 = sub_S16S16_S16( lutskzyl_w[0], temp_S16);
                    }
                    else
                    {
                            /* temp_S16 = (lutsk(n-2) + lutsk(n)) / 2   */
                        temp_S16 = add_S16S16_S16( lutskzyl_w[zzyllfb - 2], lutskzyl_w[zzyllfb]) >> 1;
                            /* temp_S16 = lutsk(n-1) - temp_S16 */
                        temp_S16 = sub_S16S16_S16( lutskzyl_w[zzyllfb - 1], temp_S16);
                    }

                    if( temp_S16 < 0)   /* calculate absolute value of temp_S16 */
                    {
                        if(temp_S16 == MININT16)
                        {
                            temp_U16 = 0x7FFF;
                        }
                        else
                        {
                            temp_U16 = (uint16) -temp_S16;
                        }
                    }
                    else
                    {
                        temp_U16 = (uint16) temp_S16;
                    }

                    /* calculate low pass for lums_w */
                    temp_U16 = mul_R14_U16U16_U16(temp_U16, (uint16)KW_FIAMALU<<8);
                    LowPassK_U16(&lp_fimalu, temp_U16, KW_FIMALU);

					lpfimalu_temp = (uint16)(lp_fimalu / 65536L);

                    if( lpfimalu_temp > MAXINT16)
                    {
                        lums_w = MAXINT16;
                    }
                    else
                    {
	                    lums_w = (sint16)lpfimalu_temp;
                    }
                 }
                else     /* if (!(!GET_B_lustop && GET_B_lustop_old)) */
                {
                    if (!GET_B_wswes)       /*--- reset lowpass ---*/
                    {
                        lp_fimalu = 0;
                        lums_w = 0;
                    }
                }
                PUT_B_lustop_old(GET_B_lustop);
            } /* if (!GET_B_analu) */
        }
}
#endif
        /*---------------------------*/
        /*     block lurms_calc      */
        /*---------------------------*/
#if ( (MISFDET_REDFCT_SC == 0) && (MISFDET_NUMCYLMAX_SC >= 4))
	IF_NUMCYL_GTEQ_4
{
        temp_S16 = sub_S16S16_S16(lurms_w, flurmwk_w);

        if (temp_S16 > dmxrlu_w)
        {
            lurms_w = sub_S16S16_S16(lurms_w, dmxrlu_w);
        }
        else
        {
            lurms_w = flurmwk_w;
        }
}
#endif
        /*--------------------------*/
        /*     block mult_misf      */
        /*--------------------------*/
#if ( (MISFDET_REDFCT_SC == 0) && (MISFDET_NUMCYLMAX_SC >= 4))
	IF_NUMCYL_GTEQ_4
{
        if ((lums_w > lurms_w) && (fonstat_loc <= 1) && (fofstat == 0))
        {
            famal = famalwk;
        }
        else
        {
            famal = (uint8)_1P0_Q7P8125EM3;         /* famal = 1.0 */
        }
}
#endif

        /*--------------------------*/
        /*     block lurs_calc      */
        /*--------------------------*/
        temp_S16 = mul_R15_S16U16_S16(flurstmp_w, (uint16)flurst_w);
        temp_S16 = mul_R15_S16U16_S16(temp_S16, (uint16)flurkhei_w);

        /*------------- Offset for end of line test with increased idle speed ----------*/
#if (SY_FANT > 0)
        PUT_MisfDet_stNIncByTstrReq( GET_B_fa && (Epm_nEng > MisfDet_nThdNInc_C)  ) ;
        if ( GET_MisfDet_stNIncByTstrReq )
        {
            temp_S16 = add_S16S16_S16( temp_S16, MisfDet_dnThdOffsNInc_C );
        }
#endif

        /*------------- Offset during bank torque deviation after torque drop ------*/
#if (MISFDET_VAR_SY == 11)
    #if ( (ECUNUM_SY > 1) && (BUEK_SY > 0) )
        temp_S16 = add_S16S16_S16( temp_S16, MisfDet_dnThdOffsBnkDeAftTqDrp );
    #endif
        temp_S16 = add_S16S16_S16( temp_S16, MisfDet_dnThdOffsCvoActv);
#endif

        /*--------------------------*/
        /*     block lurs_delay     */
        /*--------------------------*/
        lursdel = add_S16S16_S16(lurs_arr[lursdelay], flurmin_w);
        lurs_arr[lursdelay] = temp_S16;
        lursdelay++;
        if( lursdelay >= (_TSKDELAY_SY_) )
        {
            lursdelay = 0;
        }

        /*--------------------------------*/
        /*     block change_limitation    */
        /*--------------------------------*/
        if(GET_B_dmxrl && (sub_S16S16_S16(lurslim, lursdel) > dmxrlu_w))
        {
            lurslim = sub_S16S16_S16(lurslim, dmxrlu_w);
        }
        else
        {
            lurslim = lursdel;
        }

        /*------------------------*/
        /*     block limit_khe    */
        /*------------------------*/
#if ( (MISFDET_REDFCT_SC == 0) && (MISFDET_NUMCYLMAX_SC >= 4))
	IF_NUMCYL_GTEQ_4
    {
        temp_S16 = mul_R15_S16U16_S16(lurslim, (uint16)famal << 8);
    }
#else
        temp_S16 = lurslim;
#endif
        lursbas_temp = lurslim;

#if (MISFDET_REDFCT_SC == 0)
        if(GET_B_lurkhe_corr)
        {
            sint16 temp_lurminkhe;
#if (SY_DMDBTGT > 0)            
            temp_lurminkhe = (PT_stTraType == TRA_DCT) ? KW_LURMINKHEDCT : ((PT_stTraType == TRA_MT) ? KW_LURMINKHEMT : KW_LURMINKHEAT);  
#else
            temp_lurminkhe = KW_LURMINKHE;
#endif            
            if(temp_S16 < temp_lurminkhe)
            {
                temp_S16 = temp_lurminkhe;
            }
            if(lursbas_temp < temp_lurminkhe)
            {
                lursbas_temp = temp_lurminkhe;
            }
        }
#endif
        lurs_w = temp_S16;
        lursbas_w = lursbas_temp;

        /*--------------------*/
        /*     block main     */
        /*--------------------*/
        PUT_B_lutsk(lutsk_w > lurs_w);
        if (GET_B_lustop || GET_B_analu)
        {
            CLR_B_luerk;
        }
        else
        {
            PUT_B_luerk(GET_B_lutsk);
        }
    }   /* if (!GET_B_mdstop) */
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

