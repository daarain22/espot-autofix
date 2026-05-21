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

#define     NMAXMD_ModId                /* Module Identifier    */


/* Include Headerfiles                                                  */
/* ===================                                                  */

#include    PROJECT_H       /* project specific header file             */
                            /*  (defined in MAKE-file)                  */
#ifndef _NMAXMD_INF_H
#define _NMAXMD_INF_H
#include "NMAXMD_dat.h"
#undef _NMAXMD_INF_H
#endif
#include "NMAXMD_msg.h"
      
							/* DAMOS definitions and declarations:      */
                            /*  - definitions of local RAMs, exported   */
                            /*    RAMs and Application Parameters       */
                            /*  - declarations of imported RAMs and     */
                            /*    Application Parameters                */


/************************************************************************/
/*            check of system constants used in this module             */
/************************************************************************/

#ifndef SY_LOWRA
    # error >>>> 'SY_LOWRA' undefined !
#endif

#ifndef SY_NMAXR
    # error >>>> 'SY_NMAXR' undefined !
#endif

#ifndef SY_PLNGFIL
    # error >>>> 'SY_PLNGFIL' undefined !
#endif

#ifndef SY_PTL
    # error >>>> 'SY_PTL' undefined !
#endif

#ifndef SY_SCH
    # error >>>> 'SY_SCH' undefined !
#endif

#if (SY_PTL > 0)
  #ifndef TRQ_MAX
    # error >>>> 'TRQ_MAX' undefined !
  #endif
#endif

#ifndef DNMAXHSRCCALCN_SY
    # error '>>>> DNMAXHSRCCALCN_SY undefined !'
#endif

#if (SPDCTL_VAR_SY != 9)
	#ifndef _SYC_H
		#include "syc.h"
	#endif
#endif

#ifndef MDG1MSGCNCPT_SC
#error >>>> 'MDG1MSGCNCPT_SC' undefined!
#endif

/* Macros Local To This Module                                          */
/* ===========================                                          */
/*                                                                      */
/* #define      <macro>     <meaning>                                   */


/* Local Prototypes (attribute static)                                  */
/* ===================================                                  */

/* Declarations (Prototypes) of functions, only used in this module     */
#define START_SECTION_Task_rProc_Ini
#include "pragma.h"
  void  NMAXMD_Proc_Ini(void);
#define STOP_SECTION_Task_rProc_Ini
#include "pragma.h"

#define START_SECTION_Task_rProc_Ini
#include "pragma.h"
  void  NMAXMD_Proc_ReIni(void);
#define STOP_SECTION_Task_rProc_Ini
#include "pragma.h"

#define START_SECTION_Task_rProc_10ms
#include "pragma.h"
  void  NMAXMD_Proc_10ms(void);
#define STOP_SECTION_Task_rProc_10ms
#include "pragma.h"

#define START_SECTION_Task_rProc_50ms
#include "pragma.h"
  void  NMAXMD_Proc_50ms(void);
#define STOP_SECTION_Task_rProc_50ms
#include "pragma.h"

/*
static  <data type>     <name>  (<data type> <parameter>,...);
*/


/****************************************************************
process: NMAXMD_ini
purpose:
****************************************************************/

#define START_SECTION_Task_rProc_Ini
#include "pragma.h"
void NMAXMD_Proc_Ini(void)
{
    minmxnc_w = (uint16)MAXWORD;
  #if (SY_PTL > 0)
	EngPrt_trqLimMechLead =
	EngPrt_trqLimMechCtOff =
	EngPrt_trqLimMech = (sint16)TRQ_MAX;
  #else
    #if (MDG1MSGCNCPT_SC)
    minmx_w_msg = minmxl_w_msg = (Word)MAXWORD;							
	#else
    minmx_w = minmxl_w = (Word)MAXWORD;						
	#endif
							/* minmx(l)_w = [0...<100 %], 1 inc = 100% / 2^16 */
  #endif

  #if (SY_PLNGFIL > 0)
	fakprot = MAXBYTE;
  #endif

}
#define STOP_SECTION_Task_rProc_Ini
#include "pragma.h"
/****************************************************************
process: NMAXMD_Reini
purpose:
****************************************************************/

#define START_SECTION_Task_rProc_Ini
#include "pragma.h"
void NMAXMD_Proc_ReIni(void)
{
    minmxnc_w = (uint16)MAXWORD;
  #if (SY_PTL > 0)
	EngPrt_trqLimMechLead =
	EngPrt_trqLimMechCtOff =
	EngPrt_trqLimMech = (sint16)TRQ_MAX;
  #else
    #if (MDG1MSGCNCPT_SC)
    minmx_w_msg = minmxl_w_msg = (Word)MAXWORD;							
	#else
    minmx_w = minmxl_w = (Word)MAXWORD;						
	#endif
							/* minmx(l)_w = [0...<100 %], 1 inc = 100% / 2^16 */
  #endif

  #if (SY_PLNGFIL > 0)
	fakprot = MAXBYTE;
  #endif

}
#define STOP_SECTION_Task_rProc_Ini
#include "pragma.h"

/****************************************************************
process: NMAXMD_10ms
purpose:
****************************************************************/

#define START_SECTION_Task_rProc_10ms
#include "pragma.h"
void NMAXMD_Proc_10ms(void)
{
 if (SyC_stSub == SYC_PREDRIVE)
  {
    /* If-block: sequence call #1/Then #1  */
    return;
  }
  else
  {
    /* If-block: sequence call #1/Else #1  */
    if (SyC_stSub == SYC_POSTDRIVE)
    {
      /* If-block: sequence call #1/Else #1/Then #1  */
      return;
    }                           /* end if */
  }
 {  /* sequence for SYC_DRIVE */

/******************************************************************************/
/*                          temporary variables                               */
/******************************************************************************/

	uint16	_mdimx_u16;
	uint16	_trqInrSetWoCo_mal_ftrq2mi_u16;
	Word	temp_U16;
    uint16  temp1_U16;
	Word	temp2_U16;
	Int16	temp_S16; 
	LWrd    dmnmxi_U32;

/******************************************************************************/
/*                                  nmotpr                                    */
/******************************************************************************/
	#if (MDG1MSGCNCPT_SC)
                                    /* ngfil_w = [-12800...<12800 U/min/s], */
                                    /* 1 inc = 0.39063 U/min/s */
    temp_S16 = ngfil_w_msg;
                                    /* temp_S16 = [-12800...<12800 U/min/s], */
                                    /* 1 inc = 0.39063 U/min/s */

    if (!GET_B_nmax_msg)										 	 /*  1/_10ms */
    {
        CLR_B_ff_nmotpr_w;
    }
    else
    {
		if (temp_S16 <= 0)
		{
			SET_B_ff_nmotpr_w;
		}
    }
	#else /* !(MDG1MSGCNCPT_SC) */
	temp_S16 = ngfil_w;
	
	if (!GET_B_nmax)										 	 /*  1/_10ms */
    {
        CLR_B_ff_nmotpr_w;
    }
    else
    {
		if (temp_S16 <= 0)
		{
			SET_B_ff_nmotpr_w;
		}
    }
	#endif
	#if (MDG1MSGCNCPT_SC)
	 (_nmot_w = (uint16)Div_limit_s16s8_s16(Epm_nEng, (sint8)2) << 2);
    if (GET_B_ff_nmotpr_w)			 /* Caution: 'not Q' output of FF is used */
    {
                                    /* nmot_w = [0...<16384 U/min], 1 inc = 0.25 U/min */
        temp2_U16 = _nmot_w;
    }
    else
    {
                                    /* temp_S16 = [-12800...<12800 U/min/s], */
                                    /* 1 inc = 0.39063 U/min/s */
                                    /* *TNM* = [0...<5.12 s], 1 inc = 0.02 s */
                                    /* nmot_w = [0...<16384 U/min], 1 inc = 0.25 U/min */
  	 #if (SY_NMAXR == 0)
	   #if (SY_LOWRA > 0)
		if (GET_B_lowra_msg && (GETBIT_B (CWNMXMD, 3) ? GET_B_tippg_msg : TRUE))
		{
			temp_U16 = (uint16)KLTNMXLR_Get(gangsist_msg);
		}
		else
	   #endif
		{
			temp_U16 = (uint16)KLTNMXPR_Get(gangsist_msg);
		}
  	 #else
		temp_U16 = (uint16)TNMAXPR;
  	 #endif			   /* temp_U16 (only 8 significant bits): 1 inc = 0.02 s */

	 #if ( SY_PLNGFIL > 0 )
		if ( GET_B_autget_msg )
		{
			fakprot = GET_B_ngfilnp_msg ? FAKPR :
									  add_U8U8_U8( fakprot, DRAMPPR );

								   /* fakprot: ub, [0...<1], 1 inc = 1 / 2^8 */
			temp_U16  = (uint16)((temp_U16 * fakprot) >> 8);
		}
	 #endif
	(_nmot_w = (uint16)Div_limit_s16s8_s16(Epm_nEng, (sint8)2) << 2);
        temp2_U16 = SrvB_Add_S32S32_U16((sint32)(_nmot_w),(sint32)(SrvB_MulShRight16((sint32)(temp_S16),(sint32)(temp_U16),(sint32)(5))));
		
    }
	#else /* !(MDG1MSGCNCPT_SC) */
	if (GET_B_ff_nmotpr_w)			 /* Caution: 'not Q' output of FF is used */
    {
                                    /* nmot_w = [0...<16384 U/min], 1 inc = 0.25 U/min */
        temp2_U16 = nmot_w;
    }
    else
    {
                                    /* temp_S16 = [-12800...<12800 U/min/s], */
                                    /* 1 inc = 0.39063 U/min/s */
                                    /* *TNM* = [0...<5.12 s], 1 inc = 0.02 s */
                                    /* nmot_w = [0...<16384 U/min], 1 inc = 0.25 U/min */
  	 #if (SY_NMAXR == 0)
	   #if (SY_LOWRA > 0)
		if (GET_B_lowra && (GETBIT_B (CWNMXMD, 3) ? GET_B_tippg : TRUE))
		{
			temp_U16 = (uint16)KLTNMXLR_Get(gangsist);
		}
		else
	   #endif
		{
			temp_U16 = (uint16)KLTNMXPR_Get(gangsist);
		}
  	 #else
		temp_U16 = (uint16)TNMAXPR;
  	 #endif			   /* temp_U16 (only 8 significant bits): 1 inc = 0.02 s */

	 #if ( SY_PLNGFIL > 0 )
		if ( GET_B_autget )
		{
			fakprot = GET_B_ngfilnp ? FAKPR :
									  add_U8U8_U8( fakprot, DRAMPPR );

								   /* fakprot: ub, [0...<1], 1 inc = 1 / 2^8 */
			temp_U16  = (uint16)((temp_U16 * fakprot) >> 8);
		}
	 #endif

        temp2_U16 = SrvB_Add_S32S32_U16((sint32)(nmot_w),(sint32)(SrvB_MulShRight16((sint32)(temp_S16),(sint32)(temp_U16),(sint32)(5))));
		
    }
	#endif
	#if (MDG1MSGCNCPT_SC)
    nmotpr_w_msg = temp2_U16;


	/*****************************************************************************/
	/*                                  main                                     */
	/*****************************************************************************/
                                    /* nmotpr_w = [0...<16384 U/min], 1 inc = 0.25 U/min */
                                    /* nsber_w = [0...<16384 U/min], 1 inc = 0.25 U/min */
                                    /* nmotpr_w = [0...<16384 U/min], 1 inc = 0.25 U/min */
    temp_S16 = SrvB_Sub_S32S32_S16((sint32)(nsber_w_msg),(sint32)(temp2_U16));

    dnsi_w = temp_S16;              /* temp_S16 used later instead of dnsi_w */
                                    /* dnsi_w = [8192...<8192 U/min], 1 inc = 0.25 U/min */
                                    /* DNSIAB = [8192...<8192 U/min], 1 inc = 0.25 U/min */
                                    /* minmx_w = [0...<100 %], 1Inc = 100 % / 2^16 */
                                    /* mifab_w = [0...<100 %], 1Inc = 100 % / 2^16 */

	/* === block NMAX === */

   #if (SY_PTL > 0)
										  /* ftrq2mi_w: uw, [0..<15.624 %/Nm] */
						/* CoETS_trqInrSetWoCo: sw, [0..<3276.8 Nm], q=0.1 Nm */
			/* q of (CoETS_trqInrSetWoCo * ftrq2mi_w) like mifab_w: 100%/2^16 */
		  /* _trqInrSetWoCo_mal_ftrq2mi_u16 = CoETS_trqInrSetWoCo * ftrq2mi_w */
			   		  /*    50 %  =	       50 Nm        * 1 %/Nm 			  */
			   		  /*    32768 =      ( 500          * 4194.304 ) / 64     */
			   		  /* Division by 64 is realized via >> 6                  */
	_trqInrSetWoCo_mal_ftrq2mi_u16 = SrvB_MulShRight_U32U32_U16((uint32)(CoETS_trqInrSetWoCo),(uint32)(ftrq2mi_w_msg),(uint8)(6));
   #else
	_trqInrSetWoCo_mal_ftrq2mi_u16 = mifab_w_msg;
   #endif

												/* _trqInrSetWoCo_mal_ftrq2mi_u16: uw, rel_uw_b100. */
	temp2_U16 = _trqInrSetWoCo_mal_ftrq2mi_u16;
												/* MDIMX: ub, rel_ub_b99p6. */
	_mdimx_u16 = (uint16) MDIMX << 8;		/* _mdimx_u16 is now like temp2_U16. */
	if (temp2_U16 > _mdimx_u16)
	{											/* This is the block MN, */
		temp2_U16 = _mdimx_u16;
	}
	#else /* !(MDG1MSGCNCPT_SC) */
	 nmotpr_w = temp2_U16;


	/*****************************************************************************/
	/*                                  main                                     */
	/*****************************************************************************/
                                    /* nmotpr_w = [0...<16384 U/min], 1 inc = 0.25 U/min */
                                    /* nsber_w = [0...<16384 U/min], 1 inc = 0.25 U/min */
                                    /* nmotpr_w = [0...<16384 U/min], 1 inc = 0.25 U/min */
    temp_S16 = SrvB_Sub_S32S32_S16((sint32)(nsber_w),(sint32)(temp2_U16));

    dnsi_w = temp_S16;              /* temp_S16 used later instead of dnsi_w */
                                    /* dnsi_w = [8192...<8192 U/min], 1 inc = 0.25 U/min */
                                    /* DNSIAB = [8192...<8192 U/min], 1 inc = 0.25 U/min */
                                    /* minmx_w = [0...<100 %], 1Inc = 100 % / 2^16 */
                                    /* mifab_w = [0...<100 %], 1Inc = 100 % / 2^16 */

	/* === block NMAX === */

   #if (SY_PTL > 0)
										  /* ftrq2mi_w: uw, [0..<15.624 %/Nm] */
						/* CoETS_trqInrSetWoCo: sw, [0..<3276.8 Nm], q=0.1 Nm */
			/* q of (CoETS_trqInrSetWoCo * ftrq2mi_w) like mifab_w: 100%/2^16 */
		  /* _trqInrSetWoCo_mal_ftrq2mi_u16 = CoETS_trqInrSetWoCo * ftrq2mi_w */
			   		  /*    50 %  =	       50 Nm        * 1 %/Nm 			  */
			   		  /*    32768 =      ( 500          * 4194.304 ) / 64     */
			   		  /* Division by 64 is realized via >> 6                  */
	_trqInrSetWoCo_mal_ftrq2mi_u16 = SrvB_MulShRight_U32U32_U16((uint32)(CoETS_trqInrSetWoCo),(uint32)(ftrq2mi_w),(uint8)(6));
   #else
	_trqInrSetWoCo_mal_ftrq2mi_u16 = mifab_w;
   #endif

												/* _trqInrSetWoCo_mal_ftrq2mi_u16: uw, rel_uw_b100. */
	temp2_U16 = _trqInrSetWoCo_mal_ftrq2mi_u16;
												/* MDIMX: ub, rel_ub_b99p6. */
	_mdimx_u16 = (uint16) MDIMX << 8;		/* _mdimx_u16 is now like temp2_U16. */
	if (temp2_U16 > _mdimx_u16)
	{											/* This is the block MN, */
		temp2_U16 = _mdimx_u16;
	}
	#endif
	#if (MDG1MSGCNCPT_SC)
    if ( (temp_S16 > DNSIAB) && (minmxnc_w >= temp2_U16) )
    {											/* Reset FF_B_nmax. */
  	   #if (SY_PTL > 0)
		CLR_EngPrt_bLimOvrSpd;
        EngPrt_stLimOvrSpd = MINBYTE;
  	   #endif

        CLR_B_nmax_msg;
    }
    else
    {
		if (temp_S16 <= 0)
	    {										/* Set FF_B_nmax. */
				#if (SY_PTL > 0)
			SET_EngPrt_bLimOvrSpd;
            EngPrt_stLimOvrSpd = 1;
				#endif
												/* Die Manipulation von B_nmax erfolgt erst
													weiter unten, weil damit implizit die
													steigende Flanke erkannt wird. Ich finde
													diesen Stil recht unübersichtlich und
													unwartbar. */
	        if (!GET_B_nmax_msg)
	        {
												/* This is the part behind the ER_B_nmax
													in block NMXREGL (reset of integrator). */
					#if (SY_PTL > 0)
															  /* ftrq2mi_w: uw, [0..<15.624 %/Nm] */
						  /* ActMod_trqInrWoDstC: sw, but not negative, [0..<3276.8 Nm], q=0.1 Nm */
							 /* q of (ActMod_trqInrWoDstC * ftrq2mi_w) like miistoar_w: 100%/2^16 */
								   		  /* temp_U16 = ActMod_trqInrWoDstC * ftrq2mi_w			  */
								   		  /*    50 %  =	       50 Nm        * 1 %/Nm 			  */
								   		  /*    32768 =      ( 500          * 4194.304 ) / 64     */
								   		  /* Division by 64 is realized via >> 6                  */
				temp_U16 = SrvB_MulShRight_U32U32_U16((uint32)(ActMod_trqInrWoDstC),(uint32)(ftrq2mi_w_msg),(uint8)(6));
					#else
				temp_U16 = miistoar_w_msg;
					#endif

	            if (GETBIT_B (CWNMXMD, 2))
	            {
												/* temp_U16, _trqInrSetWoCo_mal_ftrq2mi_u16: uw, rel_uw_b100. */
					if (temp_U16 > _trqInrSetWoCo_mal_ftrq2mi_u16)
					{
												/* No interpolation neccessary, because "high" and "low" are identiacl. */
					}
					else
					{
						temp_U16 = ip_U8_U16 (VAL_0p004_in_FAK_UB_B1_NMAXMD, (uint8)FNMAXI_Get(ngfil_w_msg), temp_U16, _trqInrSetWoCo_mal_ftrq2mi_u16);
												/* >> 8: fak_uw_b1 --> fak_ub_b1 */
	                }
	            }
				else
				{
												/* temp_U16 remains unchanged. */
				}
				
				if(temp_U16 > INMAXI_Get(ngfil_w_msg))
				{
				   temp_U16 = INMAXI_Get(ngfil_w_msg);
				}
				
	                        					/* temp_U16 = [0...<100 %], 1Inc = 100 % / 2^16 */
	            dmnmxi_U32.lng = (LWord) temp_U16 << 13;
	                        					/* dmnmxi_U32 = [0...<100*2^3 %], 1Inc = 100 % / 2^29 */
	        }
	        SET_B_nmax_msg;
	    }
	}
	#else /* !(MDG1MSGCNCPT_SC) */
	if ( (temp_S16 > DNSIAB) && (minmxnc_w >= temp2_U16) )
    {											/* Reset FF_B_nmax. */
  	   #if (SY_PTL > 0)
		CLR_EngPrt_bLimOvrSpd;
        EngPrt_stLimOvrSpd = MINBYTE;
  	   #endif

        CLR_B_nmax;
    }
    else
    {
		if (temp_S16 <= 0)
	    {										/* Set FF_B_nmax. */
				#if (SY_PTL > 0)
			SET_EngPrt_bLimOvrSpd;
            EngPrt_stLimOvrSpd = 1;
				#endif
												/* Die Manipulation von B_nmax erfolgt erst
													weiter unten, weil damit implizit die
													steigende Flanke erkannt wird. Ich finde
													diesen Stil recht unübersichtlich und
													unwartbar. */
	        if (!GET_B_nmax)
	        {
												/* This is the part behind the ER_B_nmax
													in block NMXREGL (reset of integrator). */
					#if (SY_PTL > 0)
															  /* ftrq2mi_w: uw, [0..<15.624 %/Nm] */
						  /* ActMod_trqInrWoDstC: sw, but not negative, [0..<3276.8 Nm], q=0.1 Nm */
							 /* q of (ActMod_trqInrWoDstC * ftrq2mi_w) like miistoar_w: 100%/2^16 */
								   		  /* temp_U16 = ActMod_trqInrWoDstC * ftrq2mi_w			  */
								   		  /*    50 %  =	       50 Nm        * 1 %/Nm 			  */
								   		  /*    32768 =      ( 500          * 4194.304 ) / 64     */
								   		  /* Division by 64 is realized via >> 6                  */
				temp_U16 = SrvB_MulShRight_U32U32_U16((uint32)(ActMod_trqInrWoDstC),(uint32)(ftrq2mi_w),(uint8)(6));
					#else
				temp_U16 = miistoar_w;
					#endif

	            if (GETBIT_B (CWNMXMD, 2))
	            {
												/* temp_U16, _trqInrSetWoCo_mal_ftrq2mi_u16: uw, rel_uw_b100. */
					if (temp_U16 > _trqInrSetWoCo_mal_ftrq2mi_u16)
					{
												/* No interpolation neccessary, because "high" and "low" are identiacl. */
					}
					else
					{
						temp_U16 = ip_U8_U16 (VAL_0p004_in_FAK_UB_B1_NMAXMD, (uint8)FNMAXI_Get(ngfil_w), temp_U16, _trqInrSetWoCo_mal_ftrq2mi_u16);
												/* >> 8: fak_uw_b1 --> fak_ub_b1 */
	                }
	            }
				else
				{
												/* temp_U16 remains unchanged. */
				}
				
				if(temp_U16 > INMAXI_Get(ngfil_w))
				{
				   temp_U16 = INMAXI_Get(ngfil_w);
				}
				
	                        					/* temp_U16 = [0...<100 %], 1Inc = 100 % / 2^16 */
	            dmnmxi_U32.lng = (LWord) temp_U16 << 13;
	                        					/* dmnmxi_U32 = [0...<100*2^3 %], 1Inc = 100 % / 2^29 */
	        }
	        SET_B_nmax;
	    }
	}
	#endif
	/* === block nmaxso === */
    #if (MDG1MSGCNCPT_SC) 
	
    if (! GET_B_nmax_msg)
    {
		t_tod_dnsi_w = 0;
		minmxnc_w = _mdimx_u16;

			#if (SY_PTL > 0)
        if (GETBIT_B(CWNMXMD, 7))
        {
            EngPrt_trqLimMech = (sint16)mul_R16_U16U16_U16(_mdimx_u16, fmi2trq_w_msg);
            EngPrt_trqLimMechLead = EngPrt_trqLimMech;           			                    
        }
        else
        {
            EngPrt_trqLimMech = TRQ_MAX;
		    EngPrt_trqLimMechLead = TRQ_MAX;
   
        }

		EngPrt_trqLimMechCtOff = TRQ_MAX;
			#else
        minmxl_w_msg = _mdimx_u16;
        minmx_w_msg = _mdimx_u16;
			#endif

        CLR_B_nmaxd_msg;
			#if (SY_PTL == 0)
        CLR_B_nmxozwe_msg;
			#endif

												/* Break! */
	}
	else
	{
		/* === block Main === */
        #if (DNMAXHSRCCALCN_SY > 0)
		(_nmot_w = (uint16)Div_limit_s16s8_s16(Epm_nEng, (sint8)2) << 2);
            temp1_U16 = (uint16)SrvB_Min_S32((sint32)(DNMAXH),(sint32)(KLDNMAXH_Get(_nmot_w))); 
        #else
            temp1_U16 = DNMAXH; 
        #endif
        (_nmot_w = (uint16)Div_limit_s16s8_s16(Epm_nEng, (sint8)2) << 2);   
        if (_nmot_w > SrvB_Add_U32U32_U16((uint32)(nsber_w_msg),(uint32)(temp1_U16)))
        {
            SET_B_nmaxd_msg;
        }
        else
        {
            CLR_B_nmaxd_msg;
        }

		/* === block NMXREGL === */

                                    /* kinmx = [0...<4.883 %/(U/min)/s], */
                                    /* 1 inc = 625/2^15 %/(U/min)/s */
                                    /* = [0...<0.04883 %/(U/min)/10ms], */
                                    /* 1 inc = 6.25/2^15 %/(U/min)/10ms */
                                    /* dnsi_w = [8192...<8192 U/min], 1 inc = 0.25 U/min */
        dmnmxi_U32.lng = int_S16U32((Word)(kinmx) << 8, temp_S16,
                                    dmnmxi_U32.wrd.h,dmnmxi_U32.wrd.l, 0, ((Word)INMAXX << 5));
                                    /* dmnmxi_U32 = [0...<100*2^3 %], 1Inc = 100 % / 2^29 */

        dmnmxi_w = (Word)(dmnmxi_U32.lng >> 13);
                                    /* dmnmxi_w = [0...<100 %], 1Inc = 100 % / 2^16 */

                                    /* nmot_w = [0...<16384 U/min], 1 inc = 0.25 U/min */
                                    /* dnsi_w = [-8192...<8192 U/min], 1 inc = 0.25 U/min */
                                    /* nmxpr = [0...<0.78125 %/(U/min)], */
                                    /* 1 inc = 25/2^13 %/(U/min) */
        dmnmxp_w = SrvB_MulShRight16((sint32)(temp_S16),(sint32)(nmxpr),(sint32)(2));
                                    /* dmnmxp_w = [-100...<100 %], 1 inc = 200% / 2^16 */

                                    /* dmnmxi_w = [0...<100 %], 1Inc = 100 % / 2^16 */
                                    /* dmnmxp_w = [-100...<100 %], 1 inc = 200% / 2^16 */
        temp_U16 = SrvB_Add_S32S32_U16((sint32)(dmnmxi_w >> 1),(sint32)(dmnmxp_w));
                                    /* temp_U16 = [0...<200 %], 1 inc = 200% / 2^16 */

        if (temp_U16 > (Word)MAXINT16)
        {
            temp_U16 = (Word)MAXWORD;
        }
        else
        {
            temp_U16 = temp_U16 << 1;
        }
                            /* temp_U16 = [0...<100 %], 1 inc = 100% / 2^16 */

                            /* MDIMX = [0...<100 %], 1 inc = 100% / 2^8 */
        temp2_U16 = (Word)MDIMX << 8;
                            /* temp2_U16 = [0...<100 %], 1 inc = 100% / 2^16 */
        if (!GET_B_nmxred_msg && GETBIT_B(CWNMXMD, 1))
        {
            temp_U16 = temp2_U16;
        }
        else
        {
			if (temp2_U16 < temp_U16)
	        {
    	        temp_U16 = temp2_U16;
        	}
		}

        minmxnc_w = temp_U16; /* minmxnc_w = [0...<100 %], 1Inc= 100 % / 2^16 */

        temp2_U16 = (Word)((temp_S16 < 0) ? -temp_S16 : temp_S16);
        if (temp2_U16 > DNSOZW_Get(gangsist_msg))
        {
            temp2_U16 = (Word)TRUE;
            t_tod_dnsi_w = TVDNOZW;
        }
        else if (t_tod_dnsi_w == 0)
        {
            temp2_U16 = (Word)FALSE;
        }
        else
        {
            temp2_U16 = (Word)TRUE;
            t_tod_dnsi_w--;
        }

        if ((temp2_U16 || GETBIT_B(CWNMXMD, 0)) && !(
  			#if (SY_SCH > 0)
             IgnSys_bSTFIA ||
  			#endif
                           GET_B_nmxred_msg))
        {
  		   #if (SY_PTL > 0)
            temp2_U16 = TRUE;
  		   #else
            SET_B_nmxozwe_msg;
  		   #endif
        }
        else
        {
  		   #if (SY_PTL > 0)
            temp2_U16 = FALSE;
  		   #else
            CLR_B_nmxozwe_msg;
  		   #endif
        }

  	   #if (SY_PTL > 0)
		/* minmxnc_w (temp_U16) = [0..<100 %], 1 Inc. = 100 / 65536 %	*/
		/* fmi2trq_w = [0..<65.535 Nm/%], 1 Inc. = 0.001 Nm/%			*/
		/* EngPrt_trqLimMech* = [0..<3276.7 Nm], 1 Inc. = 0.1 Nm		*/
		/* EngPrt_trqLimMech = minmxnc_w  * fmi2trq_w					*/
		/*       50 Nm       =   50 %     * 1 Nm/%						*/
		/*        500        =   32768    *  1000	/ 65536				*/
		/* Division by 65536 is realized via mul_R16_...				*/
		temp_S16 = (sint16)mul_R16_U16U16_U16(temp_U16, fmi2trq_w_msg);
		EngPrt_trqLimMechLead = temp_S16;

        if (GET_B_nmaxd_msg)
		{
			temp_S16 = 0;
		}
		EngPrt_trqLimMechCtOff = temp_S16;

        if (temp2_U16)
		{
			temp_S16 = (sint16)TRQ_MAX;
		}
		EngPrt_trqLimMech = temp_S16;

  	   #else

        minmxl_w_msg = temp_U16; /* minmxl_w = [0...<100 %], 1Inc = 100 % / 2^16 */

        if (GET_B_nmaxd_msg)
        {
            temp_U16 = (Word)MINWORD;
        }
    	/*  else temp_U16 already contains minmxl_w  */
        minmx_w_msg = temp_U16; /* minmx_w = [0...<100 %], 1Inc = 100 % / 2^16 */
  	   #endif
    }
	#else /* !(MDG1MSGCNCPT_SC) */
	if (! GET_B_nmax)
    {
		t_tod_dnsi_w = 0;
		minmxnc_w = _mdimx_u16;

			#if (SY_PTL > 0)
        if (GETBIT_B(CWNMXMD, 7))
        {
            EngPrt_trqLimMech = (sint16)mul_R16_U16U16_U16(_mdimx_u16, fmi2trq_w);
            EngPrt_trqLimMechLead = EngPrt_trqLimMech;           			                    
        }
        else
        {
            EngPrt_trqLimMech = TRQ_MAX;
		    EngPrt_trqLimMechLead = TRQ_MAX;
   
        }

		EngPrt_trqLimMechCtOff = TRQ_MAX;
			#else
        minmxl_w = _mdimx_u16;
        minmx_w = _mdimx_u16;
			#endif

        CLR_B_nmaxd;
			#if (SY_PTL == 0)
        CLR_B_nmxozwe;
			#endif

												/* Break! */
	}
	else
	{
		/* === block Main === */
        #if (DNMAXHSRCCALCN_SY > 0)
		    temp1_U16 = (uint16)SrvB_Min_S32((sint32)(DNMAXH),(sint32)(KLDNMAXH_Get(nmot_w))); 
        #else
            temp1_U16 = DNMAXH; 
        #endif
           
        if (nmot_w > SrvB_Add_U32U32_U16((uint32)(nsber_w),(uint32)(temp1_U16)))
        {
            SET_B_nmaxd;
        }
        else
        {
            CLR_B_nmaxd;
        }

		/* === block NMXREGL === */

                                    /* kinmx = [0...<4.883 %/(U/min)/s], */
                                    /* 1 inc = 625/2^15 %/(U/min)/s */
                                    /* = [0...<0.04883 %/(U/min)/10ms], */
                                    /* 1 inc = 6.25/2^15 %/(U/min)/10ms */
                                    /* dnsi_w = [8192...<8192 U/min], 1 inc = 0.25 U/min */
        dmnmxi_U32.lng = int_S16U32((Word)(kinmx) << 8, temp_S16,
                                    dmnmxi_U32.wrd.h,dmnmxi_U32.wrd.l, 0, ((Word)INMAXX << 5));
                                    /* dmnmxi_U32 = [0...<100*2^3 %], 1Inc = 100 % / 2^29 */

        dmnmxi_w = (Word)(dmnmxi_U32.lng >> 13);
                                    /* dmnmxi_w = [0...<100 %], 1Inc = 100 % / 2^16 */

                                    /* nmot_w = [0...<16384 U/min], 1 inc = 0.25 U/min */
                                    /* dnsi_w = [-8192...<8192 U/min], 1 inc = 0.25 U/min */
                                    /* nmxpr = [0...<0.78125 %/(U/min)], */
                                    /* 1 inc = 25/2^13 %/(U/min) */
        dmnmxp_w = SrvB_MulShRight16((sint32)(temp_S16),(sint32)(nmxpr),(sint32)(2));
                                    /* dmnmxp_w = [-100...<100 %], 1 inc = 200% / 2^16 */

                                    /* dmnmxi_w = [0...<100 %], 1Inc = 100 % / 2^16 */
                                    /* dmnmxp_w = [-100...<100 %], 1 inc = 200% / 2^16 */
        temp_U16 = SrvB_Add_S32S32_U16((sint32)(dmnmxi_w >> 1),(sint32)(dmnmxp_w));
                                    /* temp_U16 = [0...<200 %], 1 inc = 200% / 2^16 */

        if (temp_U16 > (Word)MAXINT16)
        {
            temp_U16 = (Word)MAXWORD;
        }
        else
        {
            temp_U16 = temp_U16 << 1;
        }
                            /* temp_U16 = [0...<100 %], 1 inc = 100% / 2^16 */

                            /* MDIMX = [0...<100 %], 1 inc = 100% / 2^8 */
        temp2_U16 = (Word)MDIMX << 8;
                            /* temp2_U16 = [0...<100 %], 1 inc = 100% / 2^16 */
        if (!GET_B_nmxred && GETBIT_B(CWNMXMD, 1))
        {
            temp_U16 = temp2_U16;
        }
        else
        {
			if (temp2_U16 < temp_U16)
	        {
    	        temp_U16 = temp2_U16;
        	}
		}

        minmxnc_w = temp_U16; /* minmxnc_w = [0...<100 %], 1Inc= 100 % / 2^16 */

        temp2_U16 = (Word)((temp_S16 < 0) ? -temp_S16 : temp_S16);
        if (temp2_U16 > DNSOZW_Get(gangsist))
        {
            temp2_U16 = (Word)TRUE;
            t_tod_dnsi_w = TVDNOZW;
        }
        else if (t_tod_dnsi_w == 0)
        {
            temp2_U16 = (Word)FALSE;
        }
        else
        {
            temp2_U16 = (Word)TRUE;
            t_tod_dnsi_w--;
        }

        if ((temp2_U16 || GETBIT_B(CWNMXMD, 0)) && !(
  			#if (SY_SCH > 0)
             GET_B_mdkg ||
  			#endif
                           GET_B_nmxred))
        {
  		   #if (SY_PTL > 0)
            temp2_U16 = TRUE;
  		   #else
            SET_B_nmxozwe;
  		   #endif
        }
        else
        {
  		   #if (SY_PTL > 0)
            temp2_U16 = FALSE;
  		   #else
            CLR_B_nmxozwe;
  		   #endif
        }

  	   #if (SY_PTL > 0)
		/* minmxnc_w (temp_U16) = [0..<100 %], 1 Inc. = 100 / 65536 %	*/
		/* fmi2trq_w = [0..<65.535 Nm/%], 1 Inc. = 0.001 Nm/%			*/
		/* EngPrt_trqLimMech* = [0..<3276.7 Nm], 1 Inc. = 0.1 Nm		*/
		/* EngPrt_trqLimMech = minmxnc_w  * fmi2trq_w					*/
		/*       50 Nm       =   50 %     * 1 Nm/%						*/
		/*        500        =   32768    *  1000	/ 65536				*/
		/* Division by 65536 is realized via mul_R16_...				*/
		temp_S16 = (sint16)mul_R16_U16U16_U16(temp_U16, fmi2trq_w);
		EngPrt_trqLimMechLead = temp_S16;

        if (GET_B_nmaxd)
		{
			temp_S16 = 0;
		}
		EngPrt_trqLimMechCtOff = temp_S16;

        if (temp2_U16)
		{
			temp_S16 = (sint16)TRQ_MAX;
		}
		EngPrt_trqLimMech = temp_S16;

  	   #else

        minmxl_w = temp_U16; /* minmxl_w = [0...<100 %], 1Inc = 100 % / 2^16 */

        if (GET_B_nmaxd)
        {
            temp_U16 = (Word)MINWORD;
        }
    	/*  else temp_U16 already contains minmxl_w  */
        minmx_w = temp_U16; /* minmx_w = [0...<100 %], 1Inc = 100 % / 2^16 */
  	   #endif
    }
	#endif
  }
 
}
#define STOP_SECTION_Task_rProc_10ms
#include "pragma.h"


/****************************************************************
process: NMAXMD_50ms
purpose:
****************************************************************/

#define START_SECTION_Task_rProc_50ms
#include "pragma.h"
void NMAXMD_Proc_50ms(void)
{
 if (SyC_stSub == SYC_PREDRIVE)
  {
    /* If-block: sequence call #1/Then #1  */
    return;
  }
  else
  {
    /* If-block: sequence call #1/Else #1  */
    if (SyC_stSub == SYC_POSTDRIVE)
    {
      /* If-block: sequence call #1/Else #1/Then #1  */
      return;
    }                           /* end if */
  }
 {

/******************************************************************************/
/*                                  nmxregl                                   */
/******************************************************************************/

#if (SY_NMAXR == 0)
#if (MDG1MSGCNCPT_SC)
	nsber = (Byte)(nsber_w_msg >> 8);
	SNS04MDUB_Search(&SNS04MDUB_result, nsber);
	SGAI09MDSB_Search(&SGAI09MDSB_result, gangsist_msg);    	
#else	
    nsber = (Byte)(nsber_w >> 8);
	SNS04MDUB_Search(&SNS04MDUB_result, nsber);
	SGAI09MDSB_Search(&SGAI09MDSB_result, gangsist);    	
#endif
                                    /* KFNMAXKI = [0...<4.883 %/(U/min)/s], */
                                    /* 1 inc = 625/2^15 %/(U/min)/s */
	(kinmx = KFNMAXKI_Get(&SNS04MDUB_result, &SGAI09MDSB_result));
                                    /* kinmx = [0...<4.883 %/(U/min)/s], */
                                    /* 1 inc = 625/2^15 %/(U/min)/s */
                                    /* KFNMAXKP = [0...<0.78125 %/(U/min)], */
                                    /* 1 inc = 200/2^16 %/(U/min) */
    (nmxpr = KFNMAXKP_Get(&SNS04MDUB_result, &SGAI09MDSB_result));
                                    /* nmxpr = [0...<0.78125 %/(U/min)], */
                                    /* 1 inc = 25/2^13 %/(U/min) */
#else
	uint8 tmp1_u8, tmp2_u8;
	#if (MDG1MSGCNCPT_SC)
	if (ThrVlv_flgReqFuCutOffB1 || ThrVlv_flgLimpModeB1)
	{
		tmp1_u8 = KINMAXNL;
		tmp2_u8 = NMAXPNL;
	}
	else
	{
		tmp1_u8 = NMXKI;
		tmp2_u8 = NMXKP;
	}
	#else
	if (GET_B_dkpu || GET_B_dknolu)
	{
		tmp1_u8 = KINMAXNL;
		tmp2_u8 = NMAXPNL;
	}
	else
	{
		tmp1_u8 = NMXKI;
		tmp2_u8 = NMXKP;
	}

    kinmx = tmp1_u8;
    nmxpr = tmp2_u8;
#endif	
#endif
 }
 
}
#define STOP_SECTION_Task_rProc_50ms
#include "pragma.h"
/*{processes...}*/
