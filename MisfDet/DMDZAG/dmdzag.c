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

#define DMDZAG_ModId		/* module identifier */

/* Include Header files													  */
/* ====================	                                                  */

#include PROJECT_H					/* project specific header file       */

#include    "misfdet.h"

#include    "syc.h"
#include <dmdzag.d>

#ifndef SY_ZAGPATTERNMX
    #error >>>> 'SY_ZAGPATTERNMX' not defined!
#endif
#ifndef SY_DMDZAG
  #error >>>> 'SY_DMDZAG' undefined!
#endif
#ifndef SY_DMDCYLID
    #error >>>> 'SY_DMDCYLID' not defined!
#endif
#ifndef SY_BDE
    #error >>>> 'SY_BDE' not defined!
#endif
#ifndef SY_GDIPFI
    #error >>>> 'SY_GDIPFI' not defined!
#endif

#ifndef SY_HMB
    #error >>>> 'SY_HMB' not defined!
#endif
#ifndef SY_HMBMBA
  #error >>>> 'SY_HMBMBA' undefined!
#endif
#ifdef SY_HMB
  #ifdef SY_HMBMBA
    #if ( (SY_HMB > 0) && (SY_HMBMBA > 0) )
      #error >>>> no support for '(SY_HMB > 0) && (SY_HMBMBA > 0)!'
    #endif
  #endif
#endif
#ifdef SY_HMBMBA
  #if ( (SY_HMBMBA > 0) )
    #ifndef CDAWOSWILVLV_SC
      #error >>>> for '(SY_HMBMBA > 0) the CDAWOSWILVLV_SC' not defined!
    #endif
  #endif
#endif
#if ((SY_DMDZAG==1) && (SY_GDIPFI > 0))
	#error >>>> 'SY_DMDZAG = 1' --> no specific functionality of %DMDZAG for dual injection systems (GDI and PFI) !
#endif

#if ((SY_DMDCYLID > 0) && (SY_DMDZAG != 2))
    #error >>>> 'SY_DMDZAG' has to equal 2 for active testing functionality
#endif    
#define _600MSEC 3
#if (ECUNUM_SY == 2)
    #define _ZZYL_   zzylint
    #define _ZZYLH_  zzylhint
	#define _ZZYLTEST_ (GET_B_masterhw ? zmstestcylidxRx:zmstestcylidx)
	#define _GET_B_TstMisfDD_	(GET_B_masterhw ? GET_B_TstMisfDDRx:GET_B_TstMisfDD)
#else
    #define _ZZYL_   Epm_ctCyl
    #define _ZZYLH_  zzylh
	#define _ZZYLTEST_ zmstestcylidx
	#define	_GET_B_TstMisfDD_ GET_B_TstMisfDD
#endif
#if ((SY_BDE > 0) && (SY_GDIPFI == 0))
    #define _ZZYLINJ_   _ZZYLH_
#else
    #define _ZZYLINJ_   _ZZYL_    
#endif

#if (SY_GDIPFI > 0)
	#define SYNCDELAY SY_ZYLOFFH
	static uint16 delay_array[SYNCDELAY];	
	static uint8 write_idx;
	static uint16 flgstinjgdi_w;	
#endif

#if(SY_DMDZAG > 0)
    static uint8 B_synchro_alive;
    static uint8 synchro_alive_cntr;
    static sint8 zag_timeout_cntr;
	static uint16 spacecnt_tmp;
    uint32 zag_random(uint16 mean, uint16 span);
#endif

/*** Prototypes for classes used in Modul DMDZAG_IMPL ***/
void dmdzag_syn (void);
void dmdzag_200ms (void);
/**********************************************************************************************/

/**********************************************************************************************/
#define START_SECTION_Task_rsyn
#include "pragma.h"

void dmdzag_syn (void)
{
#if(SY_DMDZAG > 0)
    uint32 delay_B_mdzag;
    uint16 flgstloc_w = 0;
    bool   _bTemp;
	#if (SY_HMBMBA > 0)
		bool _MBAInstRun;
	#endif
	#if (ECUNUM_SY == 2)
		uint8 zyl_idx;
	#endif

    B_synchro_alive = 1;
    if(synchro_alive_cntr < 255)
    {
        synchro_alive_cntr++;
    }

    if(GET_MisfDet_flgZagTrg)
    {
        SET_MisfDet_flgZagEnaTrg;
    }

#if (ECUNUM_SY == 2)
    zzylint = (zzyldmd+MisfDet_cylCor) % MISFDET_NUMCYLENG_SC;
    #if ((SY_BDE > 0) && (SY_GDIPFI == 0))
    zzylhint = (zzylint+2*SY_ZYLOFFH) % MISFDET_NUMCYLENG_SC;
    #endif
#endif
  #if ((SY_BDE > 0) && (SY_GDIPFI == 0) && (SY_DMDZAG == 2))
    if(!GETBIT_B(KW_CWDMDZAG,1))
    {
        /* For a new multiple injection complex driver zzylh should be used instead of Epm_ctCyl */
        zzylzag =  _ZZYLH_;
        delay_B_mdzag = 0;
    }
    else
  #endif
    {
        zzylzag =  _ZZYL_;
        delay_B_mdzag = MISFDET_NUMCYLENG_SC;
    }


    if((zzylzag == 0) && (synchro_alive_cntr >= MISFDET_NUMCYLENG_SC))
    {
        SET_B_2ndKamshftAftrStrt;
    }
	
	#if (SY_HMBMBA > 0)
	_MBAInstRun = (bool)( 	(GET_B_mbahw && (GETBIT_B(KW_CWDMDZAGMBA,0))) ||
							(!GET_B_mbahw && (GETBIT_B(KW_CWDMDZAGMBA,1))));
	
        _bTemp = (bool)(GETBIT_B(KW_ZAGRUN,0) || (GET_B_mbarmpa && _MBAInstRun));
    #else
        _bTemp = (bool)(GETBIT_B(KW_ZAGRUN,0));
    #endif
    if ( GET_B_zagena && _bTemp )
   	{
        if(!GET_B_zagrun_old && (zzylzag == 0) && GET_B_2ndKamshftAftrStrt)
        {
            mfpattidx = 0;
            SET_B_zagrun;
            CLR_B_modactiv;
            SET_B_zagrun_old;
        }
    }
    else
    {
        CLR_B_zagrun;
        CLR_B_zagrun_old;
    }

    if( GET_B_zagena && ((!GET_B_milstp) || (!GETBIT_B(KW_CWDMDZAG,6)))
         && (GET_MisfDet_flgZagEnaTrg || (!GETBIT_B(KW_CWDMDZAG,5))))
    {
        if(!GET_B_modactiv)
        {
            mfmodus_w = (MISFPATTRN(0,mfpattidx));  /**********************************************/
            if(mfmodus_w == 0)                      /* init all variables from table for new mode */
            {                                       /**********************************************/
                CLR_B_zagrun;
                CLR_MisfDet_flgZagEnaTrg;
            }
            SET_B_modactiv;

            if(mfmodus_w == -1)
            {
                mfpattidx  = 0;
                misfcnt_w  = 0;
                pausecnt_w = 0;
                flgst_w    = 0;
                CLR_MisfDet_flgZagEnaTrg;
            }
            else
            {
                misfcnt_w  = (uint16)(MISFPATTRN(1,mfpattidx));
                spacecnt_w = (uint16)(MISFPATTRN(2,mfpattidx));
				spacecnt_tmp = spacecnt_w;
                spacecnt_cpy = 0;
                pausecnt_w = (uint16)(MISFPATTRN(3,mfpattidx));
                misfmask = (mfmodus_w == 10002) ? 1u : (uint16)mfmodus_w;
                mfpattidx = (mfpattidx == (SY_ZAGPATTERNMX-1)) ? 0 : (mfpattidx+1);
            }
        }

        if(GET_B_zagrun)
        {
            if(misfcnt_w > 0)
            {
                if(mfmodus_w == 10001)                      /***********************/
                {                                           /* single misfire mode */
                    CLRBIT_W(flgst_w,zzylzag);
                    #if (SY_HMB > 0)
		            if(!(GET_IgnSys_bHEMNxtCmb && GETBIT_B(zzhmb,zzylzag)))
                    #endif
                    #if(SY_HMBMBA > 0)
                    if (!(
                        #if (CDAWOSWILVLV_SC > 0)
                        GET_B_mbeasy  
                        #else
                        GET_B_mbav 
                        #endif
                        && GETBIT_W(zzmba_w,zzylzag)))
                    #endif
                    {
                    if(spacecnt_cpy == 0)                   /***********************/
                    {
                        SETBIT_W(flgst_w,zzylzag);
                        if(KW_SPANSINGLERAND != 0)
                        {
                            spacecnt_w = zag_random(spacecnt_tmp, KW_SPANSINGLERAND);
                        }
                        spacecnt_cpy = spacecnt_w;
                    }
                    else
                    {
                        spacecnt_cpy--;
                        if( (spacecnt_w - spacecnt_cpy) == MISFDET_NUMCYLENG_SC)
                        {
                            flgst_w = 0;
                            misfcnt_w--;
                            }
                        }
                    }
                }
                else
                {
                    if(mfmodus_w == 10002)                  /****************************************/
                    {                                       /* permanent misfire on single cylinder */
                        if(spacecnt_cpy == 0)               /****************************************/
                        {
                            flgst_w = misfmask;
                            misfmask <<= 1;
                            misfcnt_cpy = misfcnt_w;
                            spacecnt_cpy = spacecnt_w;
                        }
                        if(misfcnt_cpy > 0)
                        {
                            if(zzylzag == (MISFDET_NUMCYLENG_SC-1))
                            {
                                misfcnt_cpy--;
                            }
                        }
                        else
                        {
                            spacecnt_cpy--;
                            if( (spacecnt_w - spacecnt_cpy) == MISFDET_NUMCYLENG_SC)
                            {
                                flgst_w = 0;
                                if( misfmask >= (1<<MISFDET_NUMCYLENG_SC) )
                                {
                                    misfcnt_w = 0;
                                }
                            }
                        }
                    }
                    else                                    /*****************************************/
                    {                                       /* permanent misfire on cylinder pattern */
                        if(spacecnt_cpy == 0)               /*****************************************/
                        {
                            flgst_w = misfmask;
                            misfcnt_cpy = misfcnt_w;
                            spacecnt_cpy = MISFDET_NUMCYLENG_SC;
                        }
                        if(misfcnt_cpy > 0)
                        {
                            if(zzylzag == (MISFDET_NUMCYLENG_SC-1))
                            {
                                misfcnt_cpy--;
                            }
                        }
                        else
                        {
                            spacecnt_cpy--;
                            if( spacecnt_cpy == 0)
                            {
                                flgst_w = 0;
                                misfcnt_w = 0;
                            }
                        }
                    }
                }
            }
            else    /* if(misfcnt_w > 0) */
            {
                if(pausecnt_w > 0)                          /***********************/
                {                                           /* pause between modes */
                    pausecnt_w--;                           /***********************/
                }
                PUT_B_modactiv(pausecnt_w != 0);
            }

            flgmdzag_del <<= 1;
            PUTBIT_W(flgmdzag_del,0,GETBIT_W(flgst_w,_ZZYL_)); /* for B_mdzag is synchronised to Epm_ctCyl, Epm_ctCyl must be used ! */
            PUT_B_mdzag(GETBIT_W(flgmdzag_del, delay_B_mdzag));

        #if (ECUNUM_SY > 1)
		    flgstloc_w = 0;
		    for (zyl_idx = 0; zyl_idx < MISFDET_NUMCYLENG_SC; zyl_idx++)
		    {
                if(GET_B_masterhw != GETBIT_W((uint16) SY_ZZSG, zyl_idx))
                {
                    PUTBIT_W( flgstloc_w,MisfDet_Cyl2EcuCyl[zyl_idx],GETBIT_W( flgst_w,zyl_idx ));
                }
            }
	    #else
		    flgstloc_w = flgst_w;
	    #endif

            if(GETBIT_B(KW_CWDMDZAG,1))
            {
                flgstign_w = flgstloc_w;
                #if ((SY_GDIPFI > 0) && (SY_DMDZAG > 1))
                flgstinjpfi_w = 0;
				flgstinjgdi_w = 0;
                #endif
                flgstinj_w = 0;


            }
            else
            {
				flgstign_w = 0;

			#if ((SY_GDIPFI > 0) && (SY_DMDZAG > 1))			/****************************************************************************************/
				flgstinjgdi_w = (flgstloc_w & (~CWDMDZAGGDI));		/* path individual flagword for stimulated injection misfires in dual injection systems */
				flgstinjpfi_w = (flgstloc_w & (~CWDMDZAGPFI));  /****************************************************************************************/



			#else
				flgstinj_w = flgstloc_w;
			#endif
            }
        }
        else    /* if(GET_B_zagrun) */
        {
            flgstign_w = 0;
            flgstinj_w = 0;

			#if ((SY_GDIPFI > 0) && (SY_DMDZAG > 1))
			flgstinjpfi_w = 0;
			flgstinjgdi_w = 0;
			#endif

            flgmdzag_del = 0;
            CLR_B_mdzag;
        }
    }
    else      /* if(GET_B_zagena) */
    {
        flgstign_w = 0;

		#if ((SY_GDIPFI > 0) && (SY_DMDZAG > 1))
		flgstinjpfi_w = 0;
		flgstinjgdi_w = 0;
		#endif
		flgstinj_w = 0;


        flgmdzag_del = 0;
        CLR_B_mdzag;
    }
    flgst    = (uint8)flgstloc_w;
    flgstign = (uint8)flgstign_w;

	#if ((SY_GDIPFI > 0) && (SY_DMDZAG > 1))
	flgstinjpfi = (uint8)flgstinjpfi_w;
	#endif

#endif /* #if(SY_DMDZAG > 0) */

/*** interface to AEVAB to generate system known misfires ***/
#if (SY_DMDCYLID > 0)
    dmdflginjdistst = zmsflgstinj;
    #if (SY_DMDZAG > 0 )

     if (_ZZYLINJ_ == _ZZYLTEST_)
    {
       if (_GET_B_TstMisfDD_ &&!GET_B_TstMisfDDold)
	    {
			SETBIT_W(flginjdiststdd,_ZZYLTEST_);
            SET_B_TstMisfDDold;
		}
        else
        {
            CLRBIT_W(flginjdiststdd,_ZZYLTEST_);
            CLR_B_TstMisfDDold;
        }
	}
	#if (ECUNUM_SY > 1)
		flginjdiststddloc = 0;
		for (zyl_idx = 0; zyl_idx < MISFDET_NUMCYLENG_SC; zyl_idx++)
		{
			if(GET_B_masterhw != GETBIT_W((uint16) SY_ZZSG, zyl_idx))
			{
				PUTBIT_W(flginjdiststddloc,MisfDet_Cyl2EcuCyl[zyl_idx],GETBIT_W( flginjdiststdd,zyl_idx ));
			}
		}
	#else
		flginjdiststddloc = flginjdiststdd;
	#endif


 	#if (SY_GDIPFI > 0)
	flgstinjpfi_w |= flginjdiststddloc;
	flgstinjgdi_w |= flginjdiststddloc;

	#else
	flgstinj_w |= flginjdiststddloc;
	#endif
    #endif
#endif
#if (((SY_DMDZAG > 0 )||(SY_DMDCYLID > 0))&&(SY_GDIPFI >0))
				flgstinj_w = delay_array[write_idx]; /* flag for the BDE system has to be delayed for correct synchronisation */
				delay_array[write_idx++] = flgstinjgdi_w;
				if(write_idx >= SYNCDELAY )
				{
					write_idx = 0;
				}
 flgstinj = (uint8)flgstinj_w;
#endif 

#if(SY_DMDZMS>0)
    flgstinj_w |= zmscritflgstinj;
    flgstinj = (uint8)flgstinj_w;
#endif

}

#define STOP_SECTION_Task_rsyn
#include "pragma.h"
/**********************************************************************************************/

/**********************************************************************************************/
#define START_SECTION_Task_r200ms
#include "pragma.h"

void dmdzag_200ms (void)
{
#if(SY_DMDZAG > 0)
	if (SyC_stSub == SYC_DRIVE)
	{
	    if(B_synchro_alive == 0)
	    {
    	    if(GETBIT_B(KW_CWDMDZAG,7))
        	{
            	CLR_B_zagrun_old;
	        }
    	    synchro_alive_cntr = 0;
        	CLR_B_2ndKamshftAftrStrt;
    #if (ECUNUM_SY == 2)
    	    zzylzag = 0;
    #endif
	    }

    	PUT_B_zagena(GETBIT_B(KW_CWDMDZAG,0));

		if (zag_timeout_cntr <= 0)
		{
	    	B_synchro_alive = 0;
		    zag_timeout_cntr = _600MSEC;
		}
	    zag_timeout_cntr--;

	}
#endif /* #if(SY_DMDZAG > 0) */
}
#define STOP_SECTION_Task_r200ms
#include "pragma.h"

/**********************************************************************************************/

#if(SY_DMDZAG > 0)

#define START_SECTION_Task_rsyn
#include "pragma.h"
uint32 zag_random(uint16 mean, uint16 span)
{
    static uint32 rand_reg[4] = {123456789, 362436069, 521288629, 88675123};
    uint32 t;
	sint32 temp;

    t = rand_reg[0] ^ (rand_reg[0] << 11);
    rand_reg[0] = rand_reg[1];
    rand_reg[1] = rand_reg[2];
    rand_reg[2] = rand_reg[3];
    rand_reg[3] ^= (rand_reg[3] >> 19) ^ (t ^ (t >> 8));

	temp = (sint32)(mean - (span / 2L));
	if(temp <= (MISFDET_NUMCYLENG_SC*2L))
	{
  		temp = (MISFDET_NUMCYLENG_SC*2L);
	}
    return((uint32)temp + (((uint32)span * (0xFFFFUL & rand_reg[3])) / 0x10000UL));
}

#define STOP_SECTION_Task_rsyn
#include "pragma.h"

#endif /* #if(SY_DMDZAG > 0) */
