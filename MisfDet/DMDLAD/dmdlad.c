/* ported by aawpoto v1.30,2003.1.15 */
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


#define     DMDLAD_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include    "syc.h"
#include   "misfdet.h"
#include   <dmdlad.d>
#include   "epm.h"
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */


/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

#ifndef MISFDET_DISBL_ASD_SY
    #error >>>> 'MISFDET_DISBL_ASD_SY' not defined
#endif

#ifndef MISFDET_NUMCYLMAX_SC
    #error >>>> 'MISFDET_NUMCYLMAX_SC' not defined
#endif

#ifndef SY_DMDCYLID
    #error >>>> 'SY_DMDCYLID' not defined
#endif

#ifndef SY_DMDPAT
    #error >>>> 'SY_DMDPAT' not defined
#endif

#ifndef SY_HEV
    #error >>>> 'SY_HEV' not defined!
#endif
#if (SY_DMDCYLID > 0)
    #if ((SY_DMDPAT != 0) && (SY_DMDPAT != 3))
        #error >>>> 'SY_DMDPAT' must be 0 or 3 in combination with active testing
    #endif
#endif

#if (NUMCYLCAL_SY == 0)
    #if ( (SY_DMDPAT > 0) && (SY_ZYLZG != 4) )
        #error >>>> 'SY_DMDPAT > 0' not allowed for 'SY_ZYLZG != 4'
    #endif
#endif    
/*{system_constant_check...}*/
#define CYLID_OK                0u
#define CYLID_ONLYMAXFLUTS      1u
#define CYLID_NOTPOSSIBLE       2u
#if (MISFDET_NUMCYLMAX_SC <= 8)
    #define _SETBIT    SETBIT_B
    #define _CLRBIT    CLRBIT_B
    #define _PUTBIT    PUTBIT_B
    #define _GETBIT    GETBIT_B
#else
    #define _SETBIT    SETBIT_W
    #define _CLRBIT    CLRBIT_W
    #define _PUTBIT    PUTBIT_W
    #define _GETBIT    GETBIT_W
#endif   

/* Declarations (Prototypes) of functions, only used in this module     */
#if ((NUMCYL_CAL_OR_EQ_4) && (SY_DMDPAT > 0) && (SY_DMDPAT < 3))
static void calcPatCrit(void);
#endif
#if (SY_DMDPAT == 3)
static uint32 cnt_ones(uint32 in);
#endif
/*{static_function_prototype...}*/
void    dmdlad_syn(void);
void    dmdlad_100ms(void);

/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/

/****************************************************************
process: dmdlad_100ms
purpose:
****************************************************************/

#define START_SECTION_Task_r100ms
#include "pragma.h"

void dmdlad_100ms(void)
{
    if (SyC_stSub == SYC_DRIVE)
    {
        if (!GET_B_mdstop)                      /* no break */          /*  1/_100ms */
        {
            if( Epm_stOpMode == EPM_MODE_BACKUP_CAS )
            {
                fanalun = 0;                        /*  3/_100ms */
            }
            else
            {
                if(GET_B_stpon)
                {
                    fanalun = KW_ANALUST;           /*  3/_100ms */
                }
                else
                {
                    fanalun = GKL_ANALUN;           /*  3/_100ms */
                }
            }

#if ( (NUMCYL_CAL_OR_EQ_4) && (SY_DMDPAT > 0) )           /*  4/_100ms */
            IF_NUMCYL_EQ_4
            {
                /* condition transmission type */
                if(GET_B_autget)
                {
                    if(GET_B_cvt)
                    {
                        PUT_B_patTransAct(GETBIT_W(CWDMDPATACT,2));   /* CVT */
                    }
                    else
                    {
                        PUT_B_patTransAct(GETBIT_W(CWDMDPATACT,1));   /* DQ oder Wandler oder ... */
                    }
                }
                else /* if(GET_B_autget) */
                {
                    PUT_B_patTransAct(GETBIT_W(CWDMDPATACT,0));       /* Manual gear*/
                }
            }
#endif
#if ((SY_DMDCYLID > 0 ) && ((SY_DMDPAT == 0) || (SY_DMDPAT == 3)) )
	       idxXdmdmi     = (uint8)(esst_smi08dmub >> 16);
    	   idxYdmdnmot   = (uint8)(esst_snm08dmub >> 16);       
	       cylIdMaxFluts = FKF_DMDCYLIDMF;
    #if (SY_DMDPAT == 0)
    	   cylIdNp       = FKF_DMDCYLIDNP;
    #endif
#endif
	    }
	}
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"


#define START_SECTION_Task_rsyn
#include "pragma.h"
void dmdlad_syn(void)
{
    Byte    temp_b;

    if (!GET_B_mdstop)
    {
        /* block: dmdlad-analu-calc ------------------------------------*/
        temp_b = (GET_B_luerk || GET_B_dluerk);
        
#if ((SY_DMDPAT > 0) || (SY_DMDCYLID > 0 ) || (MISFDET_DISBL_ASD_SY > 0) ) 

        /***** calculate B_MisfCont - continous misfire *******/
        if ((GET_B_analu && GET_B_lutsk) || temp_b || GET_B_luaerk)
        {
            _SETBIT(flgaluerk,zzyllfb);
            if (contmfcnt[zzyllfb] < KW_DMDCONTMISFAS)
            {
                contmfcnt[zzyllfb]++;
            }
            else
            {
                _SETBIT(flgcontmisfcyl, zzyllfb);
            }
        }
        else
        {
            _CLRBIT(flgaluerk,zzyllfb);
            if (!GET_B_MisfCont)
            {
                contmfcnt[zzyllfb] = 0;
            }
            else
            {
                if (contmfcnt[zzyllfb] > 0u)
                {
                    contmfcnt[zzyllfb]--;
                }
                else
                {
                    _CLRBIT(flgcontmisfcyl, zzyllfb);
                }
            }
        }
        PUT_B_MisfCont(flgcontmisfcyl > 0u);

        /******** disable MDARE / anti jerk / anti surge ************/
        PUT_MisfDet_bDisblASD( GETBIT_B(CWDMDPAT,7) && GET_B_MisfCont 
           && ( !GETBIT_B(CWDMDPAT,6) ||
                    ( (Epm_nEng < DMDPLNMOTMAX) && (Epm_nEng > DMDPLNMOTMIN) &&
                      (midmd_w < DMDPLMIMAX)   && (midmd_w   > DMDPLMIMIN)       ) )
                    );
#endif  /*  ((SY_DMDPAT > 0) || (SY_DMDCYLID > 0 ) || (MISFDET_DISBL_ASD_SY > 0) ) */

        /* calculate B_analu */
        if (temp_b)
        {
            if (GET_B_tnalu)
            {
                 tnalu_ctr = KW_TNALU;                 
            }
            else
            {
                analu_ctr = fanalun;
            }
        }

        if  (analu_ctr > 0)
        {
            SET_B_analu;                           
            analu_ctr--;                           
        }
        else
        {
            if (GET_B_analu && !GET_B_lustop)      
            {
                 tnalu_ctr = KW_TNALU;             
            }
            CLR_B_analu;
        }

        /* calculate B_tnalu */
        if (tnalu_ctr > 0)  /* (GET_B_tnalu) */
        {
            SET_B_tnalu;                           
            tnalu_ctr--;                           
        }
        else
        {
            CLR_B_tnalu;                           
        }



#if ( (SY_DMDPAT > 0) && (NUMCYL_CAL_OR_EQ_4) )
        /********************************************************************************************/
        /*****   advanced cylinder identification to compensate powertrain distortions     **********/
        /********************************************************************************************/
        IF_NUMCYL_EQ_4
        {
            uint8  j;
            sint32 nmotAvg_s32 = 0ul;
            uint32 miAvg_u32 = 0ul;
            bool tmp_B_patCalc = FALSE;
            
            /*****   fluts calculation without input of max(luts,dluts)  ******/
            if(GET_B_lustop)
            {
                flutskPzy_w[zzyllfb]= 0;
                flutskPrtio_filt[zzyllfb] = 0;
            }
            else
            {
                LowPassK_S16(&flutskPrtio_filt[zzyllfb], lutskP_w, KW_FLUTSRTIOF);
                flutskPzy_w[zzyllfb] = (sint16)(flutskPrtio_filt[zzyllfb] / 65536L);
            }
       
           /****************** nmot - mi Activation Criteria **********************/
            nmotzyl_w[zzyllfb] = Epm_nEng;
            mizyl_w[zzyllfb] = midmd_w;
            for (j=0; j<(uint8)MISFDET_NUMCYLENG_SC; j++)   /* Average for nmot and miist - to level out nmot, mi jumps during misfire */
            {
                nmotAvg_s32 += nmotzyl_w[j];
                miAvg_u32   += mizyl_w[j];
            }
            nmotAvg_s32 = (uint32)(nmotAvg_s32/MISFDET_NUMCYLENG_SC);
            miAvg_u32   = (uint32)(  miAvg_u32/MISFDET_NUMCYLENG_SC);
            
            /******** Activation Criterias ************/
            if(GET_B_patTransAct && GET_B_MisfCont)
            {

        #if (SY_DMDPAT < 3)
                if(GETBIT_B(CWDMDPAT,0))        /* for Application */
                {
                    calcPatCrit();
                }
        #endif			
        
        #if (SY_DMDPAT == 1)
                /*  Hysterese for nmot Avg and mi Avg - from SrvB_HystLR - only necessary if correct fluts calculation depends on B_patCalc */
                PUT_B_patActNmot(!( ((nmotAvg_s32) > (KW_DMDPATNMOTOFF)) ? TRUE : (((nmotAvg_s32) < (KW_DMDPATNMOTON)) ? FALSE : (!GET_B_patActNmot) ) )); 
                PUT_B_patActMi  (    ((miAvg_u32)  >  (KW_DMDPATMION))  ? TRUE : (((miAvg_u32)   <  (KW_DMDPATMIOFF)) ? FALSE : (GET_B_patActMi) ) );
        #endif
                if((!GET_B_lustop)
        #if (SY_DMDPAT == 1)
                   && GET_B_patActNmot && GET_B_patActMi
        #elif (SY_DMDPAT >= 2)
                   && (nmotAvg_s32 < DMDPLNMOTMAX) && (nmotAvg_s32 > DMDPLNMOTMIN) 
                   && (miAvg_u32   < DMDPLMIMAX)   && (miAvg_u32   > DMDPLMIMIN) 
        #endif
                   && (VehV_v <= KW_DMDPATACTVFZG)  
                   && (tengdmd >  KW_DMDPATACTTMOT) 
                   && (AC_trqDes >= KW_DMDPATACTACTRQ)  
                   && (tnst >  KW_DMDPATACTTNST)           /* max 255 s */
        #if (SY_DMDPAT == 1)
                   && (fofstat == 0)    /* fofstat check because dluts calculation depends on fofstat */
        #endif                            
                   && (  (!GETBIT_W(CWDMDPATACT,3)) || ((gangi==0)&&(!GETBIT_B(Clth_st,0))) ) 
                   && (  (!GETBIT_W(CWDMDPATACT,4)) || (GET_B_ll)    ) 
                   && (  (!GETBIT_W(CWDMDPATACT,5)) || (GETBIT_B(Clth_st,0)) ) 
                   && (  (!GETBIT_W(CWDMDPATACT,6)) || (!GET_B_kh)   ) 
                   && (  (!GETBIT_W(CWDMDPATACT,7)) || (GET_B_misaLI)   )
        #if (SY_HEV > 0)
                   && (  (!GETBIT_W(CWDMDPATACT,8)) || (GET_ECl_bGrip))
        #endif
                    )
                {    
                    tmp_B_patCalc = TRUE;
                }
            }
            PUT_B_patCalc(tmp_B_patCalc != FALSE);

            /**********************   misfire pattern recognition             ************************/
        #if (SY_DMDPAT == 1)    
            if(GET_B_patCalc)
            {
                fluts1_w = (uint16)SrvB_Add16( SrvB_Abs32( ((sint32)flutskPzy_w[0] + (sint32)flutskPzy_w[2]) ),
                                            SrvB_Abs32( ((sint32)flutskPzy_w[1] + (sint32)flutskPzy_w[3]) ) );
                fluts2_w = (uint16)SrvB_Add16( SrvB_Abs32( ((sint32)flutskPzy_w[0] - (sint32)flutskPzy_w[2]) ),
                                            SrvB_Abs32( ((sint32)flutskPzy_w[1] - (sint32)flutskPzy_w[3]) ) );
                fluts1Thr_l = (uint32)(((uint32)fluts2_w * (uint32)KW_DMDPATFAKSD)  >>6);
                PUT_B_patMfa(fluts1_w < fluts1Thr_l);
                if(GET_B_patMfa)
                {   /* misfire multiple assymmetric */
                    {   /* Find Maximum luts and corresponding zzyl  - BEGIN */
                        sint16 tempLuMax1, tempLuMax2;
                        uint8  zylMax1, zylMax2;
                        if (flutskPzy_w[0] > flutskPzy_w[1])
                        {
                            tempLuMax1 = flutskPzy_w[0];
                            zylMax1 = (uint8)0u;
                        } 
                        else 
                        {
                            tempLuMax1 = flutskPzy_w[1];
                            zylMax1 = (uint8)1u;
                        }
                        if (flutskPzy_w[2] > flutskPzy_w[3])
                        {
                            tempLuMax2 = flutskPzy_w[2];
                            zylMax2 = (uint8)2u;
                        }
                        else 
                        {
                            tempLuMax2 = flutskPzy_w[3];
                            zylMax2 = (uint8)3u;
                        }
                        if (tempLuMax1 > tempLuMax2)
                        {
                            zylMax = zylMax1;
                        } 
                        else 
                        {
                            zylMax  = zylMax2;
                        }
                    }   /* Find Maximum luts and corresponding zzyl  - END */
                    if( (!GET_B_patLm_old) && (zzyllfb == zylMax) )
                    {
                        SET_B_patErk;
                        SET_B_patLm_old;
                    }
                    else
                    {
                        if(GET_B_patLm_old)
                        {
                            SET_B_patErk;
                            CLR_B_patLm_old;
                        }
                        else
                        {
                            CLR_B_patErk;
                            CLR_B_patLm_old;
                        }
                    }
                }
                else /* if(GET_B_patMfa)*/
                {    /* misfire single or multiple symmetric */
                    PUT_B_patErk( (dlutsflut_w > ( ((sint32)KW_DMDPATFAKDL * (sint32)dlurs_w) >>6 ) ) );
                }
                PUT_B_mderk(GET_B_patErk);
            }
            else  /* if(GET_B_patCalc) */
            {
                PUT_B_mderk(temp_b || GET_B_luaerk);
            }
        #endif /* SY_DMDPAT == 1 */
        #if (SY_DMDPAT == 2)
            /*****     misfire pattern detection v2 - BEGIN   ******/
            PUT_B_mderk(temp_b || GET_B_luaerk);
            if (GET_B_patCalc){
                mftype = 0;
                CLR_B_mdeclr;
                if(GET_B_mderk)
                {
                    /*********   check which misfire type is present  ***************/
                    sint8 tempZylIdx;                    
                    for(tempZylIdx=0; tempZylIdx<MISFDET_NUMCYLENG_SC; tempZylIdx++)                    
                    {
                        if( _GETBIT(flgaluerk,tempZylIdx) && (zzyllfb != tempZylIdx) )
                        {                            
                            mftype = (sint8)zzyllfb - tempZylIdx;
                            if (mftype < 0)
                            {
                                mftype = mftype + (sint8)MISFDET_NUMCYLENG_SC;  /* mftype : 1: Asymmetrisch zweiter Zyl; 2: Symmetrisch; 3: Asymmetrisch erster Zyl */
                            }
                        }
                    }                    
                    /*********  find and store luts value for other misfiring cylinder  ***************/
                    if (mftype > 0) 
                    {
                        sint8 zylIdxOthCyl;
                        sint16 lutsOthCyl, lutsActCyl ;
                        zylIdxOthCyl = (sint8)zzyllfb - mftype;
                        if(zylIdxOthCyl < 0)
                        {
                            zylIdxOthCyl += (sint8)MISFDET_NUMCYLENG_SC;
                        }
                        lutsOthCyl = GETBIT_B(CWDMDPAT,1) ? lutskzyl_w[zylIdxOthCyl]:flutskPzy_w[zylIdxOthCyl];
                        lutsActCyl = GETBIT_B(CWDMDPAT,1) ? lutskzyl_w[zzyllfb]:flutskPzy_w[zzyllfb];
                        if(lutsActCyl < lutsOthCyl)     /* only the misfire with the smaller luts is checked by plaus alg and */
                        {                               /* is discarded, if plaus check fails */
                            /*********   plaus for each misfire type   ***************/
                            switch(mftype)
                            {
                                case 1:      /***  act cyl is second misfireing cylinder of asymmetric misfire  ***/
                                    if( !GETBIT_B(CWDMDPAT,0)  )
                                    {
                                        calcPatCrit();
                                    }
                                    if(flutsPan_w > DMDPLTHRASY)   /* plaus check failed - no asymmetric misfire */ 
                                    {                               
                                        CLR_B_mderk;    /* discard B_mderk */
                                        SET_B_mdeclr;
                                    }
                                break;
                                case 2:      /***  act cyl is a misfireing cylinder at symmetric misfire  ***/
                                    if( !GETBIT_B(CWDMDPAT,0)  )
                                    {
                                        calcPatCrit();
                                    }
                                    if(flutsPsn_w > DMDPLTHRSYM)   /* plaus check failed - no symmetric misfire */ 
                                    {                               
                                        CLR_B_mderk;    /* discard B_mderk */
                                        SET_B_mdeclr;
                                    }
                                break;
                                case 3:      /***  act cyl is first misfireing cylinder of asymmetic misfire  ***/
                                    {
                                        sint16 lutsRel0_w, lutsRel1_w;
                                        if (GETBIT_B(CWDMDPAT,1))
                                        {
                                            lutsRel0_w = lutskzyl_w[zzyllfb];
                                            lutsRel1_w = lutskzyl_w[zylIdxOthCyl];
                                        }
                                        else
                                        {
                                            lutsRel0_w = flutskPzy_w[zzyllfb];
                                            lutsRel1_w = flutskPzy_w[zylIdxOthCyl];
                                        }
                                        if( (lutsRel0_w  > 0) && (lutsRel1_w > 0) )
                                        {
                                            lutsrt = (uint8)( ((uint32)lutsRel0_w <<8) / (uint32)lutsRel1_w );
                                            if( lutsrt < DMDPLLRT ) 
                                            {
                                                CLR_B_mderk;    /* discard B_mderk */
                                                SET_B_mdeclr;
                                            }
                                        }
                                        else
                                        {
                                            lutsrt = MAXUINT8;
                                        }
                                    }
                                break;
                                default:
                                break;
                            }
                        } /* if(lutsActCyl < lutsOthCyl) */
                    } /* if (mftype > 0) */                    
                }  /* if (GET_B_mderk) */
            }
            else /* if (GET_B_patCalc) */ /* oder nur bei falling edge rechnen */
            {
                flutsPan_w = 0;
                flutsPsn_w = 0;
                mftype = 0;
                CLR_B_mdeclr;
                lutsrt = MAXUINT8;
            }
        #endif /* (SY_DMDPAT == 2) */  
        #if (SY_DMDPAT == 3)
            if (GET_B_patCalc)
            {
                /* DFT */
                sint32 temp1, temp2;
                temp1 = flutskPzy_w[0] - flutskPzy_w[2];
                temp2 = flutskPzy_w[1] - flutskPzy_w[3];
                fluCaS =  (uint16)(SrvF_SqrtPrec_R32((real32)((temp1 * temp1) + (temp2 * temp2))) / 2.0f);
                
                fluCrS = (uint16)(SrvB_Abs_S32_S32 ((flutskPzy_w[0] - flutskPzy_w[1]) + (flutskPzy_w[2] - flutskPzy_w[3])) / 4);
                
                /* Ratio */
                if (fluCrS > 0)
                {
                    temp1 = fluCaS * 1024 / fluCrS; /* compu is fak_uw_b64 */
                    fluRatCaS2CrS = (temp1 > (sint32)65535) ? 65535u : (uint16)temp1;
                }
                else
                {
                    fluRatCaS2CrS = 65535u;
                }
                if (fluRatCaS2CrS > KW_FLURATMINMFA)
                {
                    SET_B_patMfa;
                    #if (SY_DMDCYLID > 0)
                    MisfDet_nrMisfNoCylId = SrvB_Sub_S32S32_U8(2, cnt_ones(flgcyldeact));
                    #else
                    MisfDet_nrMisfNoCylId = 2;
                    #endif
                }
                else
                {
                    CLR_B_patMfa;
                    MisfDet_nrMisfNoCylId = 0;
                }
            }
            else
            {
                fluCaS = 0;
                fluCrS = 0;
                fluRatCaS2CrS = 0;
                CLR_B_patMfa;
                MisfDet_nrMisfNoCylId = 0;
            }
            #if (SY_DMDCYLID == 0)
            /* w/o active testing */
            PUT_B_mderk(!GET_B_patMfa && (temp_b || GET_B_luaerk));
			#endif
        #endif /* SY_DMDPAT == 3 */
        }
#endif        
		/*****     misfire pattern detection  - END   ******/
#if (SY_DMDCYLID > 0 ) 
		{
			uint8 temp_u8 = CYLID_OK;
	#if (SY_DMDPAT == 3)
			if (GET_B_patMfa)
			{
				temp_u8 = CYLID_NOTPOSSIBLE;
			}
            else
	#endif
			{
                if (GET_B_MisfCont
        #if(CAS_I1_SY == 0 && CAS_I2_SY == 0 && CAS_O1_SY == 0 && CAS_O2_SY == 0)
                    && (!GET_EpmSyn_stPhaSyncn)
        #endif

                   )
                {
                    sint8 gang;
                    gang = SrvB_RangeLimiter_S8(gangsist+1, 0, 7);
    #if (SY_DMDPAT != 3)
                    if(GETBIT_B(cylIdNp, (uint8)gang))
                    {
                        temp_u8 = CYLID_NOTPOSSIBLE;
                    }
                    else 
    #endif
                    {
                        if(GETBIT_B(cylIdMaxFluts, (uint8)gang) && (fofstat == 0))   /* operating range within it is only for cylinder with max fluts   */ 
                        {                                   /* sure that it is a misfiring cylinder. Operating point should be changed or  */
                            temp_u8 = CYLID_ONLYMAXFLUTS; /* cylinders should be identified by other methods (test fuel cut off) */
                        }
                        else
                        {
                            temp_u8 = CYLID_OK;
                        }
                    }
                    #if (SY_HMBMBA > 0)
                    if (GETBIT_L(KW_CWDMDMBA, 17) && (GET_B_vmb2mbainstdly || GET_B_mbainst2vmbdly))
                    {
                        temp_u8 = CYLID_OK;
                    }
                    #endif
                }
            }
			MisfDet_CylIdSt = temp_u8;

			PUT_B_dmdActvTstEn(GETBIT_B(KW_CWDMDACTVTST,MisfDet_CylIdSt));

			if (MisfDet_CylIdSt != CYLID_OK)  
			{
				bool B_mderk_temp = FALSE;
				/* If MAXFLUTS is possible SY_DMDPAT =1 or 2 could be used */
				if(MisfDet_CylIdSt == CYLID_ONLYMAXFLUTS)
				{
					uint8 i;
					uint8 zylMaxFlu = 0;

					for(i=1; i<MISFDET_NUMCYLENG_SC; i++)
					{
						if(flutskzy_w[i] > flutskzy_w[zylMaxFlu])
						{
							zylMaxFlu = i;
						}
					}
					MisfDet_zylMaxFlu = zylMaxFlu; 
					B_mderk_temp = (temp_b || GET_B_luaerk) && (zzyllfb == zylMaxFlu);
				}
		#if (SY_DMDZMS > 0)
				PUT_B_mderk(B_mderk_temp || _GETBIT(flgcyldeact,zzyllfb));
		#else
				PUT_B_mderk(B_mderk_temp );
		#endif
			}
			else    /* normal mode */
			{
				PUT_B_mderk(temp_b || GET_B_luaerk);
			}
		}
		PUT_B_MisfSuppr(MisfDet_CylIdSt == CYLID_NOTPOSSIBLE);
#endif /* SY_DMDCYLID > 0 */
#if ((SY_DMDPAT == 0) && (SY_DMDCYLID == 0 )) 
		PUT_B_mderk(temp_b || GET_B_luaerk);  /* temp_b = (GET_B_luerk || GET_B_dluerk); */
#endif 

    }
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

#if ((NUMCYL_CAL_OR_EQ_4) && (SY_DMDPAT > 0) && (SY_DMDPAT < 3))
#define START_SECTION_Task_rsyn
#include "pragma.h"
static void calcPatCrit(void)
{
    uint16 flutsPb_w, flutsPa_w, flutsPs_w;
    flutsPa_w = (uint16)(((uint32)(SrvB_Abs32( ((sint32)flutskPzy_w[0] + (sint32)flutskPzy_w[2]) ) +
                                      SrvB_Abs32( ((sint32)flutskPzy_w[1] + (sint32)flutskPzy_w[3]) ) )) >> 2);
    flutsPs_w = (uint16)(((uint32)(SrvB_Abs32( ((sint32)flutskPzy_w[0] - (sint32)flutskPzy_w[2]) ) +
                                      SrvB_Abs32( ((sint32)flutskPzy_w[1] - (sint32)flutskPzy_w[3]) ) )) >> 2);
    flutsPb_w = (uint16)(((uint32)SrvB_Abs32( (sint32)flutskPzy_w[0]) + (uint32)SrvB_Abs32((sint32)flutskPzy_w[2]) + 
                (uint32)SrvB_Abs32( (sint32)flutskPzy_w[1]) + (uint32)SrvB_Abs32((sint32)flutskPzy_w[3])) >> 2);

    if( (flutsPs_w > 0) && (flutsPa_w < flutsPs_w) )
    {
        flutsPan_w = (uint16)(  (((uint32)flutsPa_w)<<16) / (uint32)flutsPs_w  );
    }else
    {
        flutsPan_w = MAXUINT16;
    }
    if( (flutsPb_w > 0) && ( flutsPs_w < flutsPb_w) )
    {
        flutsPsn_w = (uint16)(  (((uint32)flutsPs_w)<<16) / (uint32)flutsPb_w  );
    }else
    {
        flutsPsn_w = MAXUINT16;
    }
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"
#endif    /* #if ((SY_ZYLZG == 4) && (SY_DMDPAT == 2) ) */

#define START_SECTION_Task_rsyn
#include "pragma.h"
#if (SY_DMDPAT == 3)
static uint32 cnt_ones(uint32 in)    /* count number of set bits in LWord */
{
    uint32 num_ones = 0;

    while(in != 0UL)
    {
        num_ones += (in & 1UL);
        in >>= 1UL;
    }
    return (num_ones);
}
#endif
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

/*{processes...}*/

