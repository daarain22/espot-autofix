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




#define     DMDSTP_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


                           /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
                           /* methods of fault path management          */
                           /*  (defined in <project>.h)                 */
                           /*  (if not necessary remove include line)   */

#include   "misfdet.h"
#include   <dmdstp.d>
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */







/************************************************************************/
/*          check of the system constants used in this module           */
/************************************************************************/
#ifndef DMBV_SY
  #error >>>> 'DMBV_SY' undefined!
#endif
#ifndef FFVE100_SC
  #error >>>> 'FFVE100_SC' undefined!
#endif
#ifndef GBXNPOS_SY
  #error >>>> 'GBXNPOS_SY' undefined!
#endif
#ifndef MISFDET_CYLSELVDI_SC
  #error >>>> 'MISFDET_CYLSELVDI_SC' undefined!
#endif
#ifndef SY_AFIMVAR
  #error '>>>> SY_AFIMVAR undefined!'
#endif
#ifndef SY_AGR                          /* used in BQ */
  #error >>>> 'SY_AGR' undefined!
#endif
#ifndef SY_AGR2                         /* used in BQ */
  #error >>>> 'SY_AGR2' undefined!
#endif
#ifndef SY_AGRKOMP                      /* used in BQ */
  #error >>>> 'SY_AGRKOMP' undefined!
#endif
#ifndef SY_ASR
  #error >>>> 'SY_ASR' undefined!
#endif
#ifndef SY_AUFLAD
  #error >>>> 'SY_AUFLAD' undefined!
#endif
#ifndef SY_BDE
  #error >>>> 'SY_BDE' undefined!
#endif
#ifndef SY_DCPV
  #error >>>> 'SY_DCPV' undefined!
#endif
#ifndef SY_DMDATEH                      /* used in BQ */
    #error >>>> 'SY_DMDATEH' undefined (used in BQ)!
#endif
#ifndef SY_DMDBTGT
  #error >>>> 'SY_DMDBTGT' undefined!
#endif
#ifndef SY_DMDFCER                      /* used in BQ */
    #error >>>> 'SY_DMDFCER' undefined!
#endif
#ifndef SY_DMDSEGV
  #error >>>> 'SY_DMDSEGV' undefined!
#endif
#ifndef SY_DMDZAG
  #error '>>>> SY_DMDZAG undefined!'
#endif
#ifndef SY_DMDZMS
  #error '>>>> SY_DMDZMS undefined!'
#endif
#ifndef SY_DNWKW        /* used in BQ */
  #error >>>> 'SY_DNWKW' undefined!
#endif
#ifndef SY_DSU
  #error >>>> 'SY_DSU' undefined!
#endif
#ifndef SY_DSVDK
  #error >>>> 'SY_DSVDK' undefined!
#endif
#ifndef SY_FAEVZUE
  #error '>>>> SY_FAEVZUE undefined!'
#endif
#ifndef SY_FFV
  #error '>>>> SY_FFV undefined!'
#endif
#ifndef SY_FONAZNM
  #error >>>> 'SY_FONAZNM' undefined!
#elif ((SY_FONAZNM > 8) || (SY_FONAZNM < 2))
  #error >>>> 'SY_FONAZNM > 8 or SY_FONAZNM < 2' not supported for DMD
#endif
#ifndef SY_HEV
  #error >>>> 'SY_HEV' undefined!
#endif
#ifndef SY_HMB
  #error >>>> 'SY_HMB' undefined!
#endif
#ifndef SY_HMM
  #error >>>> 'SY_HMM' undefined!
#endif
#ifndef SY_HOS
  #error >>>> 'SY_HOS' undefined!
#endif
#ifndef SY_INI_OBD
  #error >>>> 'SY_INI_OBD' undefined!
#endif
#ifndef SY_INJADKM
  #error >>>> 'SY_INJADKM' undefined!
#endif
#ifndef SY_LS
  #error >>>> 'SY_LS' undefined!
#endif
#ifndef SY_LUSRKR
  #error >>>> 'SY_LUSRKR' undefined!
#endif
#ifndef SY_MISAFON
  #error >>>> 'SY_MISAFON' undefined!
#endif
#ifndef SY_MISAKOR
  #error >>>> 'SY_MISAKOR' undefined!
#endif
#ifndef MISFDET_REDFCT_SC
  #error >>>> 'MISFDET_REDFCT_SC' undefined!
#endif
#ifndef MISFDET_ROUGHROADTYP_SC
  #error >>>> 'MISFDET_ROUGHROADTYP_SC' undefined!
#endif
#ifndef MISFDET_VAR_SY
  #error >>>> 'MISFDET_VAR_SY' undefined!
#endif
#ifndef SY_MSGRED
  #error >>>> 'SY_MSGRED' undefined!
#endif
#if (MISFDET_VAR_SY == 11) 
	#ifndef SY_MDRIVE
		#error >>>> 'SY_MDRIVE' undefined!
	#endif
#endif
#ifndef SY_NG
  #error >>>> 'SY_NG' undefined!
#endif
#ifndef SY_NWGA   /* used in BQ */
  #error >>>> 'SY_NWGA' undefined!
#endif
#ifndef SY_NWGA2   /* used in BQ */
  #error >>>> 'SY_NWGA2' undefined!
#endif
#ifndef SY_NWGE   /* used in BQ */
  #error >>>> 'SY_NWGE' undefined!
#endif
#ifndef SY_NWGE2   /* used in BQ */
  #error >>>> 'SY_NWGE2' undefined!
#endif
#ifndef SY_NWS
  #error >>>> 'SY_NWS' undefined!
#endif
#ifndef SY_NWSA
  #error >>>> 'SY_NWSA' undefined!
#endif
#ifndef SY_OBDBR05   /* used in BQ */
  #error >>>> 'SY_OBDBR05' undefined!
#endif
#ifndef SY_SCH
  #error >>>> 'SY_SCH' undefined!
#endif
#ifndef ECUNUM_SY
  #error >>>> 'ECUNUM_SY' undefined!
#elif (ECUNUM_SY > 2)
  #error >>>>  'ECUNUM_SY' > 2 not supported for DMD
#endif
#ifndef SY_SKH
  #error >>>> 'SY_SKH' undefined!
#endif
#ifndef SY_STA
  #error >>>> 'SY_STA' undefined!
#endif
#ifndef SY_STASTO
  #error '>>>> SY_STASTO undefined!'
#endif
#ifndef SY_STERVK
  #error >>>> 'SY_STERVK' undefined!
#endif
#ifndef SY_SU
  #error >>>> 'SY_SU' undefined!
#endif
#ifndef SY_SUV
  #error >>>> 'SY_SUV' undefined!
#endif
#ifndef SY_VVT
  #error >>>> 'SY_VVT' undefined!
#endif
#ifndef SY_ZGST
  #error '>>>> SY_ZGST undefined!'
#endif
#ifndef MISFDET_NUMCYLMAX_SC
  #error >>>> 'MISFDET_NUMCYLMAX_SC' undefined!
#elif (MISFDET_NUMCYLMAX_SC > 12)
  #error '>>>> MISFDET_NUMCYLMAX_SC exceeded!'
#endif
#ifndef TRA_CVT_SY
  #error >>>> 'TRA_CVT_SY' undefined!
#endif
#ifndef STNETH_SY
  #error >>>> 'STNETH_SY' undefined!
#endif
#ifndef VERSSTOPMISFGDETNBYINJ_SY
  #error >>>> 'VERSSTOPMISFGDETNBYINJ_SY' undefined!
#elif ((VERSSTOPMISFGDETNBYINJ_SY == 0) && (SY_BDE == 1) && (SY_CNG == 0))
  #error >>>> if 'SY_BDE' > 0 and 'SY_CNG' = 0, 'VERSSTOPMISFGDETNBYINJ_SY' has to be set to 1
#endif



/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

#if(NUMCYLCAL_SY == 0)
    #define _TSKDELAY_SY_    TSKDELAY_SY    
#else
    #define _TSKDELAY_SY_    tskdelay   
#endif

#define ALLCYL_MASK (uint8)((1<<(MISFDET_NUMCYLECU_SC))-1)
#if (MISFDET_CYLSELVDI_SC == 0)
static uint32 cnt_ones(uint32 in);
#endif
static sint16 calc_gradient_mi(uint16 input, sint32 timediff);

/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/
void dmdstp_ini(void);
void dmdstp_IniEnd(void);
void dmdstp_inisyn(void);
void dmdstp_firstsyn(void);
void dmdstp_syn(void);
void dmdstp_10ms(void);
void dmdstp_20ms(void);
void dmdstp_50ms(void);
void dmdstp_100ms(void);

/****************************************************************
process: dmdstp_ini(void)
purpose:
****************************************************************/
#define START_SECTION_Task_rini
#include "pragma.h"
void dmdstp_ini(void)
{
    /* Removed "commented-out" code according to MISRA2 rule 2.4 */

    if(!GET_B_cdmd)
    {
        SET_B_mdstop;
#if(SY_SCH==1)
        if(!GET_B_cwzgst)
        {
            SET_B_mdzgstp;
        }
#else
        SET_B_mdzgstp;
#endif
    }

    SET_B_com2;
    SET_B_stpon;
    SET_B_milstp;
    SET_B_stdmd;
    MisfDet_dlyDiCnd = _TSKDELAY_SY_ + MisfDet_cylCor;
    wmilstp_w = wlustop_w = (uint32)((2ul<<MisfDet_dlyDiCnd)-1);
#if ( SY_NG > 0)

	PUT_B_gasreqOld(GET_B_gasreq);

#endif
    DSCHED_setReady(FID_FONSTP);
}
#define STOP_SECTION_Task_rini
#include "pragma.h"


/****************************************************************
process: dmdstp_ini2(void)
purpose:
****************************************************************/
#define START_SECTION_Task_rini2
#include "pragma.h"
void dmdstp_IniEnd(void)
{
    if( tengstdmd < KW_TMSTDMD)
    {
        SET_B_tmstdmd;
    }
}
#define STOP_SECTION_Task_rini2
#include "pragma.h"

/****************************************************************
process: dmdstp_inisyn(void)
purpose:
****************************************************************/
#define START_SECTION_Task_rinisyn
#include "pragma.h"
void dmdstp_inisyn(void)
{
    SET_B_com2;
    SET_B_stpon;
    SET_B_milstp;
}
#define STOP_SECTION_Task_rinisyn
#include "pragma.h"


/****************************************************************
process: dmdstp_firstsyn(void)
purpose:
****************************************************************/
#define START_SECTION_Task_rfirstsyn
#include "pragma.h"
void dmdstp_firstsyn(void)
{
#if (SY_STASTO > 0)
    if(GET_EngStrt_bFrstStrtEnd)
    {
        SET_B_dmdrestrt;
    }
    SET_B_stdmd;
#endif
}
#define STOP_SECTION_Task_rfirstsyn
#include "pragma.h"

/****************************************************************
process: dmdstp_syn(void)
purpose:
****************************************************************/
#define START_SECTION_Task_rsyn
#include "pragma.h"
void dmdstp_syn(void)
{
    sint16 nmot_wsyn = Epm_nEng;
#if (ECUNUM_SY == 2)    
    uint8 zzylInj;
    
    zzylInj = (uint8)(zzyllfb + ( (1u + _TSKDELAY_SY_ + MisfDet_cylCor) + KW_INJ2TSDEL)); /* + 1 because raster delay of zzyllfb */
    while (zzylInj >= MISFDET_NUMCYLENG_SC)
    {
        zzylInj -= MISFDET_NUMCYLENG_SC;
    }
#endif    

    MisfDet_dlyDiCnd = _TSKDELAY_SY_;
    if(GETBIT_B(KW_CWSTPCNF2, 5))
    {
        MisfDet_dlyDiCnd += MisfDet_cylCor;
    }

    if (!GET_B_mdzgstp)         /* break */         /*  1/syn */
    {

    /***********************************************************/
    /*  block dmdstp-delay-lustop  -  calculation of B_stdmd   */
    /***********************************************************/
        if(KW_CWSTDMD == 1)                         /*  2/syn */
        {
#if(SY_STA==1)
            PUT_B_stdmd(GET_EngStrt_bStrt || GET_B_sta);
#else
            PUT_B_stdmd(GET_EngStrt_bStrt);
#endif
        }
        else
        {
            if((nmot_wsyn > KW_NSTDMD)
#if ( SY_STASTO > 0 )
               || ( GET_B_dmdrestrt && (zzaehl > 0) )
#endif
            )
            {
                CLR_B_stdmd;
            }
        }


        /**********************************************************************/
        /*  blocks: zero-load & gradients  -  counters                        */
        /**********************************************************************/
        if(GET_B_stdmd)                                 /*  3/syn */
        {
#if (SY_STASTO > 0)
            stpon_ctr = (GET_B_dmdrestrt ? KW_AZRESTPON : KW_AZSTPON);
#else
            stpon_ctr = KW_AZSTPON;
#endif
            SET_B_stpon;                                /*  4/syn */

            stmil_ctr = KW_AZSTMIL;
        }
        else
        {
            if(stpon_ctr != 0)
            {
                stpon_ctr--;
                SET_B_stpon;                            /*  4/syn */
            }
            else
            {
                CLR_B_stpon;
            }

            if ( stmil_ctr != 0 )
            {
                stmil_ctr--;
            }
        }

    /***********************************************************/
    /*  block dmdstp-delay-lustop  -  calculation of favralu   */
    /***********************************************************/
        if(GET_B_stdmd || GET_B_stpon)
        {
#if (SY_STASTO > 0)
            favralu = (GET_B_dmdrestrt ? KW_AZRESTLU : KW_AZSTLU);
#else
            favralu = KW_AZSTLU;
#endif
        }
        else
        {
                    favralu = (uint8)(KW_AVRALU * MISFDET_NUMCYLENG_SC);

        }

    /***********************************************************/
    /*  block dmdstp-rough-road  -  calculation of B_swe       */
    /***********************************************************/
      #if   (MISFDET_ROUGHROADTYP_SC == 0)
        CLR_B_swe;
      #elif (MISFDET_ROUGHROADTYP_SC == 1)
        PUT_B_swe(GET_MisfDet_flgRoughRoad);      
      #elif (MISFDET_ROUGHROADTYP_SC == 2)
        PUT_B_swe(GET_B_swe_c);
      #elif (MISFDET_ROUGHROADTYP_SC == 3)
        PUT_B_swe(GET_B_swe_s);
      #elif (MISFDET_ROUGHROADTYP_SC == 4)
        PUT_B_swe(GET_B_swe_k);
      #elif (MISFDET_ROUGHROADTYP_SC == 5)
        PUT_B_swe((GET_Brk_flgWhlAccLim ) && (DSM_GetDscPermission(FId_MisfDetBrkFlgWhlAccLim)) );   
	  #elif (MISFDET_ROUGHROADTYP_SC == 6)
	  PUT_B_swe(GETBIT_B(KW_CWSTPCNF,3)? GET_B_swe_c:((GET_Brk_flgWhlAccLim ) && (DSM_GetDscPermission(FId_MisfDetBrkFlgWhlAccLim)) ));
      #endif
    /***********************************************************/
    /*  block injection cut off                                */
    /***********************************************************/
#if ((SY_BDE > 0) && (SY_DMDZAG !=1))
        if (GETBIT_B(KW_CWSTPCNF2, 1))
        {
            if (!GET_InjSys_flgNoInjReq)
            {
                CLR_MisfDet_bComplInjCutOff;
            }
            if ((evz_austot & ALLCYL_MASK) == ALLCYL_MASK )
            {
                SET_MisfDet_bComplInjCutOff;
            }
        }
        else
        {
            CLR_MisfDet_bComplInjCutOff;
        }
#endif

    /*********************************************************/
    /*  block dmdstp-rough-road  -  calculation of B_com2    */
    /*********************************************************/
        if(GET_B_swe || GET_B_stdmd ||
#if (SY_HEV > 0)
           GET_B_ElmMisaLi ||
#endif
           #if(SY_SCH==1)
             (GET_CoEOM_bTransActv && GETBIT_B(KW_CWSTPNOT2, 7)) ||
           #endif
		   #if(SY_NG >0)
		     GET_B_mdsptstp ||
		   #endif
           GET_B_com2_10_loc ||
           (GETBIT_B(KW_CWSTPCNF, 7) && (GET_B_koe != GET_B_koe_old)) ||
           (!GET_B_tsbready) ||
           (GET_B_fa && GETBIT_B(KW_CWSTPNOT2, 3))
          )
        {
            SET_B_com2;                                 /* 10/syn */
        }
        else
        {
            CLR_B_com2;
        }

        PUT_B_koe_old(GET_B_koe);

        /**************************************************************/
        /*  block dmdstp-main -  delay of B_hmbzylsy               */
        /**************************************************************/
#if (SY_HMB > 0)
    if (GETBIT_B(KW_CWSTPCNF2, 0))
    {
        if(GET_B_hmbzylsy && !GET_B_hmbzylsy_old)
        {
            hmbcntr = KW_HEMTRANDLY;
        }
        else if(!GET_B_hmbzylsy && GET_B_hmbzylsy_old)
        {
            hmbcntr = KW_FEMTRANDLY;
        }
        else
        {
            if (hmbcntr > 0)
            {
                hmbcntr--;
            }
        }
        PUT_B_tempcntr(hmbcntr > 0);
        PUT_B_hmbdmdstp(!GET_B_tempcntr && GET_B_tempcntr_old);
        PUT_B_hmbzylsy_old(GET_B_hmbzylsy);
        PUT_B_tempcntr_old(GET_B_tempcntr);
    }
    else
    {
        CLR_B_hmbdmdstp ;
    }
#endif
    /**************************************************************/
    /*  block dmdstp-main  -  calculation of B_com1               */
    /**************************************************************/

        if(GET_B_com1_10_loc || GET_B_FFcom1  ||
            (
#if ( (SY_BDE > 0) && (SY_DMDZAG != 1) )
                ((!GETBIT_B(KW_CWSTPCNF2,1)) && (!GETBIT_B(KW_CWSTPCNF2,4))) &&
    #if (SY_HMB > 0)
                (!(GETBIT_B(KW_CWSTPCNF2,3) && GET_B_hmbinst)) &&
    #endif
#endif
#if(VERSSTOPMISFGDETNBYINJ_SY == 1)
                (!GET_B_evasldel)
#else
                (!GET_B_evasel)
#endif
            ) ||
#if(SY_FAEVZUE >0)
           (GET_B_fa && GET_B_faevzue) ||
#endif
            (!GET_B_zesync)
#if (SY_HMB > 0)
        ||  (GET_B_hmbdmdstp)
#endif
            )     /* 11/syn */
        {
            SET_B_com1;
            CLR_B_FFcom1;
        }
        else
        {
            CLR_B_com1;
        }
    /**************************************************************/
    /*  block dmdstp-lustop  -  calculation of B_lustp            */
    /**************************************************************/

        if(GET_B_com1 || GET_B_com2
		   || !DSM_GetDscPermission(FID_LUSTP)
          )
        {
            SET_B_lustop_syn_loc;
        }
        else
        {
            CLR_B_lustop_syn_loc;
        }

#if(ECUNUM_SY == 2)                              /* 13/syn */
        PUT_B_lustopt(GET_B_lustop_syn_loc);
#endif

        /**********************************************************/
        /*  block dmdstp-delay-lustop                             */
        /**********************************************************/

        if( GET_B_lustop_syn_loc
#if(ECUNUM_SY == 2)
            || GET_B_lustopc
#endif
        )                           /* 14/syn */
        {
            SET_B_lustops;
            lustop_ctr = favralu;
        }
        else
        {
            if (lustop_ctr != 0)        /* turn-off-delay AVRALU */
            {
                lustop_ctr--;
                SET_B_lustops;                          /* 15/syn */
            }
            else
            {
                CLR_B_lustops;                          /* 15/syn */
            }
        }

        wlustop_w >>= 1;                                /* 16/syn */

        if(GET_B_lustops)
        {
            SETBIT_L(wlustop_w, MisfDet_dlyDiCnd);                                /* 17/syn */
        }
#if ( (SY_BDE > 0) && (SY_DMDZAG !=1) )
        if (GET_MisfDet_bComplInjCutOff && GETBIT_B(KW_CWSTPCNF2, 1))
        {
            SETBIT_L(wlustop_w, (MisfDet_dlyDiCnd + KW_INJ2TSDEL));
        }
#endif
        PUT_B_lustop(GETBIT_L(wlustop_w,0));


    /******************************************************/
    /*  block dmdstp-fokstp  -  calculation of B_fokstp   */
    /******************************************************/

/* Added SY test to get rid of constant FALSE condition warnings */
#if((SY_SCH==1)||(SY_SKH==1)||(SY_HOS==1)||(SY_VVT!=0))
        if(FALSE
    #if(SY_SCH==1)
           || GET_CoEOM_flgStrat
    #endif
    #if(SY_SKH==1)
           || GET_CoEOM_bSPC
    #endif
    #if(SY_HOS==1)
           || GET_B_hos
    #endif
    #if(SY_VVT!=0)
           || GET_B_vvtnlf
    #endif
        )
        {
    #if(ECUNUM_SY==2)
            SET_B_fokstpt;
    #endif
            SET_B_fokstp;
        }
        else
#endif
        {
#if(ECUNUM_SY==2)
            CLR_B_fokstpt;
            PUT_B_fokstp(GET_B_fokstpc);
#else
            CLR_B_fokstp;
#endif
        }


    /******************************************************/
    /*  block dmdstp-fofstp  -  calculation of B_fofstp   */
    /******************************************************/

        if(   GET_B_com2
#if(SY_DMDSEGV > 0)
           || (GET_B_kamfzkh && GETBIT_B(KW_CWSTPNOT2,4))
#endif
           || (GETBIT_B(Brk_st,0)   && GETBIT_B(KW_CWSTPNOT2,0))
           || GET_B_fofstp_10_loc
		   || !DSM_GetDscPermission(FID_FOFSTP)
          )
        {
#if(ECUNUM_SY==2)                                        /* 23/syn */
            SET_B_fofstpt;
#endif                                                  /* 24/syn */
            SET_B_fofstp;
        }
        else
        {
#if(ECUNUM_SY==2)
            CLR_B_fofstpt;
            PUT_B_fofstp(GET_B_fofstpc);
#else
            CLR_B_fofstp;
#endif
        }

    /******************************************************/
    /*  block dmdstp-fonstp  -  calculation of B_fonstp   */
    /******************************************************/

    /******************************************************/
    /*          MisfDet conditions for B_fonstp           */
    /******************************************************/

        PUTBIT_W(MisfDet_stDiFonMisf,0u, GET_B_com1 );            /* DMDSTP internal values for B_fonstp */
        PUTBIT_W(MisfDet_stDiFonMisf,1u, GET_B_com2 );
        PUTBIT_W(MisfDet_stDiFonMisf,2u, GET_B_fokstp );
        PUTBIT_W(MisfDet_stDiFonMisf,3u, GET_B_fonstp_100_loc );

        PUTBIT_W(MisfDet_stDiFonMisf,14u, GET_B_mdarv );          /* other DMD values for B_fonstp */
        PUTBIT_W(MisfDet_stDiFonMisf,15u, GET_B_mderk );

    /******************************************************/
    /*          Engine conditions for B_fonstp            */
    /******************************************************/

        PUTBIT_W(MisfDet_stDiFonEng,0u, GET_B_kr_krdws_10_loc );   
        PUTBIT_W(MisfDet_stDiFonEng,1u, GET_B_kh );
        PUTBIT_W(MisfDet_stDiFonEng,2u, (evz_austot > 0) );
#if ( (SY_BDE > 0) && (SY_DMDZAG !=1) )
        PUTBIT_W(MisfDet_stDiFonEng,3u, GET_InjSys_flgNoInjReq );
#endif
#if (SY_MISAFON > 0)
        PUTBIT_W(MisfDet_stDiFonEng,4u, (midmd < misafon) );
#endif        
#if(SY_HMM==1)
        PUTBIT_W(MisfDet_stDiFonEng,5u, GET_CoEOM_bHLN );
#endif
#if(SY_HMB > 0)
        PUTBIT_W(MisfDet_stDiFonEng,6u, ( GET_B_hmbzylsy || (GETBIT_B(KW_CWSTPCNF2,2) && GET_B_hmbinst )) );
#endif
#if(SY_LUSRKR>0)
        PUTBIT_W(MisfDet_stDiFonEng,7u, (flamlu_w > KW_DMDSCAVENGRATE) );
#endif
#if(SY_INJADKM > 0)                                                 /* Engine adaptations conditions for B_fonstp*/
        PUTBIT_W(MisfDet_stDiFonEng,13u, GET_B_injada );
#endif
#if(SY_ZGST == 2)
        PUTBIT_W(MisfDet_stDiFonEng,14u, GET_B_eazgstv );
#endif
#if(SY_AFIMVAR == 5)
        PUTBIT_W(MisfDet_stDiFonEng,15u, GET_CILCN_bAdapActv );
#endif

    /******************************************************/
    /*        Powertrain conditions for B_fonstp          */
    /******************************************************/
                                                                    
        PUTBIT_B(MisfDet_stDiFonPt,0u, (GET_B_gsch && GETBIT_B(KW_CWSTPNOT2, 5)) ); 
#if(SY_DMDZMS>0)
        PUTBIT_B(MisfDet_stDiFonPt,1u, (GETBIT_B(KW_CWSTPNOT2,1) ? GET_B_zmsblocksus : GET_B_zmsdisturb) );
        PUTBIT_B(MisfDet_stDiFonPt,2u, 0);
#endif

    /******************************************************/
    /*  TempCode for testing new impl. of B_fonstp        */
    /******************************************************/
        if( (MisfDet_stDiFonMisf > 0) || (MisfDet_stDiFonEng > 0) || (MisfDet_stDiFonPt > 0))
        {
            SET_B_fonstpTst;
        }
        else
        {
#if(ECUNUM_SY==2)
            PUT_B_fonstpTst(GET_B_fonstpc);
#else
            CLR_B_fonstpTst;
#endif
        }


        if( GET_B_com1 || GET_B_com2 || GET_B_fokstp || GET_B_fonstp_100_loc
            || GET_B_mdarv || GET_B_mderk
            || GET_B_kr_krdws_10_loc || GET_B_kh
            || (GET_B_gsch && GETBIT_B(KW_CWSTPNOT2, 5))
            || (evz_austot > 0)
#if ( (SY_BDE > 0) && (SY_DMDZAG !=1) )
            || GET_InjSys_flgNoInjReq
#endif
#if (SY_MISAFON > 0)
            ||(midmd < misafon)
#endif
#if(SY_HMM==1)
            || GET_CoEOM_bHLN
#endif
#if(SY_LUSRKR>0)
            || (flamlu_w > KW_DMDSCAVENGRATE)
#endif
#if(SY_HMB > 0)
            || ( GET_B_hmbzylsy || (GETBIT_B(KW_CWSTPCNF2,2) && GET_B_hmbinst ))
#endif
#if(SY_ZGST == 2)
            || GET_B_eazgstv
#endif
#if(SY_AFIMVAR == 5)
            || GET_CILCN_bAdapActv
#endif
#if(SY_INJADKM > 0)
            || GET_B_injada
#endif
#if(MISFDET_VAR_SY == 11)
            || (GET_SwSABMW_stLamSpltOpActv && GETBIT_B(KW_CldWrmActnStpCondFon_C,0)) 
            || (GET_SwSABMW_stAddlTqResvActv && (SwSABMW_tqTqResvCldWrmActn > KW_TrqResvCldWrmActnThr_C) && GETBIT_B(KW_CldWrmActnStpCondFon_C,1)) 
    #if ( CVOCFG_SC > 0 )
			|| (GET_B_cvoz && GETBIT_B(KW_CWSTPCNF2,6)) 
	#endif
    #if (ECUNUM_SY == 2)
            || (GETBIT_B(stbabgl,5))
    #endif
#endif
#if(SY_DMDZMS>0)
            || (GETBIT_B(KW_CWSTPNOT2,1) ? GET_B_zmsblocksus : GET_B_zmsdisturb) 
#endif
#if(STNETH_SY>1)
            || (GET_B_ethnson)
#endif
#if(SY_ASR==1)
            || (GET_B_asc_reg)
#endif
			|| !DSM_GetDscPermission(FID_FONSTP) )
        {
#if(ECUNUM_SY==2)                                        /* 26/syn */
            SET_B_fonstpt;
#endif                                                  /* 27/syn */
            SET_B_fonstp;
        }
        else
        {
#if(ECUNUM_SY==2)
            CLR_B_fonstpt;
            PUT_B_fonstp(GET_B_fonstpc);
#else
            CLR_B_fonstp;
#endif
        }

    /****************************************************************************/
    /*  block dmdstp-milstp u. dmdstp-delay-milstp -  calculation of B_milstp   */
    /****************************************************************************/

        PUT_B_mdnmn(nmot_wsyn < KW_NMIALU);                     /* 28/syn */

        if( GET_B_mdmi || GET_B_mdnmx || GET_B_mdnmn
#if(SY_DMDZMS>0 && SY_HEV>0)
                                      || (GET_B_luCalcVar && !DSM_GetDscPermission(FID_CMILLUVAR))
#endif
          )
        {
#if(ECUNUM_SY==2)                                                /* 29/syn */
            SET_B_milstpt;                                      /* 30/syn */
#endif
            milstop_ctr = favralu;                  /* 31/syn  - start */
            SET_B_milstps;                          /* 32/syn  */
        }
        else
        {
#if(ECUNUM_SY==2)                                                /* 29/syn */
            CLR_B_milstpt;                                      /* 30/syn */
            if (GET_B_milstpc)
            {
                milstop_ctr = favralu;              /* 31/syn  - start */
                SET_B_milstps;                      /* 32/syn  */
            }
            else
#endif
            {
                if (milstop_ctr != 0)
                {
                    milstop_ctr--;                  /* 31/syn - compute */
                    SET_B_milstps;                  /* 32/syn  */
                }
                else
                {
                    CLR_B_milstps;                  /* 32/syn  */
                }
            }
        }


        wmilstp_w >>= 1;                            /* 33/syn  */

        if(GET_B_milstps)                            /* 34/syn  */
        {
            SETBIT_L(wmilstp_w, MisfDet_dlyDiCnd); /*  siehe auch 17/ syn */
        }

#if ( (SY_BDE > 0) && (SY_DMDZAG !=1) )
        if(GET_InjSys_flgNoInjReq && GETBIT_B(KW_CWSTPCNF2, 1)
#if (ECUNUM_SY > 1)
           && (GET_B_masterhw != GETBIT_W(SY_ZZSG, zzylInj)) /* set B_milstp by inj cur off only for own cylinders */
#endif
           )
        {
            SETBIT_L(wmilstp_w, ( (_TSKDELAY_SY_ + MisfDet_cylCor) + KW_INJ2TSDEL)); /*  siehe auch 17/ syn */
        }
#endif


        if(GET_B_lustop || GET_B_mdstop || GETBIT_L(wmilstp_w,0)
#if(SY_DMDZMS>0)
         || (GET_B_zmsdisturb && GET_B_zmsCritDeactMilSel)
#endif
         )
        {
            SET_B_milstp;                           /* 35/syn  */
        }
        else
        {
            CLR_B_milstp;
        }

        /**********************************************************/
        /*  block cond_valid_luts - Bedingung luts-Signal valid   */
        /**********************************************************/
        {
          uint32 temp_kupplung;
          if(GET_B_autget)
          {
            temp_kupplung = ((GET_B_wkr != (bit)GET_B_wkr_old)) ? 1 : 0;
          }
          else
          {
            temp_kupplung = (GETBIT_B(Clth_st,0) != (bit)GET_B_kuppl_old) ? 1 : 0;
          }

          lutsinvala_l >>= 1;
          if( GET_B_tsroov     || (!GET_B_tsbready) ||
              (!DSM_GetDscPermission(FID_LUSTP)) || GET_B_swe ||
#if (STNETH_SY <= 1)
			  GET_B_mdmi ||
#endif
			  (temp_kupplung != 0) )
          {
            SETBIT_L(lutsinvala_l, MisfDet_dlyDiCnd);
          }
          PUT_B_lutsval(!GETBIT_L(lutsinvala_l,0));
        }
        /**********************************************************/
        /*  block cond_dis_zgst - Bedingung cond_dis_zgst         */
        /**********************************************************/

#if((SY_ZGST>0)||(SY_AFIMVAR==5))
        PUT_B_dmddiszg((lutsinvala_l != 0) || GET_B_lutsk || GET_B_dlutsk || GET_B_mderk);
#endif
    }      /* end of 'if(GET_B_cdmd)' */

}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"


/****************************************************************
process: dmdstp_10ms(void)
purpose:
****************************************************************/
#define START_SECTION_Task_r10ms
#include "pragma.h"

void dmdstp_10ms(void)
{
	if (SyC_stSub == SYC_DRIVE)
	{
	    midmdgrad_w = calc_gradient_mi(midmd_w,10000L);

    	if (!GET_B_mdzgstp)         /*break*/                   /*   1/_10ms */
	    {
                                                                /*  2/_10ms */
	        /*************************/
    	    /*  block dmdstp-torque  */
        	/*************************/
#if(SY_ASR==1)
            if(((VehV_v < KW_SPDTHRSHASCMX) && GET_B_asr) || GET_B_msr)
    	    {
        	    SET_B_mdtorq;                                   /*  3/_10ms */
	        }
    	    else
#endif
        	{
            	if( GET_B_zwget && (
				#if (ECU_GENR_SY < 6)
					wdkba
				#else 
					ThrVlv_ratActPosnB1
				#endif
						> KL_KLDMWDK ) )
	            {
    	            SET_B_mdtorq;                               /*  3/_10ms */
        	    }
            	else
	            {
    	            CLR_B_mdtorq;
        	    }
	        }

    	   /*-----5/6/7/_10ms------*/

        	if ( ( GETBIT_B(KW_CWSTPCNF,5) && (GET_B_ll && !GET_B_ll_old) ))
	        {
    	         SET_B_FFcom1_10_loc;
        	}

	        PUT_B_ll_old(GET_B_ll);



    	    /*************************************************************/
        	/*  block dmdstp-misc     calculation of 10ms-part of B_com2 */
	        /*************************************************************/
#if(SY_MSGRED!=1)
    	    if( 
#if (ECU_GENR_SY < 6)
			GET_B_dksbeg
#else 
			GET_ThrVlv_flgSngSensErrB1
#endif
 			&& GETBIT_B(KW_CWSTPNOT, 1))
        	{
            	SET_B_potinot;                                  /*  6/_10ms */
	        }
    	    else
        	{
            	CLR_B_potinot;
	        }
#else
    	    CLR_B_potinot;
#endif

        	/*************************************************************/

	        if( 
			#if (ECU_GENR_SY < 6)
					GET_B_dknolu
				#else 
					GET_ThrVlv_flgLimpModeB1
				#endif 
						&& GETBIT_B(KW_CWSTPNOT, 0))
    	    {
        	    SET_B_dknolu_loc;
	        }
    	    else
        	{
            	CLR_B_dknolu_loc;
	        }

    	    /*************************************************************/

#if(ECUNUM_SY==2)
        	if( GET_B_esgcan && GETBIT_B(KW_CWSTPNOT, 4))
	        {
    	        SET_B_esgcan_loc;
        	}
	        else	
    	    {
        	    CLR_B_esgcan_loc;
	        }
#else
    	    CLR_B_esgcan_loc;
#endif


        	/*************************************************************/
	        /*  block dmdstp-common2   calculation of B_com2_10_loc      */
    	    /*************************************************************/

        	if( 
#if (ECU_GENR_SY < 6)
			GET_B_dkpu
#else
			GET_ThrVlv_flgReqFuCutOffB1 
#endif  
                  ||
#if(SY_LS > 0)
            	GET_B_khls ||
#endif

#if(SY_ASR==1)
	            ((VehV_v < KW_SPDTHRSHASCMX) && GET_B_asc_reg) ||
#endif

#if (MISFDET_VAR_SY == 11) 
	#if (SY_MDRIVE == 1)
				(GET_B_fdr_reg && GETBIT_B(KW_CWSTPNOT, 5)) ||
	#endif
#endif

        	    GET_B_potinot || GET_B_dknolu_loc || GET_B_esgcan_loc
            	|| GET_B_com2_100_loc
	        )
    	    {
        	    SET_B_com2_10_loc;                              /*  7/_10ms */
	        }
    	    else
        	{
            	CLR_B_com2_10_loc;
	        }


    	    /*************************************************************/
        	/*  block dmdstp-fofstp   calculation of B_fofstp_10_loc     */
	        /*************************************************************/

    	    if(
#if(SY_HMB > 0)
        	   (GET_B_hmbzylsy && GETBIT_B(KW_CWSTPNOT2, 2)) ||
#endif
            	!GET_B_sa || GET_B_fofstp_100_loc
	          )
    	    {
        	    SET_B_fofstp_10_loc;                            /*  8/_10ms */
	        }
    	    else
        	{
            	CLR_B_fofstp_10_loc;
	        }


    	    /*************************************************************/
        	/*  block dmdstp-fonstp   calculation of B_kr_krdws_10_loc   */
	        /*************************************************************/

#if(ECUNUM_SY==2)
    	    if(
#if(ECU_GENR_SY < 6)
			   GET_B_kr && GET_B_krdws
#else
			   GET_IKCtl_flgKnkEna && IKCtl_flgSftyRtdt
#endif
			   && GETBIT_B(KW_CWSTPNOT, 2))
        	{
            	SET_B_kr_krdws_10_loc;                          /*  9/_10ms */
	        }
    	    else
#endif
        	{
            	CLR_B_kr_krdws_10_loc;
	        }


    	    /**************************************************/
        	/*  block dmdstp-edges   calculation of B_FFcom1  */
	        /**************************************************/

    	    if (GET_B_FFcom1_20_loc || GET_B_FFcom1_100_loc || GET_B_FFcom1_10_loc)
        	{
            	SET_B_FFcom1;                                   /* 10/_10ms */
	            CLR_B_FFcom1_20_loc;
    	        CLR_B_FFcom1_100_loc;
        	    CLR_B_FFcom1_10_loc;
	        }

    	    /*********************************************************/
        	/*  block dmdstp-common1   calculation of B_com1_10_loc  */
	        /*********************************************************/
            {
                sint16 temp_migrdmxpos, temp_migrdmxneg;
    #if (SY_DMDBTGT > 0)
                if (PT_stTraType == TRA_DCT)
                {
                    temp_migrdmxpos = KW_MIGRDMXPOSDCT;
                    temp_migrdmxneg = KW_MIGRDMXNEGDCT;
                }
                else
                {
                    if (PT_stTraType == TRA_MT)
                    {
                        temp_migrdmxpos = KW_MIGRDMXPOSMT;
                        temp_migrdmxneg = KW_MIGRDMXNEGMT;
                    }
                    else
                    {
                        temp_migrdmxpos = KW_MIGRDMXPOSAT;
                        temp_migrdmxneg = KW_MIGRDMXNEGAT;
                    }
                }
    #else
                temp_migrdmxpos = KW_MIGRDMXPOS;
                temp_migrdmxneg = KW_MIGRDMXNEG;
    #endif
                if(GET_B_mdtorq || GET_B_sa ||
#if((ECUNUM_SY==2) && (DMBV_SY > 0))
            	(GET_B_dmbv && GET_B_masterhw) ||
#endif
                    (midmdgrad_w > temp_migrdmxpos) || (midmdgrad_w < temp_migrdmxneg) || GET_B_com1_100_loc
#if(SY_NWS > 0)
    	        || GET_B_fanwstae
#endif
#if(SY_NWSA > 0)
        	    || GET_B_fanwstaa
#endif
				)
				{
					SET_B_com1_10_loc;                              /* 11/_10ms */
				}
				else
				{
					CLR_B_com1_10_loc;
				}
            }
#if (SY_HEV > 0)
    	    ElmTrqActWoConv = ElM_trqAct - Conv_trqLd;
        	if(!GET_B_stpon && GETBIT_B(KW_CWMISALI, 3) && GET_B_ll && GET_B_misaLI)
	        {
    	        LowPassK_S16(&ElM_trqActFlt_l, ElmTrqActWoConv, KW_ELMTRQACTFILT);
        	    if(ElM_trqActFlt_l < 0L)
            	{
                	ElM_trqActFlt_l = 0L;
	            }
    	        ElM_trqActFlt = (sint16)(ElM_trqActFlt_l / 65536L);
        	}
	        else
    	    {
        	    ElM_trqActFlt_l = 0L;
            	ElM_trqActFlt   = 0;
	        }

    	    if( ElM_trqActFlt > KW_ELMTRQMNMISALI )
        	{
            	if (debtim_ElmMisaLi >= KW_DEBTIMELMMISALI)
	            {
    	            SET_B_ElmMisaLi;
        	    }
            	else
	            {
    	            debtim_ElmMisaLi++;
        	    }
	        }
    	    else
        	{
            	debtim_ElmMisaLi=0;
	            CLR_B_ElmMisaLi;
    	    }
#endif

	    }   /* end of break */
	}
}
#define STOP_SECTION_Task_r10ms
#include "pragma.h"

/****************************************************************
process: dmdstp_20ms(void)
purpose:
****************************************************************/
#define START_SECTION_Task_r20ms
#include "pragma.h"

void dmdstp_20ms(void)
{
    sint16 temp_S16;
    uint8 temp_U8;
    uint8 openPt_b;

	if (SyC_stSub == SYC_DRIVE)
	{
	    if (!GET_B_mdzgstp)         /*break*/                   /* 1/_20ms */
    	{
        	/********************************************************************/
	        /*  block dmdstp-gradients  -  calculation of 20ms-part of B_com1   */
    	    /********************************************************************/

        	temp_S16 = rlgas_w;
	        if (temp_S16 < 0)
    	    {
        	    if(temp_S16 == MINSINT16)
            	{
                	temp_S16 = MAXSINT16;
	            }
    	        else
        	    {
            	    temp_S16 = -temp_S16;
	            }                                               /* 2/_20ms */
    	    }

	        /****************************************************************/
    	    /*  block dmdstp-edges  -  calculation of 20ms-part of B_com1   */
        	/****************************************************************/

                                                            /* 4/_20ms */
                                                            /* 5/_20ms */
                                                            /* 6/_20ms */


        	if(     ( GET_B_autget && GETBIT_B(KW_CWSTPCNF,0) && (GET_B_wk  != (bit)GET_B_wk_old ) )
            	||  ( GET_B_autget && GETBIT_B(KW_CWSTPCNF,1) && (GET_B_wkr != (bit)GET_B_wkr_old) )
	            ||  ( GETBIT_B(KW_CWSTPCNF,4)  &&   (GETBIT_B(Clth_st,0)  != (bit)GET_B_kuppl_old)          )
    	    )
        	{
            	SET_B_FFcom1_20_loc;                            /* 7/_20ms */
	        }
		
        	PUT_B_kuppl_old(GETBIT_B(Clth_st,0));
	        PUT_B_wk_old(GET_B_wk);
    	    PUT_B_wkr_old(GET_B_wkr);

        	/********************************************************************/
	        /*  block dmdstp-milstp  -  calculation of 20ms-part of B_milstp    */
    	    /********************************************************************/

        	/* check for idle and sailing to switch to other charecteristics */
	        openPt_b = FALSE;
    	    if(gangsist == 0)
        	{
            	if (GET_B_autget)
	            {
    	            if(GET_B_wkauf && GETBIT_B(KW_CWMISALI ,2 ))
        	        {
            	        openPt_b = TRUE;
                	}
	            }
    	        else
        	    {
            	    if( misagangsistctr < MISAGANGSISTDEL)
                	{
                    	misagangsistctr++;
	                }
    	            else
        	        {
            	        if (GETBIT_B(KW_CWMISALI,0))
                	    {
                    	   openPt_b = TRUE;
	                    }
    	            }
        	    }
	        }
    	    else
        	{
            	misagangsistctr = 0;
	        }
#if(GBXNPOS_SY > 0)
    	    if( (Gbx_stNPos!=0) && DSM_GetDscPermission(FId_CMDGBX) && GETBIT_B(KW_CWMISALI ,1))
        	{
            	openPt_b = TRUE;
	        }
#endif
    	    PUT_B_misaLI( ((VehV_v == 0) && DSM_GetDscPermission(FID_CMDMIL))  ||
        	              (GET_B_ll && (openPt_b == TRUE) && (-HLSDem_nSetPLoDiff < MISANLIOFS)) );


	        PUT_B_misaZero( !GET_B_stpon && GET_B_ll && !(GET_B_fa) && (VehV_v == 0) && DSM_GetDscPermission(FID_CMDMIL) &&
    	                    (-HLSDem_nSetPLoDiff < MISANLIOFS) && GETBIT_B(KW_CWMISALI, 4));

        	if ( (stmil_ctr > 0)
#if(SY_STASTO > 0)
            	&& (!GET_B_dmdrestrt)
#endif
	            )
    	    {
        	    temp_U8 = KW_MIFLDWN;
            	misamap = 0;
	        }
    	    else
        	{
#if(SY_HMB > 0)
            	    if(GET_B_hmbzylsy)
                	{
                    	if (GET_B_misaLI)
	                    {
    	                    temp_U8 = GKL_KLMISALUHM;
        	            }
            	        else
                	    {
                    	    temp_U8 = GKL_MISALUNHM;
	                    }
    	            }
        	        else
#endif
            	    {
                	    if (GET_B_misaLI)
                    	{
                        #if (SY_DMDBTGT > 0)
                        	if (PT_stTraType == TRA_DCT)
	                        {
    	                        temp_U8 = GKL_KLMISALULL4;  /* For double clutch transmision */
        	                }
            	            else
                        #endif
                	        {
                            #if (SY_DMDBTGT > 0)
                    	        if (PT_stTraType == TRA_MT)
                        	    {
                            	    temp_U8 = GKL_KLMISALULL3; /* For manual gear transmission */
	                            }
    	                        else
                            #endif
        	                    {
            	                  temp_U8 = GKL_KLMISALULL;    /* For Automatic transmission*/
                	            }
                    	    }
	                    }
    	                else
        	            {
                        #if (SY_DMDBTGT > 0)
            	            if (PT_stTraType == TRA_DCT)
                	        {
                    	        temp_U8 = GKL_MISALUN4;  /* For double clutch transmision */
                        	}
	                        else
                        #endif
    	                    {
                            #if (SY_DMDBTGT > 0)
        	                    if (PT_stTraType == TRA_MT)
            	                {
                	                temp_U8 = GKL_MISALUN3; /* For manual gear transmission */
                    	        }
                        	    else
                            #endif
                            	{
	                              temp_U8 = GKL_MISALUN;    /* For Automatic transmission*/
    	                        }
        	                }
            	        }
                	}
	                misamap = temp_U8;

    	            if (GET_B_misaZero)
        	        {
            	        temp_U8 = 0;
                	}
	                else
    	            {
    #if ((SY_MISAKOR == 1) || (SY_MISAKOR == 3))
        	            temp_U8 = add_U8S8_U8(temp_U8, misalfho);
    #endif

    #if ((SY_MISAKOR == 2) || (SY_MISAKOR == 3))
            	        temp_U8 = add_U8S8_U8(temp_U8, misaltmt);
    #endif
                	}
	        }
    #if (MISFDET_CYLSELVDI_SC == 0)
    	    if (CWMIDMD !=1)
        	{
        #if (ECUNUM_SY==2)
            	temp_S16 = ((sint16)MISFDET_NUMCYLENG_SC - (sint16)cnt_ones(flgabfz_w));
        #else
	            temp_S16 = ((sint16)MISFDET_NUMCYLENG_SC - (sint16)cnt_ones(flgabfz));
        #endif
    	        if((temp_S16 > 0) && (temp_S16 < MISFDET_NUMCYLENG_SC))
        	    {
            	    misa = (uint8)((uint16)(temp_U8 * MISFDET_NUMCYLENG_SC) / (uint16)temp_S16);
	            }
    	        else
        	    {
            	    misa = temp_U8;
	            }
    	    }
        	else
    #endif
	        {
    	        misa = temp_U8;
        	}
	        PUT_B_mdmi(midmd < misa);
    	}
		
		/********************************************************************/
		/*  block dmdstp-milstp  -  calculation of 20ms-part of B_milstp    */
		/********************************************************************/

#if ( SY_NG > 0 )

	 	if(GET_B_gasreq!=GET_B_gasreqOld)		/*disable misfire during fuel mode change */
		{
			modechange_ctr = KW_CWMODEDLY;
			PUT_B_gasreqOld(GET_B_gasreq);
		}

		if(modechange_ctr>0)
	  	{
			modechange_ctr--;
		  	SET_B_mdchgstp;
		}
		else
		{
			CLR_B_mdchgstp;
		}

		
		if(GET_B_sptngreq && (GET_B_sptngreq != GET_B_sptngreqOld))  /*disable misfire function during split mode is active */
		{
		 
		    splitdly_ctr = KW_CWSPLITDLY; 
		}
	
		if(splitdly_ctr > 0)
		{
		    splitdly_ctr--;
		    SET_B_splitmd;
		}
		else
		{
		    CLR_B_splitmd; 
		}
		
		PUT_B_sptngreqOld(GET_B_sptngreq); 

        PUT_B_mdsptstp(GET_B_mdchgstp || GET_B_splitmd);


#endif
	}
}

#define STOP_SECTION_Task_r20ms
#include "pragma.h"

/****************************************************************
process: dmdstp_50ms(void)
purpose:
****************************************************************/
#define START_SECTION_Task_r50ms
#include "pragma.h"
void dmdstp_50ms(void)
{
	if (SyC_stSub == SYC_DRIVE)
	{
	    if (!GET_B_mdzgstp)     /* break */                     /*  1/_50ms */
    	{
			sint16 temp_nMx;
        	sint8 temp1_s8;
	        temp1_s8 = SrvB_RangeLimiter_S8(gangsist, (sint8)-1,(sint8)9);
    	    temp1_s8++;
#if (SY_DMDBTGT > 0)
            temp_nMx = (PT_stTraType == TRA_DCT) ? KWB_KWBNMXALUDCT(temp1_s8) : ((PT_stTraType == TRA_MT) ? KWB_KWBNMXALUMT(temp1_s8) : KWB_KWBNMXALUAT(temp1_s8));    
#else            
        	temp_nMx = KWB_KWBNMXALU(temp1_s8);             
#endif           
            PUT_B_mdnmx(Epm_nEng > temp_nMx);
	    }
	}
}
#define STOP_SECTION_Task_r50ms
#include "pragma.h"

/****************************************************************
process: dmdstp_100ms(void)
purpose:
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"

void dmdstp_100ms(void)
{
    uint16 talust_tmp;
    uint8 misafon_temp;
#if ((MISFDET_REDFCT_SC == 0) && (MISFDET_CYLSELVDI_SC == 0))
	sint16 temp_S16;
#endif
	if (SyC_stSub == SYC_DRIVE)
	{
	    if (!GET_B_mdzgstp)     /* break */                 /* 1/_100ms */
    	{
#if((SY_MISAKOR == 1) || (SY_MISAKOR == 3))
        	if(
	#if (ECU_GENR_SY < 6) /* for MDG1 FID ist being used */
		#if(SY_DSU > 0)
            	GET_B_pugg
		#else
	            GET_B_pug
		#endif
	#else
				DSM_GetDscPermission(FId_misalfho)
	#endif
    	    )
        	{
				MisfDet_faccorralti = PEnv_facCorrAlti/256U;
            	misalfho = KFMISALFHO_Get(Epm_nEngLRes,MisfDet_faccorralti);
	        }
    	    else
        	{
            	misalfho = 0;                           /* 2/_100ms */
	        }
#endif
#if((SY_MISAKOR == 2) || (SY_MISAKOR == 3))
        misaltmt = KFMISALTMT_Get(Epm_nEngLRes,tengdmd);
#endif

    	    /****************************************************/
        	/*  block dmdstp-common1  -  block dmdstp-error1    */
	        /****************************************************/


    	    if(0
#if(SY_DCPV > 0)
        	    || (GETBIT_B(KW_CWSTPCNF,6) && (GET_B_dtest && (msntetev_w > 0)))
#endif
                )

	        {
    	        SET_B_com1_100_loc;                         /* 5/_100ms */
        	}
	        else
    	    {
        	    CLR_B_com1_100_loc;
	        }


    	    /*************************************************************/
        	/*  block dmdstp-common1  -  dmdstp-edges  -  dmdstp-sy-su   */
	        /*************************************************************/

#if((SY_SU==1)||(SY_SU==2))
  #if(SY_SU==2)
    	    if( GETBIT_B(KW_CWSTPCNF,2) && ( (GET_B_su != (bit)GET_B_su_old) || (GET_B_su2 != (bit)GET_B_su2_old) ) )
  #else
        	if( GETBIT_B(KW_CWSTPCNF,2) && (GET_B_su != (bit)GET_B_su_old) )
  #endif
	        {
    	        SET_B_FFcom1_100_loc;                       /* 6/_100ms */
        	}

	        PUT_B_su_old(GET_B_su);                         /* 3/_100ms */
  #if(SY_SU==2)
    	    PUT_B_su2_old(GET_B_su2);                       /* 4/_100ms */
  #endif
#endif

        	/**********************************************************************/
	        /*  block dmdstp-common2  -  dmdstp-tmot-chk  -  dmdstp-Get_Error_2   */
    	    /**********************************************************************/
#if(FFVE100_SC > 0)
        	talust_tmp = KF_KFTALUST;
#else
	        talust_tmp = KL_KLTALUST;
#endif
    	    PUT_B_mdtnst((bit)(tnsezmot_w < (GET_B_dmdsteol ? KL_KLTLUSTEOL : talust_tmp)));      /* 7/_100ms */

        	if( tengdmd > KW_TMOTDMD)
	        {
    	        CLR_B_tmstdmd;          /* 8/_100ms */ /* 9/_100ms */
        	}

	        if ( GET_B_mdtnst || GET_B_tmstdmd)
	        {
    	        SET_B_com2_100_loc;                         /* 10/_100ms */
        	}
	        else
    	    {
        	    CLR_B_com2_100_loc;
	        }


    	    /**********************************************************************/
        	/*  block dmdstp-common3                                              */
	        /**********************************************************************/
    	    if( !((Epm_stSync == EPM_CAS_SYNC)||(Epm_stSync == EPM_FULL_SYNC))
#if(SY_DMDZMS>0)
				|| GET_B_zmsblocksus
#endif
				)
        	{
            	SET_B_com3;                                 /* 11/_100ms */
	        }
    	    else
        	{
            	CLR_B_com3;
	        }

    	    /**************************/
        	/*  block dmdstp-fofstp   */
	        /**************************/

    	    PUT_B_fofstp_100_loc (GET_B_eev || GET_B_com3 || (tengdmd < KW_SFOFTM));   /* 12/_100ms */

        	/**************************/
	        /*  block dmdstp-fonstp   */
    	    /**************************/

        	PUT_B_fontm(tengdmd < KW_SFONTM);                  /* 13/_100ms */


	        /*************************************************/
    	    /*  block dmdstp-fonstp  -  dmdstp-Get_Error_6   */
        	/*************************************************/


    	    if(   GET_B_com3
        	   || GET_B_fontm
#if(SY_DMDSEGV > 0)
	           || GET_B_kamfzkh
#endif
#if(SY_FFV > 0)
        	   ||  ( GET_B_ethadap && ( !((GET_B_fa && GET_B_fafonrm) || GETBIT_B(KW_CWSTPNOT2,6)) ) )
#endif

	        )                                               /* 15/_100ms */
    	    {
        	    SET_B_fonstp_100_loc;
	        }
    	    else
        	{
            	CLR_B_fonstp_100_loc;
	        }

    	    /*************************/
        	/** misafon calculation    **/
	        /*************************/
#if (SY_MISAFON > 0)
  #if (SY_HMB > 0)
    	    if (GET_IgnSys_bHEMNxtCmb)
        	{
    #if (TRA_CVT_SY!=0)
            	if (GET_B_cvt)
	            {
    	          misafon_temp = GKL_KLMISAFONHMB3;
        	    }
            	else
    #endif
	            {
    	          if(GET_B_autget)
        	      {
            	    misafon_temp = GKL_KLMISAFONHMB2;
	              }
    	          else
        	      {
            	    misafon_temp = GKL_KLMISAFONHMB1;
	              }
    	        }
        	}
	        else
  #endif      
    	    {
  #if (TRA_CVT_SY!=0)
        	    if (GET_B_cvt)
            	{
	              misafon_temp = GKL_KLMISAFON3;
    	        }
        	    else
  #endif
	            {
    	          if(GET_B_autget)
        	      {
            	    misafon_temp = GKL_KLMISAFON2;
	              }
    	          else
        	      {
            	    misafon_temp = GKL_KLMISAFON1;
	              }
    	        }
        	}
			misafonmap = misafon_temp;

            if (GET_B_misaZero)
   	        {
       	        misafon_temp = 0;
           	}
            else
            {
  #if ((SY_MISAKOR == 1) || (SY_MISAKOR == 3))
   	            misafon_temp = add_U8S8_U8(misafon_temp, misalfho);
  #endif

  #if ((SY_MISAKOR == 2) || (SY_MISAKOR == 3))
       	        misafon_temp = add_U8S8_U8(misafon_temp, misaltmt);
  #endif
           	}

 #if (MISFDET_REDFCT_SC == 0)
    #if (MISFDET_CYLSELVDI_SC == 0)
    	    if (CWMIDMD !=1)
        	{
        #if (ECUNUM_SY==2)
            	temp_S16 = ((sint16)MISFDET_NUMCYLENG_SC - (sint16)cnt_ones(flgabfz_w));
        #else
	            temp_S16 = ((sint16)MISFDET_NUMCYLENG_SC - (sint16)cnt_ones(flgabfz));
        #endif
    	        if((temp_S16 > 0) && (temp_S16 < MISFDET_NUMCYLENG_SC))
        	    {
            	    misafon = (uint8)((uint16)(misafon_temp * MISFDET_NUMCYLENG_SC) / (uint16)temp_S16);
	            }
    	        else
        	    {
            	    misafon = misafon_temp;
	            }
    	    }
        	else
    #endif
	        {
    	        misafon = misafon_temp;
        	}
 #else 
		if (misa > 0)
		{
			misafon =  (misa - 1);
		}
		else
		{
			misafon = misa;
		}
 #endif
#endif

	    }   /* end of break */
	}
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"


/***************************************************/
/* function calc_gradient_mi                       */
/* input parameter:                                */
/* ----------------                                */
/* input    : uint16 value                         */
/* timediff : sint32 delta time in us              */
/*                                                 */
/*                                                 */
/* output: signed16 bit gradient in  1/s           */
/*                                                 */
/***************************************************/

#define START_SECTION_Task_r10ms
#include "pragma.h"
static sint16 calc_gradient_mi(uint16 input, sint32 timediff)
{
#define BUFFSIZE_EXP        3
#define BUFFSIZE            (1UL << BUFFSIZE_EXP)
#define BUFFIDXMASK          (BUFFSIZE - 1UL)

    static const uint16 coeff[] = {313, 1356, 2113, 1073};
    static uint16 values[BUFFSIZE];
    static uint8 idx_write;
    sint32 result;
    uint8 idx_new;
    uint8 idx_old;
    uint8 i;


    idx_new = idx_write & BUFFIDXMASK;  /* points to new values */
    idx_write++;
    idx_old = idx_write & BUFFIDXMASK;  /* points to old values */
    result = 0;

    values[idx_new] = input;
    for(i=0; i<(BUFFSIZE/2); i++)
    {                       /* with used coefficients and BUFFSIZE=8 overflow is not possible */
        result +=  (sint32)coeff[i] * (sint32)(values[idx_new] - values[idx_old]);
        idx_old = (idx_old+1) & BUFFIDXMASK;
        idx_new = (idx_new-1) & BUFFIDXMASK;
    }
               /* result * (1000000/16384) / (40 * timediff) ==> result / (timediff * 2048/3125 )*/
    return(SrvB_Div16(result, (timediff * 2048L) / 3125L));  /* no overflow for timediff = 1sec */
}
#define STOP_SECTION_Task_r10ms
#include "pragma.h"



#define START_SECTION_Task_r20ms
#include "pragma.h"
#if (MISFDET_CYLSELVDI_SC == 0)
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
#define STOP_SECTION_Task_r20ms
#include "pragma.h"
