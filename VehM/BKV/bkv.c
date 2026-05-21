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


#define     BKV_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include   DFPMDEF_H       /* methods of fault path management          */
                           /*  (defined in <project>.h)                 */
                           /*  (if not necessary remove include line)   */
#include   <bkv.d>
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */


#include "syc.h"

/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

#ifndef BKVSWTECU_SY
    #error >>>> 'BKVSWTECU_SY' not defined!
#endif

#ifndef HESRV_HETYP_SY
    #error >>>> 'HESRV_HETYP_SY' not defined!
#endif

#ifndef HESRV_MASTERSLAVE
    #error >>>> 'HESRV_MASTERSLAVE' not defined!
#endif

#ifndef MSBKV_SY
    #error >>>> 'MSBKV_SY' not defined!
#endif

#ifndef SY_BKV
    #error >>>> 'SY_BKV' not defined!
#endif

#ifndef SY_BKVP
    #error >>>> 'SY_BKVP' not defined!
#endif

#ifndef SY_BDE
    #error >>>> 'SY_BDE' not defined!
#endif

#ifndef SY_HEV
    #error >>>> 'SY_HEV' not defined!
#endif

#ifndef SY_STASTO
    #error >>>> 'SY_STASTO' not defined!
#endif

#ifndef SY_VD
    #error >>>> 'SY_VD' not defined!
#endif

#ifndef SY_VDEO
    #error >>>> 'SY_VDEO' not defined!
#endif

#ifndef SY_BKVENGSTINACT
    #error >>>> 'SY_BKVENGSTINACT' not defined!
#endif

#ifndef STSP_SY
    #error >>>> 'STSP_SY not defined!'
#endif

#ifndef SY_BKVMP
    #error >>>> 'SY_BKVMP not defined!'
#endif

/*{system_constant_check...}                                            */

/************************************************************************/
/*                Process Declaration                                   */
/************************************************************************/
void bkv_1000ms (void);
void bkv_20ms (void);
void bkv_ini (void);
void bkv_20msPreDrive(void);
void BKV_Proc_1000ms (void);
void BKV_Proc_20ms (void);
void BKV_Proc_IniDrv (void);
void BKV_Proc_Ini (void);

/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                     */

#define PSMX_INI 65280      /* 2550 hPa */
#define ONE      1u
#define THREE    3u
/*{constant_definition...}*/

/* Macros Local To This Module                                          */
/* ===========================                                          */
#if ((SY_BKVP > 0) && (SY_BKV != 1))
    #define             SET_B_def      (B_def = TRUE)
    #define             CLR_B_def      (B_def = FALSE)
    #define             GET_B_def      (B_def)
#endif

#define             SET_B_temp      (B_temp = TRUE)
#define             CLR_B_temp      (B_temp = FALSE)
#define             GET_B_temp      (B_temp)
#define             PUT_B_temp(val) (B_temp = (val))

#define             SET_B_temp2      (B_temp2 = TRUE)
#define             CLR_B_temp2      (B_temp2 = FALSE)
#define             GET_B_temp2      (B_temp2)
#define             PUT_B_temp2(val) (B_temp2 = (val))

#if (SY_BDE > 0)
    #define             SET_B_temp3      (B_temp3 = TRUE)
    #define             CLR_B_temp3      (B_temp3 = FALSE)
    #define             GET_B_temp3      (B_temp3)
    #define             PUT_B_temp3(val) (B_temp3 = (val))
#endif

#define             SET_B_temp4      (B_temp4 = TRUE)
#define             CLR_B_temp4      (B_temp4 = FALSE)
#define             GET_B_temp4      (B_temp4)
#define             PUT_B_temp4(val) (B_temp4 = (val))

#if (SY_HEV > 0)
    #define             SET_B_temp5      (B_temp5 = TRUE)
    #define             CLR_B_temp5      (B_temp5 = FALSE)
    #define             GET_B_temp5      (B_temp5)
    #define             PUT_B_temp5(val) (B_temp5 = (val))
#endif

/*{macro_definition...}                                                 */

/* Local Module RAM-Definitions (attribute static)                      */
/* ===============================================                      */
#if ((SY_BKVP > 0) && (SY_BKV != 1))
    static uint16 temp_u16;
#endif

#if ((SY_BKVP > 0) && (SY_BKV != 1) && (STSP_SY > 0) && (SY_BKVMP ==1) && (SY_HEV > 0))
    static sint32 tiOldSt;
#endif

/* Definition of variables only local to this module. That is, not to   */
/* be exported to other modules and not relevant for calibration.       */

/* Local Prototypes (attribute static)                                  */
/* ===================================                                  */

/* Declarations (Prototypes) of functions, only used in this module     */
/*{static_function_prototype...}*/

/************************************************************************/
/*                 Global Definitions                                   */
/************************************************************************/

/* Exported RAM-Definitions                                             */
/* ========================                                             */

/* Definition of variables to be exported to other modules but not      */
/* relevant for application                                             */

/*{global_ram_definition...}*/

/* Imported RAM-Definitions                                             */
/* ========================                                             */

/* Declaration of variables to be imported from other modules but not   */
/* relevant for application                                             */

/*{extern_ram_definition...}*/

/************************************************************************/
/*                 Definitions for statemachine                         */
/************************************************************************/
/*{statemachine}*/
/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/
#define START_SECTION_Task_rProc_1000ms
#include "pragma.h"
void BKV_Proc_1000ms(void)
{
	if (SyC_stSub == SYC_DRIVE)
	{
		bkv_1000ms();
	}
}
#define STOP_SECTION_Task_rProc_1000ms
#include "pragma.h"

#define START_SECTION_Task_rProc_20ms
#include "pragma.h"
void BKV_Proc_20ms(void)
{

	/* local copy of system state */
    static uint8 mySyCstSubOld;
	
	/* Mode change from PostDrive to Drive or PreDrive  */
	if (((SyC_stSub == SYC_DRIVE) || (SyC_stSub == SYC_PREDRIVE)) && (mySyCstSubOld == SYC_POSTDRIVE))
	{
	 
	 bkv_ini(); /* explicit initialisation */
	 
    }

	/* save system state for next call */
	mySyCstSubOld = SyC_stSub;
	
	if(SyC_stSub == SYC_PREDRIVE)
	 {
	   bkv_20msPreDrive();
	 }
	 
	if (SyC_stSub == SYC_DRIVE)
	{
		bkv_20ms();
	}
	
}

#define STOP_SECTION_Task_rProc_20ms
#include "pragma.h"
/************************************************************************/
/* process: bkv__20msPreDrive                                           */
/* purpose:                                                             */
/************************************************************************/

#define START_SECTION_Task_r20msPreDrive
#include "pragma.h"
void bkv_20msPreDrive(void)
{
    #if (SY_HEV > 0)
        uint16 _t1uint16;
		uint16 _temp6;
		temp6 = SrvB_Div_U32U32_U16((uint32)BrkBstP_p << 8,(uint32) 10 )
        _t1uint16 = sub_U16U16_U16 (pur_w_msg,temp6);
        dpbkvu_w_msg  = ( _t1uint16>(uint16) 0 ? _t1uint16 :(uint16) 0 ) ;
        BKV_pBrkBstDfftlLP = dpbkvu_w_msg;               /* for CAN Module */

        if( dpbkvu_w_msg < KL_BKV_dpBrkBstPre_CUR)
        {
            SET_BKV_bBkvpReqPre;
        }
        else
        {
            CLR_BKV_bBkvpReqPre;
        }

    #endif
	
    #if ((SY_BKVP > 0) && (SY_BKV != 1)) // valid also for hybrid (SY_HEV >0) && (SY_BKVP > 1)” 
        if (GET_B_pug_msg)
        {
            BKV_pBrkBStAmb = PEnv_p;
        }
        else
        {
            BKV_pBrkBStAmb = KW_PUEBKV;
        }
        #if (SY_BKVP > 1)
			#if (SY_HEV > 0)
			BKV_pBrkBstDiffMinAllwd = KF_DPBKVUKPMAP;
			BKV_pBrkBstMax = KF_PBKVKRHYPUMAP;
			#else
			BKV_pBrkBstDiffMinAllwd = KL_DPBKVUKP;
			BKV_pBrkBstMax = KL_PBKVKRHYPU;
			#endif
		#endif
    #endif
}
#define STOP_SECTION_Task_r20msPreDrive
#include "pragma.h"

void bkv_ini(void)
{
    #if ((SY_BKVP > 0) && (SY_BKV != 1))
        psmxbkvg_w_msg = PSMX_INI;
        psmxbkvg_msg = MAXBYTE;

        /* ini TOFFs necessary, because no output bits used */
        #if (SY_BKVP > 1)
            teppbkv_toff = add_U8U8_U8(KW_TEPPBKV, ONE);
        #endif
        tepbkvmn_toff = KW_TEPBKVMN;
        tebkvnkha_toff = KW_TEBKVNKHA;
        tebkvkomab_toff = KW_TEBKVKOMAB;
        tebkvnwab_toff = KW_TEBKVNWAB;
        #if ((SY_HEV > 0) || (SY_STASTO > 0))
        tebkvhean_toff = KW_TEBKVHEAN;
        #endif

        /* ini statics  necessary for ME9 */

        BKV_BrkBSt_CW = KW_CWBKV;
        tdbkvp_tmp = KW_TDBKVP;
        temp_u16 = 0;

        /* ini of PUMP_ERR */
        #if (SY_HEV > 0 )
            CLR_BrkBst_bElMTrqLtd;
        #endif

        #if ((STSP_SY > 0) && (SY_BKVMP ==1) && (SY_HEV > 0))
        tiOldSt = MAXSINT32;
        #endif
    #endif

}
/************************************************************************/
/*process: ini                                                          */
/*purpose:                                                              */
/************************************************************************/

#define START_SECTION_Task_rini
#include "pragma.h"
void BKV_Proc_Ini(void)
{
     
	 bkv_ini();

}
#define STOP_SECTION_Task_rini
#include "pragma.h"

/****************************************************************/
/*process: ini2                                                 */
/*purpose:                                                      */
/****************************************************************/

#define START_SECTION_Task_rini2
#include "pragma.h"
void  BKV_Proc_IniDrv(void)
{
    #if ((SY_BKVP > 0) && (SY_BKV != 1))
        if (GET_B_pug_msg)
        {
            BKV_pBrkBStAmb = PEnv_p;
        }
        else
        {
            BKV_pBrkBStAmb = KW_PUEBKV;
        }

    /* =========================== */
    /* subfunction Calc_BKV_pBrkBstDiffMinAllwd */
    /* =========================== */

        #if (SY_BKVP > 1)
            #if (SY_HEV >0)

                dpbukp_w = KF_DPBKVUKPMAP;

            #else

                dpbukp_w = KL_DPBKVUKP;

            #endif

            dpbukpb_w = add_U16S16_U16(dpbukp_w,KW_OPBKVUKPB);

            #if (SY_HEV > 0)

                if (GET_CoPOM_bStrtReqPred)
                {
                    pbkvrhy_w= KL_PBKVRHYBRPU;
                }
                else
                {
                    pbkvrhy_w = MINWORD;
                }

            #else

                pbkvrhy_w = MINWORD;

            #endif

            if (getErf(DFP_BREMS) || (Brk_st == 3))
            {
                BKV_pBrkBstDiffMinAllwd=((pbkvrhy_w>dpbukpb_w)?pbkvrhy_w:dpbukpb_w);
            }
            else
            {
                BKV_pBrkBstDiffMinAllwd=((pbkvrhy_w>dpbukp_w)?pbkvrhy_w:dpbukp_w);
            }

        #endif
    #endif

}
#define STOP_SECTION_Task_rini2
#include "pragma.h"

/****************************************************************/
/*process: 1000ms-slot                                          */
/*purpose: calculation of maps                                   */
/****************************************************************/

#define START_SECTION_Task_r1000ms
#include "pragma.h"

void    bkv_1000ms(void)
{
    
      #if ((SY_BKVP > 0) && (SY_BKV != 1))
        /* ========================================= */
        /* calculate dpbuk..._w for all subfunctions */
        /* ========================================= */
        #if (SY_BKVP > 1)
            #if (SY_HEV >0)

                dpbukp_w = KF_DPBKVUKPMAP;
                BKV_pBrkBstMax = KF_PBKVKRHYPUMAP;

            #else

                BKV_pBrkBstMax = KL_PBKVKRHYPU;
                dpbukp_w = KL_DPBKVUKP;

            #endif

            dpbukpb_w = add_U16S16_U16(dpbukp_w,KW_OPBKVUKPB);

        #endif

        /* for Block katheizen_d */
        dpobzw_w   = KL_DPBKVUKPU;
        dpkrobzw_w = KL_DPKRVUKPU;

        /* for Block katheizen_n */
        dpkhzw_w   = KL_DPBKVUKNKH;
        dpkrkhzw_w = KL_DPKRVUKNKH;

        /* for Block kompressor */
        dpkazw_w   = KL_DPBKVUKKPU;
        dpkrkazw_w = KL_DPKRVUKKPU;

        /* for Block restgas */
        dpnwzw_w   = KL_DPBKVUKNW;
        dpkrnwzw_w = KL_DPKRVUKNW;

        /* CWBKV is copied once in 1000ms-slot to save runtime/code in 20ms-slot at bit-queries */
        BKV_BrkBSt_CW = KW_CWBKV;
        

        /* refresh tdbkvp_tmp */
        tdbkvp_tmp = KW_TDBKVP;

    #endif

    #if ((SY_HEV > 0) || (SY_STASTO > 0))

        dpkrhezw_w = KL_DPKRVUKHE;
        dphezw_w = KL_DPBKVUKHE;

    #endif

}
#define STOP_SECTION_Task_r1000ms
#include "pragma.h"

/****************************************************************/
/*process: 20ms-slot                                            */
/*purpose: calculation of variables                             */
/****************************************************************/

#define START_SECTION_Task_r20ms
#include "pragma.h"
void    bkv_20ms(void)
{
       	#if ((SY_BKVP > 0) && (SY_BKV != 1))

        bit     B_temp;
        bit     B_def;
 

    #if (SY_BKVP > 1)

        bit     B_temp2;

        #if (SY_BDE>0)

            bit     B_temp3;
            uint16  temp2_w;

        #endif

        bit     B_temp4;

    #endif

    #if (SY_HEV>0)

        bit     B_temp5;

    #endif

    #if ((SY_HEV > 0) || (SY_STASTO > 0))

        bool stEngStrt;
        bool temp_st;
		bool _stTemp;


    #endif

    uint16  temp_w;
    uint16  dpbkvtmp_w;         /* BKV_pBrkBStAmb - KW_DPBKVSPS */

    CLR_B_def;
	/* ==================================================================================== */
    /*                          begin of subfunction DPBKVU                                 */
    /* ==================================================================================== */
		#if ((SY_BKVP > 0) && (SY_BKV != 1))

       if (GET_B_pug_msg)
        {
            BKV_pBrkBStAmb = PEnv_p;
        }
        else
        {
            BKV_pBrkBStAmb = KW_PUEBKV;
        }
       #endif
        /* ========================================= */
        /*          end of subfunction dpbkvu        */
        /* ========================================= */
	
	/* ==================================================================================== */
    /*          Calculation of Brake booster Pressure                                       */
    /* ==================================================================================== */
    #if (((SY_BKVP > 0) && ((BKVSWTECU_SY > 0) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE))) || ((SY_BKVP > 0) && ((BKVSWTECU_SY > 0) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE)) && (SY_BKV == 2)) || ((SY_BKVP > 0) && ((BKVSWTECU_SY > 0) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE)) && !(SY_BKV == 2)))
	uint16 _t1;
	#endif
	#if ((SY_BKVP > 0) || ((SY_BKVP > 0) && !((BKVSWTECU_SY > 0) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE)) && (SY_BKV == 2)) || ((SY_BKVP > 0) && !((BKVSWTECU_SY > 0) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE)) && !(SY_BKV == 2)))
	uint16 _t7;
	#endif
	#if ((SY_BKVP > 0))
	uint16 _t1uint16;
	#endif
	#if 	(SY_BKVP > 0)
	#if 	((BKVSWTECU_SY > 0) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE))
	if ((MSBKV_SY == HESrv_stMSid))
	{
		if (GET_BrkBst_bModPresVld)
		{
			(_t1 = SrvB_Div_U32U32_U16((uint32)BrkBst_pMod << 8,(uint32) 100 ));
			/* min=0, max=65535, hex=128/5phys+0 */
		}
		else
		{
			(_t1 = BKV_pBrkBStAmb);
			/* min=0, max=65535, hex=128/5phys+0 */
		} /* end if */
		#if 		(SY_BKV == 2)
		if ((GET_B_cddsbkv_msg && (DSM_GetDscPermission(FId_BKV_BrkBstPVld))))
		{
			(pbkvt_w_msg = SrvB_Div_U32U32_U16((uint32)BrkBstP_p << 8,(uint32) 10 ));
			/* min=0, max=65535, hex=128/5phys+0 */
		}
		else
		{
			(pbkvt_w_msg = _t1);
			/* min=0, max=65535, hex=128/5phys+0 */
		} /* end if */
		#else 
		(pbkvt_w_msg = _t1);
		/* min=0, max=65535, hex=128/5phys+0 */
		#endif 
		#if 		(SY_BKV == 2)
		if ((GET_B_cddsbkv_msg && (DSM_GetDscPermission(FId_BKV_BrkBstPVld))))
		{
			PUT_B_pbkvgt_msg (DSM_GetDscPermission(FId_BKV_BrkBstPVld));
		}
		else
		{
			PUT_B_pbkvgt_msg (GET_BrkBst_bModPresVld);
		} /* end if */
		#else 
		PUT_B_pbkvgt_msg (GET_BrkBst_bModPresVld);
		#endif 
	} /* end if */
	#endif 
	if (GET_BrkBst_bModPresVld)
	{
		(_t7 = SrvB_Div_U32U32_U16((uint32)BrkBst_pMod << 8,(uint32) 100));
		/* min=0, max=65535, hex=128/5phys+0 */
	}
	else
	{
		(_t7 = BKV_pBrkBStAmb);
		/* min=0, max=65535, hex=128/5phys+0 */
	} /* end if */
	#if 	((BKVSWTECU_SY > 0) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE))
	if ((MSBKV_SY == HESrv_stMSid))
	{
		(pbkv_w_msg = pbkvt_w_msg);
		/* min=0, max=65535, hex=128/5phys+0 */
	}
	else
	{
		(pbkv_w_msg = pbkvtc_w_msg);
		/* min=0, max=65535, hex=128/5phys+0 */
	} /* end if */
	#else 
	#if 	(SY_BKV == 2)
	if ((GET_B_cddsbkv_msg && (DSM_GetDscPermission(FId_BKV_BrkBstPVld))))
	{
		(pbkv_w_msg = SrvB_Div_U32U32_U16((uint32)BrkBstP_p << 8,(uint32) 10 ));
		/* min=0, max=65535, hex=128/5phys+0 */
	}
	else
	{
		(pbkv_w_msg = _t7);
		/* min=0, max=65535, hex=128/5phys+0 */
	} /* end if */
	#else 
	(pbkv_w_msg = _t7);
	/* min=0, max=65535, hex=128/5phys+0 */
	#endif 
	#endif 
	(_t1uint16 = (pbkv_w_msg >> 7));
	/* min=0, max=511, hex=1/5phys+0 */
	/* limit code */
	(pbkv_msg = (_t1uint16>(255)?(uint8)255:(uint8)_t1uint16));
	/* min=0, max=255, hex=1/5phys+0 */
	#if 	((BKVSWTECU_SY > 0) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE))
	if ((MSBKV_SY == HESrv_stMSid))
	{
		PUT_B_pbkvg_msg (GET_B_pbkvgt_msg);
	}
	else
	{
		PUT_B_pbkvg_msg (GET_B_pbkvgtc_msg);
	} /* end if */
	#else 
	#if 	(SY_BKV == 2)
	if ((GET_B_cddsbkv_msg && (DSM_GetDscPermission(FId_BKV_BrkBstPVld))))
	{
		PUT_B_pbkvg_msg (DSM_GetDscPermission(FId_BKV_BrkBstPVld));
	}
	else
	{
		PUT_B_pbkvg_msg (GET_BrkBst_bModPresVld);
	} /* end if */
	#else 
	PUT_B_pbkvg_msg (GET_BrkBst_bModPresVld);
	#endif 
	#endif 
	#endif 
    /* ==================================================================================== */
    /*         End of calculation of Brake booster Pressure                                 */
    /* ==================================================================================== */

    if (GET_B_pbkvg_msg)
    {
        dpbkvu_w_msg = sub_U16U16_U16 (BKV_pBrkBStAmb, pbkv_w_msg);
    }
    else
    {
        dpbkvu_w_msg = 0;
    }

    BKV_pBrkBstDfftlLP = dpbkvu_w_msg;                        /* for CAN Module */

    /* calculation of BKV_pBrkBStAmb - KW_DPBKVSPS = dpbkvtmp_w also only done once to save runtime */
    dpbkvtmp_w = sub_U16U16_U16(BKV_pBrkBStAmb,KW_DPBKVSPS);
	
    PUT_B_temp( getErf(DFP_BREMS) || (Brk_st == 3) );

    /* ==================================================================================== */
    /*                          begin of subfunction PUMPE                                  */
    /* ==================================================================================== */

    #if (SY_BKVP > 1)
         #if (SY_HEV > 0)

            if (GET_CoPOM_bStrtReqPred)
            {
                pbkvrhy_w= KL_PBKVRHYBRPU;
            }
            else
            {
                pbkvrhy_w = MINWORD;
            }

         #else

            pbkvrhy_w = MINWORD;

         #endif

         if (GET_B_temp)
         {
              BKV_pBrkBstDiffMinAllwd=((pbkvrhy_w>dpbukpb_w)?pbkvrhy_w:dpbukpb_w);
         }
         else
         {
             BKV_pBrkBstDiffMinAllwd=((pbkvrhy_w>dpbukp_w)?pbkvrhy_w:dpbukp_w);
         }

         /* ================================== */
         /* begin of sub-subfunction PUMPE_HYS */
         /* ================================== */

         /* temp_w has to be calculated in every case because also used out of pumpe-hys */
         temp_w = sub_U16U16_U16(dpbkvtmp_w,BKV_pBrkBstDiffMinAllwd);

         if (dpbkvu_w_msg > (add_U16U16_U16(BKV_pBrkBstDiffMinAllwd,BKV_pBrkBstMax)))
         {
             CLR_B_pbkvmnp;
             pumpe_tdbkvp_ton = 0;       /* reset TON */
             tdpbkvmnp_ton = 0;          /* reset TON */
         }
         else
         {
             if (dpbkvu_w_msg < BKV_pBrkBstDiffMinAllwd)          /* cond. both TONs true */
             {
                if (pumpe_tdbkvp_ton <= tdbkvp_tmp)
                {
                    pumpe_tdbkvp_ton ++;
                }

                if ((pumpe_tdbkvp_ton > tdbkvp_tmp) || (SrvB_Div_U32U32_U16((uint32)BrkBst_pInManJetPmp << 8,(uint32) 100 ) > temp_w))
                {
                    if (tdpbkvmnp_ton < KW_TDPBKVMNP)
                    {
                        tdpbkvmnp_ton ++;
                    }
                    else
                    {
                        SET_B_pbkvmnp;
                        teppbkv_toff = 0;   /* reset TOFF */
                    }
                }
             }
             else
             {
                pumpe_tdbkvp_ton = 0;   /* reset TON */
                tdpbkvmnp_ton = 0;      /* reset TON */
             }
         }

         if ((!GET_B_pbkvmnp) && (teppbkv_toff <= KW_TEPPBKV))       /* turn off delay */
         {
            teppbkv_toff ++;
         }

         PUT_B_temp4(teppbkv_toff <= KW_TEPPBKV);

         /* ================================ */
         /* end of sub-subfunction PUMPE_HYS */
         /* ================================ */

         #if (SY_BDE > 0)
            /* calculation of B_bkvanpu */
             temp2_w = pssolhom_w_msg;
             if (GET_B_bkvspv_msg)
             {
                 temp2_w = sub_U16U16_U16(temp2_w, dpsbkvsp_w_msg);
             }
             temp2_w = (uint16)(SrvB_Min_U16(temp2_w, (SrvB_Div_U32U32_U16((uint32)BrkBst_pInManJetPmp << 8,(uint32) 100 ))));
             PUT_B_temp3((bit)(temp_w > temp2_w));
         #endif

         /* =================================== */
         /* begin of sub-Hierarchie Anst_Pumpe  */
         /* =================================== */
         /*turnoff-delay not yet reached*/
         #if (SY_BDE > 0)
             #if (SY_HEV > 0)
                 PUT_B_bkvanpu( (GETBIT_W(BKV_BrkBSt_CW,11)) && (GET_B_temp3) && GET_B_temp4 && (tnst_w_msg > KW_TDBKVSTED));
             #else
                 PUT_B_bkvanpu( (GETBIT_W(BKV_BrkBSt_CW,11)) && (GET_B_temp3) && GET_B_temp4);
             #endif
         #endif

         /* calculation of BKV_pBrkBstCtrld */

         #if (SY_HEV > 0)

             if (GET_B_nmot_msg && GETBIT_W(BKV_BrkBSt_CW,14))
             {
                CLR_B_temp2;
             }
             else
             {
                     if( GET_BrkBstP_flgOHBV && (!GET_KONCW_bBKVHBV_msg))
                {
                    CLR_B_temp2;
                }
                else
                {
                    #if (SY_BDE > 0)
                        PUT_B_temp2( (GET_CoEOM_bHOM || !GET_B_bkvanpu) && GET_B_temp4 );
                    #else
                        PUT_B_temp2( GET_B_temp4 );
                    #endif
                }
             }

         #else

            if( GET_BrkBstP_flgOHBV && (!GET_KONCW_bBKVHBV_msg))
            {
                CLR_B_temp2;
            }
            else
            {
                #if (SY_BDE > 0)
                    PUT_B_temp2( (GET_CoEOM_bHOM || !GET_B_bkvanpu) && GET_B_temp4 );
                #else
                    PUT_B_temp2( GET_B_temp4 );
                #endif
            }

         #endif

         /* ================================== */
         /* End of sub-Hierarchie Anst_Pumpe  */
         /* ================================== */
         
		 PUT_BKV_stBrkBstCtrl(GET_B_temp2);
		 

    #endif          /* SY_BKVP > 1 */

    /* ===================================== */
    /* Begining of sub-Hierarchie Pumpe_err  */
    /* ===================================== */
    #if (SY_HEV > 0)

        if (GETBIT_W(BKV_BrkBSt_CW, 15))
        {
            PUT_B_temp((DSM_GetDscPermission(FId_BKVElVPmp)) ? (FALSE) : (dpbkvu_w_msg < KL_DPBKVUKHV ));
            PUT_B_temp5(!(DSM_GetDscPermission(FId_BKVVSens)));
            PUT_BrkBst_bElMTrqLtd(GET_B_temp || GET_B_temp5);
        }
        else
        {
            CLR_BrkBst_bElMTrqLtd;
        }

    #endif

    /* ===================================== */
    /* Begining of sub-Hierarchie Pumpe_err  */
    /* ===================================== */

    /* ==================================================================================== */
    /*                          end of subfunction PUMPE                                    */
    /* ==================================================================================== */

    /* ==================================================================================== */
    /*                      begin of subfunction B_BKVERSBA                                 */
    /* ==================================================================================== */

    if( GET_BrkBstP_flgOHBV)
    {
        PUT_B_bkvdef(BrkBstP_stCANErr == (uint8)THREE);
    }
    else
    {

		if ( (GET_B_fbkvpa_msg) && !(GET_B_bkvp_msg) )
		{
		    SET_B_def;   
		}
		else
		{
		    if(GET_B_bkvp_msg)
		    {
		     SET_B_def;   
            }
		    else
		    {
		     CLR_B_def;   
       	    }  	     
		      
		}
			if (!GET_B_cdbkvp_msg || !(GET_B_def
            #if ( (SY_BDE > 0) && (SY_BKVP > 1) )  /* ??? */
                || GET_B_bkvanpu
            #endif
           )
            #if (SY_BKVP > 1 && SY_BKV == 2)
                || GET_B_ebkvp_msg
            #endif
           )
           {
                SET_B_bkvdef;
           }
           else
           {
                CLR_B_bkvdef;
           }
    }

    
	PUT_B_bkvkrdd_msg( (GETBIT_W(BKV_BrkBSt_CW, 12)) && (dpbkvu_w_msg < KL_DPBKVKRDD) );

     if( (tnst_w_msg > KW_TDBKVSTED)
        #if (SY_BKVP > 1)
            && (GET_B_bkvdef || GET_B_bkvkrdd_msg)
        #endif
      )
     {
        SET_B_bkversba;
     }
     else
     {
        CLR_B_bkversba;
     }
     /* ==================================================================================== */
     /*                          end of subfunction B_BKVERSBA                               */
     /* ==================================================================================== */

     /* ==================================================================================== */
     /*                      begin of subfunction KATHEIZEN_D                                */
     /* ==================================================================================== */

     if(GET_B_bkvdef)
     {
         dpbkvuk_w = dpobzw_w;
     }
     else
     {
         dpbkvuk_w = dpkrobzw_w;
     }

     dpbkvukb_w = add_U16S16_U16(dpbkvuk_w,KW_OPBKVUKPUB);

     if (GET_B_temp)
     {
         dpbkvukr_w = dpbkvukb_w;
     }
     else
     {
         dpbkvukr_w = dpbkvuk_w;
     }

     /* ===================================*/
     /* begin of sub-subfunction KAT_D_HYS */
     /* ===================================*/

     if (dpbkvu_w_msg > (add_U16U16_U16(dpbkvukr_w,KW_PBKVKREHY)))
     {
         CLR_B_pbkvmn;
         katd_tdbkvp_ton = 0;
         tdpbkvmn_ton = 0;
     }
     else
     {
         temp_w = sub_U16U16_U16(dpbkvtmp_w,dpbkvukr_w);

         if (dpbkvu_w_msg < dpbkvukr_w)      /* condition for both TONs true */
         {
             if (katd_tdbkvp_ton <= tdbkvp_tmp)
             {
                 katd_tdbkvp_ton ++;
             }
             if ((katd_tdbkvp_ton > tdbkvp_tmp) || ((SrvB_Div_U32U32_U16((uint32)BrkBst_pInManJetPmp << 8,(uint32) 100 ) > temp_w)))
             {
                     if (tdpbkvmn_ton < KW_TDPBKVMN)
                     {
                         tdpbkvmn_ton ++;
                     }
                     else
                     {
                         SET_B_pbkvmn;
                         tepbkvmn_toff = 0;
                     }
             }
         }
         else
         {
            katd_tdbkvp_ton = 0;
            tdpbkvmn_ton = 0;
         }

     }

     if (!GET_B_pbkvmn && (tepbkvmn_toff <= KW_TEPBKVMN))
     {
        tepbkvmn_toff ++;
     }
     /* ================================ */
     /* end of sub-subfunction KAT_D_HYS */
     /* ================================ */

     if ((tepbkvmn_toff <= KW_TEPBKVMN) && GET_B_bkversba)       /* delay not yet reached */
     {
         SET_B_pbkvna;
     }
     else
     {
         CLR_B_pbkvna;
     }

     psbkv_w = sub_U16U16_U16(BKV_pBrkBStAmb, add_U16U16_U16((Word)KW_DPBKVUS << 7, dpbkvukr_w));

     if (GET_B_pbkvna && (GETBIT_W(BKV_BrkBSt_CW, 8)))
     {
         
		 SET_B_bkvleer_msg;
         SET_B_bkvdkhab_msg;
         psbkvdkh_w_msg = psbkv_w;
     }
     else
     {
         
		 CLR_B_bkvleer_msg;
         CLR_B_bkvdkhab_msg;
         psbkvdkh_w_msg = PSMX_INI;
     }

     #if ((BKVSWTECU_SY > 0) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE))
        /* 2SG */
        if (MSBKV_SY != HESrv_stMSid)
        {
            rlmxbkv_w_msg = rlmxbkvc_w_msg;
        }
        else
     #endif
        {
            /* 1SG */
            rlmxbkv_w_msg = (uint16)( (uint32)(sub_U16U16_U16(psbkvdkh_w_msg, pbrint_w_msg) * fupsrl_w_msg) >> 17);
        }

     /* ==================================================================================== */
     /*                          end of subfunction KATHEIZEN_D                              */
     /* ==================================================================================== */


     /* ==================================================================================== */
     /*                      begin of subfunction KATHEIZEN_N                                */
     /* ==================================================================================== */

     if(GET_B_bkvdef)
     {
         dpbunkh_w = dpkhzw_w;
     }
     else
     {
         dpbunkh_w = dpkrkhzw_w;
     }

     dpbunkhb_w = add_U16S16_U16(dpbunkh_w,KW_OPBKVUKNKH);

     if (GET_B_temp)
     {
         dpbkvukh_w = dpbunkhb_w;
     }
     else
     {
         dpbkvukh_w = dpbunkh_w;
     }

     /* ===================================*/
     /* begin of sub-subfunction KAT_N_HYS */
     /* ===================================*/

     if (dpbkvu_w_msg > (add_U16U16_U16(dpbkvukh_w, KW_PBKVKREHY)))
     {
         CLR_B_bkvnkha;
         katn_tdbkvp_ton = 0;
         tdbkvnkhab_ton = 0;
     }
     else
     {
         temp_w = sub_U16U16_U16(dpbkvtmp_w, dpbkvukh_w);

         if (dpbkvu_w_msg < dpbkvukh_w)
         {
             if (katn_tdbkvp_ton <= tdbkvp_tmp)
             {
                 katn_tdbkvp_ton ++;
             }

             if ((katn_tdbkvp_ton > tdbkvp_tmp) || ((SrvB_Div_U32U32_U16((uint32)BrkBst_pInManJetPmp << 8,(uint32) 100 ) > temp_w) ))
             {
             /*  cond.(dpbkvu_w_msg < dpbkvukh_w) + delay = true or cond. dpbkvu_w_msg < dpbkvukh_w = true */
                 if (tdbkvnkhab_ton < KW_TDBKVNKHAB)
                 {
                     tdbkvnkhab_ton ++;
                 }
                 else
                 {
                     SET_B_bkvnkha;
                     tebkvnkha_toff = 0;
                 }
             }
         }
         else
         {
            katn_tdbkvp_ton = 0;
            tdbkvnkhab_ton = 0;
         }
     }

     if (!GET_B_bkvnkha && (tebkvnkha_toff <= KW_TDBKVNKHAB))
     {
         tebkvnkha_toff ++;
     }

     /* ================================ */
     /* end of sub-subfunction KAT_N_HYS */
     /* ================================ */

     #if ((BKVSWTECU_SY > 0) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE))
        /* 2 SG */
        if (MSBKV_SY != HESrv_stMSid)
        {
          PUT_B_bkvnkhab_msg(GET_B_bkvnkhac_msg);
        }
        else
     #endif
        {
            /* 1 SG */
            if (tebkvnkha_toff > KW_TDBKVNKHAB)     /* delay reached */
            {
				CLR_B_bkvnkhab_msg;
            }
            else
            {
				PUT_B_bkvnkhab_msg(GET_B_bkversba && (GETBIT_W(BKV_BrkBSt_CW, 10)));
            }
         }

     /* ==================================================================================== */
     /*                          end of subfunction KATHEIZEN_N                              */
     /* ==================================================================================== */


     /* ==================================================================================== */
     /*                          begin of subfunction BDE                                    */
     /* ==================================================================================== */

     #if ((BKVSWTECU_SY > 0) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE))
         /* 2 SG */
         if (MSBKV_SY != HESrv_stMSid)
         {
            psmxbkvg_w_msg = psmxbkvc_w_msg;
            psmxbkvg_msg = (Byte)(psmxbkvg_w_msg >> 8);
         }
         else
     #endif
         {
            /* 1 SG */
            if (!(GETBIT_W(BKV_BrkBSt_CW, 1)) && ( GET_B_pbkvna
                #if ((SY_BDE > 0) && (SY_BKVP > 1))
                    || ( GET_B_bkvanpu && ( !GET_B_kh_msg || (GETBIT_W(BKV_BrkBSt_CW, 13)) ) )
                #endif
                )
            )
            {
                /* note: psbkv_w is only calculated if B_pbkvna = true in subfunction KATHEIZEN_D */
                psmxbkvg_w_msg = psbkv_w;
                psmxbkvg_msg = (Byte)(psmxbkvg_w_msg >> 8);
            }
            else
            {
                psmxbkvg_w_msg = PSMX_INI;
                psmxbkvg_msg = MAXBYTE;
            }
         }


     #if (SY_BDE > 0)                    /* calc. of B_bkvnhom only for BDE-systems */
        #if ((BKVSWTECU_SY > 0) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE))
            /* 2 SG */
            if (MSBKV_SY != HESrv_stMSid)
            {
                
				PUT_B_bkvnhom_msg(GET_B_bkvnhomc_msg);
            }
            else
        #endif
            {
                /* 1 SG */
                #if ((SY_VD == 2)&&(SY_VDEO == 2))
                        /* Umrechnung tpndk_w [0...<5120 hPa], q= 5120/2^16 hPa */
                    if (  !GET_CoEOM_bHOM && ( (psmxbkvg_w_msg >> 1 ) < pndk_w_msg )   )
                #else
                        /* Umrechnung ps_w [0...<2560hPa], 1Inc = 2560hPa / 65536 */
                    if (  !GET_CoEOM_bHOM && (psmxbkvg_w_msg < ps_w_msg)  )  /* ps_w Umrechnung [0...<2560hPa], 1Inc = 2560hPa / 65536 */
                #endif
                    {
                        if (tvbkvnhom_ton < KW_TVBKVNHOM)
                        {
                            tvbkvnhom_ton ++;
                        }
                        else
                        {
                            
							SET_B_bkvnhom_msg;
							
                        }
                    }
                    else
                    {
						CLR_B_bkvnhom_msg;
                        tvbkvnhom_ton = 0;
                    }
            }
     #endif

     /* ==================================================================================== */
     /*                          end of subfunction BDE                                      */
     /* ==================================================================================== */

     /* ==================================================================================== */
     /*                      begin of subfunction KOMPRESSOR                                 */
     /* ==================================================================================== */

     if(GET_B_bkvdef)
     {
         dpbukk_w  = dpkazw_w;
     }
     else
     {
         dpbukk_w  = dpkrkazw_w;
     }

     dpbukkb_w  = add_U16S16_U16(dpbukk_w,KW_OPBKVUKKB);

     if (getErf(DFP_BREMS) || (Brk_st == 3))
     {
         dpbkvukk_w = dpbukkb_w;
     }
     else
     {
         dpbkvukk_w = dpbukk_w;
     }

     /* ================================ */
     /* begin of sub-subfunction KOM_HYS */
     /* ================================ */

     if (dpbkvu_w_msg > (add_U16U16_U16(dpbkvukk_w,KW_PBKVKREHY)))
     {
         CLR_B_bkvkoma;
         komp_tdbkvp_ton = 0;
         tdbkvkomab_ton = 0;
     }
     else
     {
         temp_w = sub_U16U16_U16(dpbkvtmp_w, dpbkvukk_w);

         if (dpbkvu_w_msg < dpbkvukk_w)
         {
             if (komp_tdbkvp_ton <= tdbkvp_tmp)
             {
                 komp_tdbkvp_ton ++;
             }

             if ((komp_tdbkvp_ton > tdbkvp_tmp) || ((SrvB_Div_U32U32_U16((uint32)BrkBst_pInManJetPmp << 8,(uint32) 100 ) > temp_w) ))
             {
             /*  cond.(dpbkvu_w_msg < dpbkvukk_w) + delay = true or cond. dpbkvu_w_msg < dpbkvukk_w = true */
                 if (tdbkvkomab_ton < KW_TDBKVKOMAB)
                 {
                     tdbkvkomab_ton ++;
                 }
                 else
                 {
                     SET_B_bkvkoma;
                     tebkvkomab_toff = 0;
                 }
             }
         }
         else
         {
            komp_tdbkvp_ton = 0;
            tdbkvkomab_ton = 0;
         }

     }

     if (!GET_B_bkvkoma && (tebkvkomab_toff <= KW_TEBKVKOMAB))
     {
         tebkvkomab_toff ++;
     }
     /* ================================ */
     /* end of sub-subfunction KOM_HYS   */
     /* ================================ */

     if ( (tebkvkomab_toff <= KW_TEBKVKOMAB) && GET_B_bkversba && ((GETBIT_W(BKV_BrkBSt_CW, 6))|| GET_B_kh_msg) )
     {
         temp_w = KF_KFKOMABNPU;
         if (mrfa_w_msg < temp_w)
         { 
             SET_B_bkvkomab_msg;			 /* out of hysteresis false */
         }
         else
         {
             if (mrfa_w_msg > add_U16U16_U16(temp_w,KW_MRFAMXKAHY))
             {
                 
				 CLR_B_bkvkomab_msg;
             }
         }
     }
     else
     {
         
		 CLR_B_bkvkomab_msg;
		 
     }

     /* ==================================================================================== */
     /*                      end of subfunction KOMPRESSOR                                   */
     /* ==================================================================================== */

     /* ==================================================================================== */
     /*                      begin of subfunction RESTGAS                                    */
     /* ==================================================================================== */

     if(GET_B_bkvdef)
     {
         dpbuknw_w = dpnwzw_w;
     }
     else
     {
         dpbuknw_w = dpkrnwzw_w;
     }

     dpbuknwb_w = add_U16S16_U16(dpbuknw_w,KW_OPBKVUKNWB);

     if (GET_B_temp)
     {
         dpbkvunw_w = dpbuknwb_w;
     }
     else
     {
         dpbkvunw_w = dpbuknw_w;
     }

     /* ==================================== */
     /* begin of sub-subfunction RESTGAS_HYS */
     /* ==================================== */
     if (dpbkvu_w_msg > (add_U16U16_U16(dpbkvunw_w,KW_PBKVKREHY)))
     {
         CLR_B_bkvnwum;
         rest_tdbkvp_ton = 0;
         tdbkvnwab_ton = 0;
     }
     else
     {
         temp_w = sub_U16U16_U16(dpbkvtmp_w, dpbkvunw_w);

         if (dpbkvu_w_msg < dpbkvunw_w)
         {
             if (rest_tdbkvp_ton <= tdbkvp_tmp)
             {
                 rest_tdbkvp_ton ++;
             }

             if ((rest_tdbkvp_ton > tdbkvp_tmp) || (SrvB_Div_U32U32_U16((uint32)BrkBst_pInManJetPmp << 8,(uint32) 100) > temp_w ))
             {
                 if (tdbkvnwab_ton < KW_TDBKVNWAB)
                 {
                     tdbkvnwab_ton ++;
                 }
                 else
                 {
                     SET_B_bkvnwum;
                     tebkvnwab_toff = 0;
                 }
             }
         }
         else
         {
             rest_tdbkvp_ton = 0;
             tdbkvnwab_ton = 0;
         }
     }

     if (!GET_B_bkvnwum && (tebkvnwab_toff <= KW_TEBKVNWAB))
     {
         tebkvnwab_toff ++;
     }
     /* ================================== */
     /* end of sub-subfunction RESTGAS_HYS */
     /* ================================== */

     #if ((BKVSWTECU_SY > 0) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE))
         /* 2 SG */
         if (MSBKV_SY != HESrv_stMSid)
         {
             
			 PUT_B_bkvnwab_msg(GET_B_bkvnwabc_msg);
			 
         }
         else
     #endif
         {
         /* 1 SG */
            if ((tebkvnwab_toff <= KW_TEBKVNWAB) && GET_B_bkversba && (GET_B_ll_msg || !(GETBIT_W(BKV_BrkBSt_CW, 4)))
                                                                  && (GET_B_kh_msg || !(GETBIT_W(BKV_BrkBSt_CW, 5))))
            {
                
				PUT_B_bkvnwab_msg(GETBIT_W(BKV_BrkBSt_CW, 7));
                PUT_B_bkvagrab_msg (GETBIT_W(BKV_BrkBSt_CW, 9));
            }
            else
            {
                
				CLR_B_bkvnwab_msg;
				CLR_B_bkvagrab_msg;
            }
         }

     /* ==================================================================================== */
     /*                      end of subfunction RESTGAS                                  */
     /* ==================================================================================== */

     /* ============================================= */
     /*      begin of subfunction vacuum value        */
     /* ============================================= */

     if ((GET_B_kl15_msg) && (dpbkvu_w_msg < KW_DPBKVTHRES))
     {
        if(temp_u16 >= KW_TDBKVEP)
        {
            Brk_stBrkBstWarn = TRUE;
        }
        else
        {
            temp_u16++;
        }
     }
     else
     {
        Brk_stBrkBstWarn = FALSE;
        temp_u16 = 0;
     }

     /* ==================================================================================== */
     /*                      end of subfunction vacuum value                                 */
     /* ==================================================================================== */



        /* ==================================================================================== */
        /*                      begin of sub-Hierarchy HYBRID                                   */
        /* ==================================================================================== */
     #if ((SY_HEV > 0) || (SY_STASTO > 0))
		
		if(BKV_swtPmpActvnEnbl_C)
		    {
			#if (TBRKBSTP_SC==1)
              {
				  temp_st = GET_B_InhbPmp_T_msg;

		      }
			#else
		      {
				 temp_st = 0;

		      }
			#endif
			}
		else
			{	
				temp_st = GET_B_bkvdef;
			}

        stEngStrt = (bool)(VehV_v < BKV_vThresEngStrt_C) ;
         if(GETBIT_B(BKV_swtSelAgPres_CW,0))
                                             /* Codeword is true */
         {

            #if ((STSP_SY>0) && (SY_BKVMP==1))  /* Check for system constant*/
                #if ( SY_HEV > 0)

                    if (SrvX_TrnOffDly((stEngStrt), &tiOldSt, (KW_TEBKVHALT * 20000), DT ))
                    {

                #endif
                        if(BKV_swtCANVer_C > 0)
                        {
                            if((DSM_GetDscPermission(FId_BKVPhiSlpVld) && (Com_stPhiSlp==1)))
                            {
                                slpbkv_w = Com_aPhiSlp;
                            }
                            else
                            {
                                slpbkv_w = BKV_aDflSlpPresVal_C;
                            }

                            pSlpPres = KL_BKV_aTransfSlpPres_CUR;
                        }
                        else
                        {
                        /*calculation based on angle information*/

                            if((DSM_GetDscPermission(FId_BKV_phiRoad)))
                            {
                                agbkv_w = ACCI_phiRoad;
                            }
                            else
                            {
                                agbkv_w = BKV_phiDflVal_C;
                            }

                            pSlpPres = KL_BKV_phiTransfAgPres_CUR;

                        }
                        dpbukhe_w =  pSlpPres;

                #if ( SY_HEV > 0)
                    }
                    else
                    {
                        if(temp_st)
                        {
                            dpbukhe_w = dphezw_w;

                        }
                        else
                        {
                            dpbukhe_w = dpkrhezw_w;
                        }
                    }

                #endif

            #else               /* If system constant is not true,do same as if codeword not true */

                if(temp_st)
                {
                    dpbukhe_w = dphezw_w;
                }
                else
                {
                    dpbukhe_w = dpkrhezw_w;
                }

            #endif
         }
         else
         {
            if(temp_st)
            {
                dpbukhe_w = dphezw_w;
            }
            else
            {
                dpbukhe_w = dpkrhezw_w;
            }
         }

         dpbukheb_w = add_U16S16_U16(dpbukhe_w,KW_OPBKVUKHE);

         if (GET_B_temp)
         {
            dpbkvuhe_w = dpbukheb_w;
         }
         else
         {
            dpbkvuhe_w = dpbukhe_w;
         }

         /* ==================================== */
         /* begin of sub-subfunction HYBRID_HYS  */
         /* ==================================== */



         if (dpbkvu_w_msg > (add_U16U16_U16(dpbkvuhe_w,KW_PBKVKREHY)))
         {
             CLR_B_bkvhea;
             hybrid_tdbkvp_ton = 0;
             tdbkvhean_ton = 0;
             tdbkvhean_ton2 = 0;
			 #if (TBRKBSTP_SC==1)
			 tdbkvhean_ton3 = 0;
			 #endif
         }
         else
         {
             temp_w = sub_U16U16_U16(dpbkvtmp_w, dpbkvuhe_w);

             if (dpbkvu_w_msg < dpbkvuhe_w)
             {
                 if (hybrid_tdbkvp_ton <= tdbkvp_tmp)
                 {
                     hybrid_tdbkvp_ton ++;
                 }

                 if ((hybrid_tdbkvp_ton > tdbkvp_tmp) || ((SrvB_Div_U32U32_U16((uint32)BrkBst_pInManJetPmp << 8,(uint32) 100 ) > temp_w) ))
                 {
				 
					if(BKV_swtPmpActvnEnbl_C)
					{
						#if (TBRKBSTP_SC==1)
					
						_stTemp = GET_B_InhbPmp_T_msg;
						
						if(_stTemp)
						{
							tdbkvhean_ton = 0;
							tdbkvhean_ton2 = 0;
							if(tdbkvhean_ton3 < KW_TDBKVHEAN3)
							{
								tdbkvhean_ton3 ++;
							}
							else
							{
								SET_B_bkvhea;
								tebkvhean_toff = 0;
							}
						}
						else
						{
						_stTemp = FALSE;
						}
					
						#else
					
						_stTemp = FALSE;
					
						#endif
					}
					else
					{
						_stTemp = FALSE;
					}
					
					if(!(_stTemp))
					{
					
						if (stEngStrt == TRUE)
						{
							tdbkvhean_ton = 0;
							#if (TBRKBSTP_SC==1)
							tdbkvhean_ton3 = 0;
							#endif
							if (tdbkvhean_ton2 <  KW_TDBKVHEAN2 )
							{
								tdbkvhean_ton2 ++;
							}
							else
							{
								SET_B_bkvhea;
								tebkvhean_toff = 0;
							}
						}
						else
						{
							tdbkvhean_ton2 = 0;
							#if (TBRKBSTP_SC==1)
							tdbkvhean_ton3 = 0;
							#endif
							if (tdbkvhean_ton < KW_TDBKVHEAN)
							{
								tdbkvhean_ton ++;
							}
							else
							{
								SET_B_bkvhea;
								tebkvhean_toff = 0;
							}
						}
					
					}

                }
             }
             else
             {
                hybrid_tdbkvp_ton = 0;
                tdbkvhean_ton = 0;
				tdbkvhean_ton2 = 0;
				#if (TBRKBSTP_SC==1)
				tdbkvhean_ton3 = 0;
				#endif
             }
        }

         if (!GET_B_bkvhea && (tebkvhean_toff <= KW_TEBKVHEAN))
         {
             tebkvhean_toff ++;
         }
         /* ================================== */
         /* end of sub-subfunction HYBRID_HYS */
         /* ================================== */
         if((BKV_swtSelDiag_C != FALSE) && (!GET_BrkBstP_flgDiagEnbl))
         {
            
			PUT_B_bkvsta_msg(BKV_stEngStrtReq_C != FALSE);
			
         }
         else
         {
         #if (SY_BKVENGSTINACT == 1)
             if (BKV_swtEEDDisbl_C == 1)
             {
                 
				 PUT_B_bkvsta_msg(((tebkvhean_toff <= KW_TEBKVHEAN)));
				 
             }
             else
             {
                 
				 PUT_B_bkvsta_msg((GET_GlbDa_stVehicleHalt == FALSE) || (tebkvhean_toff <= KW_TEBKVHEAN));
             }

         #else
             
			 PUT_B_bkvsta_msg((GET_GlbDa_stVehicleHalt == FALSE) || (tebkvhean_toff <= KW_TEBKVHEAN));
         #endif
         }

     #endif

     /* ==================================================================================== */
     /*                      end of subfunction HYBRID                                   */
     /* ==================================================================================== */

    #endif  
		
    /* (SY_BKVP > 0) && (SY_BKV != 1) */
}
#define STOP_SECTION_Task_r20ms
#include "pragma.h"

/*{processes...}*/
