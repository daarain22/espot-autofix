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


#define     DMDSV_ModId                /* module identifier */

/* Include Headerfiles                                                  */
/* ===================                                                  */


#include PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include "dsm.h"
#include "syc.h"
#include   "misfdet.h"
#include <dmdsv.d>
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */

/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

#ifndef MISFDET_FLTTYPSPLT_SC
    #error >>>> 'MISFDET_FLTTYPSPLT_SC' not defined!
#endif

#ifndef SY_BDE
    #error >>>> 'SY_BDE' not defined!
#endif

#ifndef SY_DMDZAG
    #error >>>> 'SY_DMDZAG' not defined!
#endif

#ifndef SY_INI_OBD
    #error >>>> 'SY_INI_OBD' not defined!
#elif (SY_INI_OBD != 5)
    #error >>>> Function DMDSV needs 'SY_INI_OBD' == 5!
#endif

#ifndef SY_NG
    #error >>>> 'SY_NG' not defined!
#endif

#ifndef ECUNUM_SY
    #error >>>> 'ECUNUM_SY' not defined!
#endif

#ifndef SY_DMDCYLID
    #error >>>> 'SY_DMDCYLID' not defined!
#endif



#if ( (SY_BDE > 0) && (SY_DMDZAG !=1) && (ECUNUM_SY > 1) )
  #ifndef SY_ZZSG
      #error >>>> 'SY_ZZSG' not defined!
  #endif
#endif

/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                     */

#define _10PERCENT 6554     /* 10% von 65536  */
#define HALFUINT16 0x7FFF   /* 0.5 threshold for nachk_w */

void dmdsv_ini(void);
void dmdsv_firstsyn(void);
void dmdsv_syn(void);
#if ( (SY_BDE > 0) && (SY_DMDZAG !=1) && (ECUNUM_SY > 1) )
void dmdsv_100ms(void);
#endif
void dmdsv_Proc_DSM_Clear(void);

static void clear_mode(void);	
INLINE_FUNCTION uint16 adrax0b_calc(uint8 zyl_idx);


/************************************************************************/
/* process: dmdsv_ini													*/
/* purpose: Initialize adress table mean value	misfire and counter		*/
/************************************************************************/
#define START_SECTION_Task_rini
#include "pragma.h"
void    dmdsv_ini(void)
{
	uint8 zylidx;
	/********************************************************************/
	/*  block : dmdsv-init 												*/
	/********************************************************************/

	/* Condition SY_INI_OBD is checked once in the header ! */
#if (ECUNUM_SY > 1)
    if (!GET_B_masterhw && GET_B_cdmd)
#else
    if (GET_B_cdmd)
#endif
    {
        tidsupport = DTR_CTL_NORMAL;
    }
	else
	{
	    tidsupport = DTR_CTL_INVISIBLE;
	}

	/* Condition SY_INI_OBD is checked once in the header ! */
	if(!GET_B_svini)
	{
		SET_B_svini;

		/****************************************************************/
		/*  block : dmdsv-init-t6mmva-mfewma							*/
		/****************************************************************/

	   	for(zylidx = 0;zylidx < MISFDET_NUMCYLENG_SC;zylidx++)
	   	{
	   	  	if (GET_B_ctrvalid && !GET_B_ClrReq_dmdsv_syn)
	   	  	{
				t6mmva[zylidx] = adrax0b_calc(zylidx);
				DSM_RepTstRslt(DSM_DTRArray(DTR_OBDMID_a2_TID_0b,zylidx),(sint32)t6mmva[zylidx],(sint32)MAXWORD,(sint32)MINWORD,tidsupport);
			}
		}
		/****************************************************************/
	}
}
#define STOP_SECTION_Task_rini
#include "pragma.h"


/************************************************************************/
/* process: dmdsv_firstsyn(void)                                          */
/* purpose:															    */
/************************************************************************/

#define START_SECTION_Task_rfirstsyn
#include "pragma.h"
void dmdsv_firstsyn(void)
{
	uint8 zylidx;
	
	/********************************************************************/
	/*  block : dmdsv-init 											    */
	/********************************************************************/
	if (GET_B_svini)									/* 1/firstsyn */
	{
		CLR_B_svini;		  							/* 1 of 1/firstsyn */
		/****************************************************************/
		/*  block : dmdsv-reset-t6vax0c-mfcounter						*/
		/****************************************************************/
    	for(zylidx = 0;zylidx < MISFDET_NUMCYLENG_SC;zylidx++)
    	{
    		t6mvc[zylidx]   = MINWORD;
            DSM_RepTstRslt(DSM_DTRArray(DTR_OBDMID_a2_TID_0c,zylidx),(sint32)t6mvc[zylidx],(sint32)MAXWORD,(sint32)MINWORD,DTR_CTL_RESET);
	    }
    	CLR_B_ctrvalid;
    	SET_B_dmdsvclr;
    }
}
#define STOP_SECTION_Task_rfirstsyn
#include "pragma.h"

/************************************************************************/
/* process: dmdsv_syn													*/
/* purpose: in the first run reset counters, later count misfire 		*/
/************************************************************************/
#define START_SECTION_Task_rsyn
#include "pragma.h"
void    dmdsv_syn(void)
{ 
	uint8 zylidx;
	if(GET_B_ClrReq_dmdsv_syn)
	{
		CLR_B_ctrvalid;
		SET_B_dmdsvclr;
		CLR_B_ClrReq_dmdsv_syn;
	}
	
	if(GET_B_ClrReq_dmdsv_syn_100ms)
	{
		#if (ECUNUM_SY > 1)
			if (!GET_B_masterhw && GET_B_cdmd)
		#else
			if (GET_B_cdmd)
		#endif
			{
				tidsupport = DTR_CTL_NORMAL;
			}
			else
			{
				tidsupport = DTR_CTL_INVISIBLE;
			}
		
		CLR_B_ClrReq_dmdsv_syn_100ms ;
	}
	/********************************************************************/
	/*  block : dmdsv-main 											    */
	/********************************************************************/
#if (ECUNUM_SY > 1)
    if (!GET_B_masterhw && !GET_B_mdstop)
#else
    if (!GET_B_mdstop)
#endif
	{
		if (GET_B_dmdsvclr && !GET_B_milstp)
		{
		/****************************************************************/
		/*  block : dmdsv-reset-t6vax0c-limits							*/
		/****************************************************************/
			CLR_B_dmdsvclr;
			SET_B_ctrvalid;
			for(zylidx = 0;zylidx < MISFDET_NUMCYLENG_SC;zylidx++)
			{
				#if ( (ECUNUM_SY > 1) && ((MISFDET_CYLSELVDI_SC > 0) ||(SY_BDE > 0) && (SY_DMDZAG !=1)))
					if (GETBIT_W((uint16)SY_ZZSG,zzyllfb) 
				#if (MISFDET_CYLSELVDI_SC == 0)			
					|| (!GETBIT_B(KW_CWSTPCNF2, 1)) 
				#endif
						)  /* count only Slave cylinders here */
					{
						if(GET_B_ClrReq_dmdsv_syn_firstsyn_100)
						{ 
							t6mvc[zylidx]   = MINWORD;
							CLR_B_ClrReq_dmdsv_syn_firstsyn_100;
						}
					}	
				#endif
				DSM_RepTstRslt(DSM_DTRArray(DTR_OBDMID_a2_TID_0c,zylidx),(sint32)t6mvc[zylidx],(sint32)MAXWORD,(sint32)MINWORD,tidsupport);
			}
		}
		/****************************************************************/
		/*  block : dmdsv-count-misfire									*/
		/****************************************************************/
		if( GET_B_cntmde
#if ( (SY_BDE > 0) && (SY_DMDZAG !=1) && (ECUNUM_SY > 1) )
            && (!GETBIT_B(KW_CWSTPCNF2, 1) || GETBIT_W((uint16)SY_ZZSG,zzyllfb) )  /* count only Slave cylinders here */
#endif
            )
		{
			if (t6mvc[zzyllfb] < MAXWORD)
			{
				(t6mvc[zzyllfb])++;
				DSM_RepTstRslt(DSM_DTRArray(DTR_OBDMID_a2_TID_0c,zzyllfb),(sint32)t6mvc[zzyllfb],(sint32)MAXWORD,(sint32)MINWORD,tidsupport);
			}
		}
	#if (SY_DMDCYLID > 0)
		if(flgcyldeact != flgcyldeact_old_DMDSV)
		{
			uint16 cyl_idx;
			for(cyl_idx=0; cyl_idx < MISFDET_NUMCYLENG_SC; cyl_idx++)
			{

				if(GETBIT_W( ((flgcyldeact^flgcyldeact_old_DMDSV) & flgcyldeact) ,cyl_idx))
				{
					t6mvc[cyl_idx] = AddU16(t6mvc[cyl_idx], zmsfzabg_w[cyl_idx]);
					DSM_RepTstRslt(DSM_DTRArray(DTR_OBDMID_a2_TID_0c,cyl_idx),(sint32)t6mvc[cyl_idx],(sint32)MAXWORD,(sint32)MINWORD,tidsupport);
				}					

			}
		}
	}
	flgcyldeact_old_DMDSV = flgcyldeact;
	#else	
	}
	#endif
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"


#if ( (ECUNUM_SY > 1) && ((MISFDET_CYLSELVDI_SC > 0) ||(SY_BDE > 0) && (SY_DMDZAG !=1)))
#define START_SECTION_Task_r100ms
#include "pragma.h"
void dmdsv_100ms(void)
{
	if(GET_B_ClrReq_dmdsv_syn_100ms)
	{
		#if (ECUNUM_SY > 1)
			if (!GET_B_masterhw && GET_B_cdmd)
		#else
			if (GET_B_cdmd)
		#endif
			{
				tidsupport = DTR_CTL_NORMAL;
			}
			else
			{
				tidsupport = DTR_CTL_INVISIBLE;
			}
		
		CLR_B_ClrReq_dmdsv_syn_100ms;
	}
	
	if( !GET_B_masterhw 
		#if (MISFDET_CYLSELVDI_SC == 0)
			&& GETBIT_B(KW_CWSTPCNF2, 1)
		#endif
			)
	    {
    	    uint8 i;
        	for(i=0u; i< MISFDET_NUMCYLENG_SC; i++)
	        {
    	        if( !GETBIT_W((uint16)SY_ZZSG,i) && (dfzContc[MisfDet_Cyl2EcuCyl[i]] > 0) )    /* count Master cylinders here */
        	    {
            	    uint32 temp;
					if(GET_B_ClrReq_dmdsv_syn_firstsyn_100)
					{ 
						t6mvc[i]   = MINWORD;
						CLR_B_ClrReq_dmdsv_syn_firstsyn_100;
					}
                	temp = (uint32)t6mvc[i] + (uint32)dfzContc[MisfDet_Cyl2EcuCyl[i]] ;
	                if ( temp >= MAXWORD)
    				{
        				t6mvc[i] = MAXWORD;
            	    }
                	else
	                {
    					t6mvc[i] = (uint16)temp;
        	        }
            	    DSM_RepTstRslt(DSM_DTRArray(DTR_OBDMID_a2_TID_0c,i),(sint32)t6mvc[i],(sint32)MAXWORD,(sint32)MINWORD,tidsupport);
	            }
    	    }
	    }
	
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"
#endif

/************************************************************************/
/* process: dmdsv_fcmclr												*/
/* purpose: Clear mean value und misfire counter						*/
/************************************************************************/
#define START_SECTION_Task_rfcmclr
#include "pragma.h"
void dmdsv_Proc_DSM_Clear(void)
{
#if(MISFDET_FLTTYPSPLT_SC == 0)
    uint8 i;
	/* 1/fcmclr: Condition SY_INI_OBD is checked once in the header ! */
  #if(SY_NG < 2)
    if (DFES_DFCClrRequest(DFC_MD))        /* reset DMD values if any B_clmdx is set */
  #else
	if (DFES_DFCClrRequest(DFC_MDBZ) || DFES_DFCClrRequest(DFC_MDG) )        /* reset DMD values if any B_clmdx is set */
  #endif
    {
		clear_mode();
	}
  	else
	{
		for(i=0;i< MISFDET_NUMCYLENG_SC;i++)
		{
  #if(SY_NG < 2)
		    if( DFES_DFCClrRequest(DSM_DFCArray(DFC_MDCyl,i)) )
  #else
			if( DFES_DFCClrRequest(DSM_DFCArray(DFC_MDBZCyl,i)) ||
				     DFES_DFCClrRequest(DSM_DFCArray(DFC_MDGCyl,i)))
  #endif
            {
				clear_mode();
				break;
			}
		}
	}
#else /* #if(MISFDET_FLTTYPSPLT_SC == 0) */
    clear_mode();   /* no DFC specific fcmclr for MISFDET_FLTTYPSPLT_SC > 0*/
#endif /* #if(MISFDET_FLTTYPSPLT_SC == 0) */
}
#define STOP_SECTION_Task_rfcmclr
#include "pragma.h"


/************************************************************************/
/* purpose: clear counters and mean values   							*/
/************************************************************************/

#define START_SECTION_Task_rfcmclr
#include "pragma.h"
static void clear_mode(void)
{
	uint8 zylidx;
	/********************************************************************/
	/*  block : dmdsv-clear_mode06_a2_ad							    */
	/********************************************************************/
	SET_B_ClrReq_dmdsv_syn;
	SET_B_ClrReq_dmdsv_syn_100ms;
	SET_B_ClrReq_dmdsv_syn_firstsyn_100;
	for(zylidx = 0;zylidx < MISFDET_NUMCYLENG_SC;zylidx++)
		{
			t6mmva[zylidx]  = MINWORD;
			nachk_w[zylidx] = 0;
		}
	/********************************************************************/
}
#define STOP_SECTION_Task_rfcmclr
#include "pragma.h"

/************************************************************************/
/* purpose: Implement module-specific rounding lowpass					*/
/************************************************************************/

#define START_SECTION_Task_rini
#include "pragma.h"
INLINE_FUNCTION uint16 adrax0b_calc(uint8 zyl_idx)
{
	uint16 temp_U16 = t6mmva[zyl_idx];
	uint32 temp_U32;

	/* Correct rounding */
	if((nachk_w[zyl_idx] > HALFUINT16) && (temp_U16 > 0))
	{
		temp_U16--;
	}

	/* Init "filter memory" */
	temp_U32 = ((uint32)temp_U16 << 16) + (uint32)nachk_w[zyl_idx];

    /* Compute new value */
	if(t6mvc[zyl_idx] > temp_U16)
	{
		temp_U32 += (uint32)((t6mvc[zyl_idx] - temp_U16) * _10PERCENT);
	}
	else if(t6mvc[zyl_idx] < temp_U16)
	{
		temp_U32 -= (uint32)((temp_U16 - t6mvc[zyl_idx]) * _10PERCENT);
	}
	else
	{
		/* Apply filtering factor on the nachk */
		temp_U32 &= MAXWORD;
		temp_U32 *= MAXWORD - _10PERCENT;
		temp_U32 = (temp_U32 >> 16) + ((uint32)temp_U16 << 16);
	}

	/* Save nachk */
	nachk_w[zyl_idx] = (uint16)(temp_U32 & MAXWORD);

	/* Perform rouding */
	if((nachk_w[zyl_idx] > HALFUINT16) && (temp_U32 < ((uint32)MAXWORD << 16)))
	{
		temp_U32 += 1 << 16;
	}

	return (uint16)(temp_U32 >> 16);
}
#define STOP_SECTION_Task_rini
#include "pragma.h"

