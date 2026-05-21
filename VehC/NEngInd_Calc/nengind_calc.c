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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


#include "common.h"
#include "nengind_calc_inf.h"
#include "nengind_calc_priv.h"



/* Variant switch for NENGIND                                                               */
/* An empty process is used if this feature is not enabled (NENGIND_ENA_SY==0) see below    */
/* The process will not being required in nengind_conf.xml                                  */
/* The compiler braces also all functions                                                   */

#if(NENGIND_ENA_SY==1)


/************************************************************************/
/* global variables                                                     */
/************************************************************************/

#if (SWSVW_ENGNDISPOPTM_SY == FALSE)

__PRAGMA_USE__com__20ms__RAM__x16__START
/* delayed values of acceleration pedal                                 */
static uint16 NEngInd_wped_dv_drei;
static uint16 NEngInd_wped_dv_eins;
static uint16 NEngInd_wped_dv_vier;
static uint16 NEngInd_wped_dv_zwei;

/* delayed values of engine speed                                       */
static sint16 NEngInd_nmotg_dv_drei;
static sint16 NEngInd_nmotg_dv_zwei;

/*ehemalige messages als static */
static uint16 NEngInd_nMotpraedv;
static uint16 NEngInd_nmotop;
static sint16 NEngInd_GS_Temp;
static uint16 NEngInd_j_Z3;
static uint16 NEngInd_k_Z4;
static sint16 NEngInd_M_Temp;
static sint16 NEngInd_MG_Temp;
static uint16 NEngInd_nmotgdv;
static sint16 NEngInd_j_Z3_tmp;
static uint16 NEngInd_n_mPLUSm;
static uint16 NEngInd_nsollopn;
static uint16 NEngInd_nsolMINUSnllub;
static uint16 NEngInd_nsolPLUSnllob;
__PRAGMA_USE__com__20ms__RAM__x16__END



__PRAGMA_USE__com__20ms__RAM__x8__START
static uint8 NEngInd_praeresmn_TONV_ctr;
static uint8 NEngInd_praeresmx_TONV_ctr;
static uint8 NEngInd_wpedsch_TONV_ctr;



/*ehemalige messages als static */
static uint8 NEngInd_stvfzg;
static uint8 NEngInd_wped0_5;
static uint8 NEngInd_ii;
static uint8 NEngInd_j_Z2;
static uint8 NEngInd_k;
static uint8 NEngInd_l_Z4;
static uint8 NEngInd_stDWPed4s_FF1;
static uint8 NEngInd_stDWPed4s_TONV;
static uint8 NEngInd_stPraeResmn_TONV;
static uint8 NEngInd_stPraeResmx_TONV;
static uint8 NEngInd_stwpedsch_TONV;
static uint8 NEngInd_rPed4s_TONV_ctr;
static uint8 NEngInd_timecount;
__PRAGMA_USE__com__20ms__RAM__x8__END


#endif /* #endif 0f #if(SWSVW_ENGNDISPOPTM_SY == FALSE) for static declaration*/



/*
 ***************************************************************************************************
 * Process calculates optimized engine speed NEngInd_nOpt
 *
 * Called at: 20ms_Task
 *
 * return: void
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__com__NormalSpeed__START
void    NEngInd_Calc_Proc(void)
{

#if (SWSVW_ENGNDISPOPTM_SY == FALSE) /* #if (SWSVW_ENGNDISPOPTM_SY == FALSE) for Normal proc calculation */ 
    /* lokale Variablen                                                 */
    Int16   temp_S16;
    Int16   temp_S16_2;
    Word    temp_U16;
    Word    temp_U16_2;
    bit     B_temp;

    /* lokale Variablen zur Limitierung                                 */
    sint16 vfzg_temp;
    sint32 wped_w_temp;
    sint32 nmot_w1_temp;
    sint32 nmax_w_temp;

    /* local variables used for input adapter (names are equal to MED9 message names) */
    uint16 nstat;
    uint16 nmax_w;
    uint8 B_autget;
    uint8 B_ddzmd;
    uint8 B_fa;
    uint8 gangi;
    uint8 vfzg;
    uint16 wped_w;
    uint16 nmot_w1;


    /**************************************************************************************/
    /*                             Inputadapter                                           */
    /**************************************************************************************/

    /* Fahrpedal                                                            */
    /*wped_w=((uint16)(65536/8192*APP_r));                                  */
    wped_w_temp=SrvB_MulDiv32(APP_r, NENGIND_WPED_NUM, NENGIND_WPED_DEN);
    wped_w=(uint16)SrvB_RangeLimiter_S32(wped_w_temp,0,65535);

    /* Motordrehzahl                                                        */
    /*nmot_w1=((uint16)(2*Epm_nEng));                                       */
    nmot_w1_temp=SrvB_MulDiv32(Epm_nEng, NENGIND_NMOT_NUM, NENGIND_NMOT_DEN);
    nmot_w1=(uint16)SrvB_RangeLimiter_S32(nmot_w1_temp,0,65535);

    /*  Leerlaufsolldrehzahl                                     */
    /*nstat=((uint16)EISGov_nSetPLo);                            */
    nstat=(uint16)SrvB_RangeLimiter_S16(EISGov_nSetPLo,0,65535);
    /* schreibe auf Messpunkt                                    */
    NEngInd_nstatCurr_mp=nstat;

    /* maximal erlaubte Drehzahl                                            */
    /*nmax_w=SrvB_Min((2*HLSDem_nSetPHi),2*5000);    NMOT_W_RES=4 (s.o.) EPM_N_RES_REV=2                       */
    nmax_w_temp=SrvB_MulDiv32(HLSDem_nSetPHi, NENGIND_NMOT_NUM, NENGIND_NMOT_DEN);
    nmax_w=(uint16)SrvB_RangeLimiter_S32(nmax_w_temp,0,65535);
    /* schreibe auf Messpunkt                                               */
    NEngInd_nmax_mp=nmax_w;

    /* Bedingung Automatikgetriebe                                          */
    B_autget=(uint8)(PT_stTraType!=TRATYPE_MT_SY);
    /* schreibe Messpunkt                                                   */
    NEngInd_stAutGet_mp=B_autget;

    /* Bedingung für dynamische Drehzahldaempfung für DQ                    */
    B_ddzmd=Gbx_bNDynReq;
    /* schreibe Messpunkt                                                   */
    NEngInd_stddzmd_mp=B_ddzmd;

    /* Bedingung für Anforderung Short Trip                                 */
    B_fa=(uint8)(Shtrp_nSetPointDia!=0);
    /* schreibe Messpunkt                                                   */
    NEngInd_stShrtTrip_mp=B_fa;

    /* Ganginformation                                                      */
    gangi=(uint8)Tra_numGear;
    /* schreibe Messpunkt                                                   */
    NEngInd_numGangi_mp=gangi;

    /* Fahrzeuggeschwindigkeit                                              */
    /*vfzg=( (uint8)((4*VehV_v)/500) );                                     */
    vfzg_temp=SrvB_MulDiv16(VehV_v, NENGIND_VFZG_NUM, NENGIND_VFZG_DEN);
    vfzg=(uint8)SrvB_RangeLimiter_S16(vfzg_temp,0,255);


    /***********************************************************************************/
    /*                           Ende Inputadapter                                     */
    /***********************************************************************************/


    if (CoEng_st!=COENG_STOPPING)
    {


        NEngInd_nsollopn = mul_U16U16_U16((Word)nstat,(uint16)2);
        NEngInd_nMaxopn  = nmax_w;



        /*++++++++++++++++++++++++++*/
        /* stationaere Daempfung */
        /*++++++++++++++++++++++++++*/

        /* Tiefpass1 */
        NEngInd_nmotgdv =  NEngInd_nMotgef;      /* alten Wert retten */

        temp_U16 = NEngInd_tiDampStat_C;    /* tnfilter1 */
        temp_U16++;                 /* temp_U16 = TSCHRITT + tnfilter1 --> +1 da TSCHRITT=20ms=1 Inkr. ist */



        temp_U16_2=div_U32U16_U16( (uint32)(((uint16)NEngInd_tiDampStat_C<<16) + MINWORD),temp_U16);

        temp_U16_2 = mul_R16_U16U16_U16(temp_U16_2, NEngInd_nMotgef);


        temp_U16 = div_U16U16_U16(nmot_w1,temp_U16);

        NEngInd_nMotgef = add_U16U16_U16(temp_U16,temp_U16_2);

        /* Ende stationaere Daempfung */

        /*++++++++++++++++++++++++++*/
        /* Tiefpass 3 */
        /*++++++++++++++++++++++++++*/

        temp_U16 = (uint16)NEngInd_tiFlt3_C;
        temp_U16++;                     /* temp_U16 = TSCHRITT + TNFILTER3 --> +1 da TSCHRITT=20ms=1 Inkr. ist */


        temp_U16_2=div_U32U16_U16( (uint32)(((uint16)NEngInd_tiFlt3_C<<16) + MINWORD),temp_U16);



        temp_U16_2 = mul_R16_U16U16_U16(temp_U16_2, NEngInd_nMotged);


        temp_U16 = div_U16U16_U16(nmot_w1,temp_U16);

        NEngInd_nMotged = add_U16U16_U16(temp_U16,temp_U16_2);

        /* Ende Tiefpass 3 */

        /*++++++++++++++++++++++++++*/
        /* Praediktion */
        /*++++++++++++++++++++++++++*/

        /* bed_praediktion */

        NEngInd_rPed4s = sub_U16U16_S16(wped_w >> 1, NEngInd_wped_dv_vier >> 1);
        NEngInd_wped_dv_vier = NEngInd_wped_dv_drei;
        NEngInd_wped_dv_drei = NEngInd_wped_dv_zwei;
        NEngInd_wped_dv_zwei = NEngInd_wped_dv_eins;
        NEngInd_wped_dv_eins = wped_w;

        TURN_ON_DEL_VAR(wped_w > NEngInd_rPWGThrsh_C, NEngInd_wpedsch_TONV_ctr, 
        				NEngInd_tiDelPWGThrsh_C, NEngInd_stwpedsch_TONV)
        if(!GET_NEngInd_stDWPed4s)
        {
            CLR_NEngInd_stDWPed4s_FF1;
        }
        else
        {
            if(NEngInd_rPed4s < 0)
            {
                SET_NEngInd_stDWPed4s_FF1;
            }
        }
        if((GET_NEngInd_stDWPed4s_FF1 && GET_NEngInd_stDWPed4s_TONV) || GET_NEngInd_stPraeRes)
        {
            CLR_NEngInd_stDWPed4s;
        }
        else
        {
            if(NEngInd_rPed4s > NEngInd_drPWGThrsh_C)
            {
                SET_NEngInd_stDWPed4s;
            }
        }
        TURN_ON_DEL_VAR(GET_NEngInd_stDWPed4s, NEngInd_rPed4s_TONV_ctr, 12u, NEngInd_stDWPed4s_TONV)

        if(GET_B_autget)
        {
            PUT_B_temp(gangi == 0);
        }
        else
        {
            SET_B_temp;
        }
        PUT_NEngInd_stPraev((GET_NEngInd_stwpedsch_TONV) && (vfzg == 0) && (GET_B_temp) && (GET_NEngInd_stDWPed4s));
        if((!GET_NEngInd_stPraev && GET_NEngInd_stPraeResmn_TONV) || GET_NEngInd_stPraeResmx_TONV)
        {
            CLR_NEngInd_stPrae;
        }
        else
        {
            if(GET_NEngInd_stPraev)
            {
                SET_NEngInd_stPrae;
            }
        }
        PUT_NEngInd_stPraeRes((!GET_NEngInd_stPraev && GET_NEngInd_stPraeResmn_TONV) || GET_NEngInd_stPraeResmx_TONV);
        TURN_ON_DEL_VAR(GET_NEngInd_stPrae, NEngInd_praeresmn_TONV_ctr, NEngInd_tiPredMin_C, NEngInd_stPraeResmn_TONV)
        TURN_ON_DEL_VAR(GET_NEngInd_stPrae, NEngInd_praeresmx_TONV_ctr, NEngInd_tiPredMax_C, NEngInd_stPraeResmx_TONV)

        /* Ende bed_praediktion */

        /* NEngInd_dnMotfm */

        temp_S16 = sub_U16U16_S16(NEngInd_nMotgef, NEngInd_nmotgdv);
        temp_S16_2 = add_S16S16_S16(add_S16S16_S16(NEngInd_nmotg_dv_zwei >> 1, 
        										   NEngInd_nmotg_dv_drei >> 1), 
        							temp_S16 >> 1);
        NEngInd_nmotg_dv_drei = NEngInd_nmotg_dv_zwei;
        NEngInd_nmotg_dv_zwei = temp_S16;
        NEngInd_dnMotfm = div_S16U8_S16(temp_S16_2,(uint8)3u) << 1;


        /* Ende NEngInd_dnMotfm */


        /* Main_steuerung */

        /* Tiefpass 4 after statmachine */


        /*  static void calculate_statemachine (void) */
        {

            /* state machine for controlling of function OPNMOT */
            /* ================================================ */

            NEngInd_n_mPLUSm = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);      /* n_m = n_m + m */
            NEngInd_nsolPLUSnllob = add_U16U16_U16(NEngInd_nsollopn,NEngInd_nIdlePos_C);    /* nsol_w + Lldz_B_O */
            NEngInd_nsolMINUSnllub = sub_U16U16_U16(NEngInd_nsollopn,NEngInd_nIdleNeg_C);   /* nsol_w - Lldz_B_U */

            PUT_NEngInd_stvfzg(vfzg > 0);

            PUT_NEngInd_wped0_5(wped_w > NEngInd_rAPP05_C);

			switch(NEngInd_st)
            {
            	case A_Initialisierung:

                NEngInd_nMotprae = NEngInd_nMotgef;  /* Entry_A_Initialisierung */
                NEngInd_n_mPLUSm = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);      /* n_m = n_m + m */
                NEngInd_nsolMINUSnllub = sub_U16U16_U16(NEngInd_nsollopn,NEngInd_nIdleNeg_C);   /* nsol_w - Lldz_B_U */

                if (U_Initialisierung_ZustandkeinePraediktion3)
                {
                    NEngInd_st = A_ZustandkeinePraediktion3;
                    /* Entry Zustand ZP3 */
                    NEngInd_nMotprae = NEngInd_nsollopn;
                    break;
                }
                else
                {
                    /* U_Initialisierung_ZustandkeinePraediktion1 */
                    if  (NEngInd_nMotprae > NEngInd_nsollopn)
                    {
                        NEngInd_st = A_ZustandkeinePraediktion1;
                        /* Entry_A_Zustand_ZP1 */
                        NEngInd_nMotprae = NEngInd_nMotgef;             /* n_m = n_rg */
                        break;
                    }
                }
                NEngInd_nMotprae = NEngInd_nMotgef;  /* Static_A_Initialisierung */
                break;

              	/* Zustand ZP1: Zustand_keine_Praediktion */
              	/* ++++++++++++++++++++++++++++++++++++++ */
              	case A_ZustandkeinePraediktion1:

                exit_A_ZustandkeinePraediktion();

                if(NEngInd_st== A_ZustandkeinePraediktion1)
                {
                    /* kein Exit aus Zustand: keine Praediktion */
                    if (U_ZustandkeinePraediktion1ZustandkeinePraediktion3)
                    {
                        NEngInd_st = A_ZustandkeinePraediktion3;
                        /* Entry Zustand ZP3 */
                        NEngInd_nMotprae = NEngInd_nsollopn;
                        break;
                    }
                    else
                    {
                        if (U_ZustandkeinePraediktion1ZustandkeinePraediktion2)
                        {
                            NEngInd_st = A_ZustandkeinePraediktion2;
                            /* Action Zustandswechsel 1 -> 2 */
                            NEngInd_M_Temp = NEngInd_dnMotfm;
                            /* Entry Zustand ZP2 */
							/* NEngInd_n_mPLUSm = n_m + m */
                            NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);            
                            break;
                        }
                    }

                    /* Static Zustand ZP1 */
                    NEngInd_nMotprae = NEngInd_nMotgef;             /* n_m = n_rg */
                }

                break;

              	/* Zustand ZP2: Zustand_keine_Praediktion */
              	/* ++++++++++++++++++++++++++++++++++++++ */
              	case A_ZustandkeinePraediktion2:

                exit_A_ZustandkeinePraediktion();

                /* kein Exit aus Zustand: keine Praediktion */
                if(NEngInd_st== A_ZustandkeinePraediktion2)
                {

                    /* U_ZustandkeinePraediktion2ZustandkeinePraediktion3 */
                    if(NEngInd_nMotgef < NEngInd_nsolPLUSnllob)
                    {	
                    	/* NEngInd_n_mPLUSm mit aktuellem NEngInd_M_Temp */
                        temp_U16 = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);  

                        if(temp_U16 <= NEngInd_nsollopn)
                        {
                            NEngInd_st = A_ZustandkeinePraediktion3;
                            /* Entry Zustand ZP3 */
                            NEngInd_nMotprae = NEngInd_nsollopn;
                            break;
                        }
                        else    /* U_ZustandkeinePraediktion2ZustandkeinePraediktion4 */
                        {   /*NEngInd_n_mPLUSm > nsol_w */
                            if ( ( GET_NEngInd_stvfzg || GET_NEngInd_wped0_5 ) && 
                            	 (NEngInd_nMotgef >= NEngInd_nsollopn) )
                            {
                                NEngInd_st = A_ZustandkeinePraediktion4;
                                /* Entry Zustand ZP4 */

                                /*  0,1 --> 6554/2^16 */
                                temp_U16 = mul_R16_U16U16_U16(NEngInd_nMotprae,(Word)6554);
                                temp_S16 = sub_U16U16_S16(NEngInd_nMotgef,temp_U16);
                                /*  0,9 --> 58982/2^16 */
                                temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv,(Word)58982);
                                NEngInd_M_Temp = sub_S16U16_S16(temp_S16,temp_U16);
                                NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
                                break;
                            }
                        }
                    }
                    else    /* U_ZustandkeinePraediktion2ZustandkeinePraediktion4 */
                    {   /* (NEngInd_nMotgef >= NEngInd_nsolPLUSnllob) */
                        NEngInd_st = A_ZustandkeinePraediktion4;
                        /* Entry Zustand ZP4 */

                        /*  0,1 --> 6554/2^16 */
                        temp_U16 = mul_R16_U16U16_U16(NEngInd_nMotprae,(Word)6554);
                        temp_S16 = sub_U16U16_S16(NEngInd_nMotgef,temp_U16);
                        /*  0,9 --> 58982/2^16 */
                        temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv,(Word)58982);
                        NEngInd_M_Temp = sub_S16U16_S16(temp_S16,temp_U16);
                        NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
                        break;
                    }

                    /* Static Zustand ZP2 */
                    NEngInd_nMotprae = NEngInd_n_mPLUSm;          /* NEngInd_n_mPLUSm = n_m + m */
                }

                break;

              	/* Zustand ZP3: Zustand_keine_Praediktion */
              	/* ++++++++++++++++++++++++++++++++++++++ */
              	case A_ZustandkeinePraediktion3:

                exit_A_ZustandkeinePraediktion();

                if(NEngInd_st== A_ZustandkeinePraediktion3)
                {
                    /* kein Exit aus Zustand: keine Praediktion */
                    if (U_ZustandkeinePraediktion3ZustandkeinePraediktion4)
                    {
                        NEngInd_st = A_ZustandkeinePraediktion4;
                        /* Entry Zustand ZP4 */

                        /*  0,1 --> 6554/2^16 */
                        temp_U16 = mul_R16_U16U16_U16(NEngInd_nMotprae,(Word)6554);
                        temp_S16 = sub_U16U16_S16(NEngInd_nMotgef,temp_U16);
                        /*  0,9 --> 58982/2^16 */
                        temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv,(Word)58982);
                        NEngInd_M_Temp = sub_S16U16_S16(temp_S16,temp_U16);
                        NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
                        break;
                    }

                    /* Static Zustand ZP3 */
                    NEngInd_nMotprae = NEngInd_nsollopn;
                }

                break;

              	/* Zustand ZP4: Zustand_keine_Praediktion */
              	/* ++++++++++++++++++++++++++++++++++++++ */
              	case A_ZustandkeinePraediktion4:

                exit_A_ZustandkeinePraediktion();

                if(NEngInd_st== A_ZustandkeinePraediktion4)
                {
                    /* kein Exit aus Zustand: keine Praediktion */
                    if (U_ZustandkeinePraediktion4ZustandkeinePraediktion1)
                    {
                        NEngInd_st = A_ZustandkeinePraediktion1;
                        /* Entry_A_Zustand_ZP1 */
                        NEngInd_nMotprae = NEngInd_nMotgef;             /* n_m = n_rg */
                        break;
                    }
                    else
                    {
                        if( NEngInd_nMotprae <= NEngInd_nsollopn )
                        {
                            NEngInd_st = A_ZustandkeinePraediktion3;
                            /* Entry Zustand ZP3 */
                            NEngInd_nMotprae = NEngInd_nsollopn;
                            break;
                        }
                    }

                    /* Static Zustand ZP4 */

                    /*  0,1 --> 6554/2^16 */
                    temp_U16 = mul_R16_U16U16_U16(NEngInd_nMotprae,(Word)6554);
                    temp_S16 = sub_U16U16_S16(NEngInd_nMotgef,temp_U16);
                    /*  0,9 --> 58982/2^16 */
                    temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv,(Word)58982);
                    NEngInd_M_Temp = sub_S16U16_S16(temp_S16,temp_U16);
                    NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
                }

                break;

              	/* Zustand_11: Praediktion */
              	/* ++++++++++++++++++++++ */

              	case A_Zustand11:

                exit_A_Zustand_1();

                if(NEngInd_st== A_Zustand11)
                {
                    /* kein Exit aus Zustand 1 */
                    /* Zustand_11 -> Zustand_13 */

                    Uebergang_Zustand_11oder13();

                    NEngInd_st = A_Zustand13;
                    /* Entry Zustand 13 */
                    NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
                }

                break;

              	/* Zustand_12: Praediktion */
              	/* ++++++++++++++++++++++ */

              	case A_Zustand12:

                exit_A_Zustand_1();

                if(NEngInd_st== A_Zustand12)
                {
                    /* kein Exit aus Zustand 1 */

                    /* Zustand_12 -> Zustand_13 */
                    NEngInd_st = A_Zustand13;

                    /* Exit Zustand 12*/
                    temp_U16 = sub_U16U16_S16(NEngInd_nMotprae,NEngInd_nMotgef);

                    if(temp_U16<= (uint16)200)
                    {
                        NEngInd_ii=0;
                    }

                    /* NEngInd_facMultiz 0..2 (2^15 = 1), (Byte)FVANSTIEG 0..16 (2^4 = 1) */
                    temp_U16 = mul_Rx_U16U16_U16((Word)NEngInd_facEngOptSlope_C,NEngInd_facMultiz,4);
                    NEngInd_M_Temp = mul_R15_S16U16_S16((sint)800,temp_U16);     /* 800 = 200 1/min */

                    temp_U16 = mul_Rx_U16U16_U16((Word)NEngInd_facEngOptSlope1_C,NEngInd_facMultiz,4);
                    NEngInd_GS_Temp = mul_R15_S16U16_S16((sint)400,temp_U16);    /* 400 = 100 1/min */

                    /* Entry Zustand 13 */
                    NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);

                }
                break;

              	/* Zustand_13: Praediktion */
              	/* ++++++++++++++++++++++ */

              	case A_Zustand13:

                exit_A_Zustand_1();

                if(NEngInd_st== A_Zustand13)
                {
                    /* kein Exit aus Zustand 1 */

                    NEngInd_timecount = 1;

                    /* Zustand_13 -> Zustand_13 */
                    Uebergang_Zustand_11oder13();
                    /* Entry Zustand 13 */
                    NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
                }
                break;


              	/* Zustand_2: Praediktion */
              	/* ++++++++++++++++++++++ */

              	case A_Zustand21:

                /* exit_A_Zustand_2(); */
                if ( NEngInd_dnMotpf <= (sint16)200 )
                {
					/* NEngInd_n_mPLUSm mit aktuellem NEngInd_M_Temp */
                    temp_U16 = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);  

                    if( (temp_U16<=NEngInd_nsollopn) && (NEngInd_nMotgef>NEngInd_nsolMINUSnllub) )
                    {
                    	NEngInd_st = A_ZustandkeinePraediktion3;
                        /* Action Übergang Zustand 3 */
                        NEngInd_timecount = 0;
                        /* Entry Zustand ZP3 */
                        NEngInd_nMotprae = NEngInd_nsollopn;
                        break;
                    }
                    else
                    {
                        NEngInd_st = A_ZustandkeinePraediktion1;
                        /* Action Übergang Zustand 1 */
                        NEngInd_timecount = 0;
                        /* Entry_A_Zustand_ZP1 */
                        NEngInd_nMotprae = NEngInd_nMotgef;
                        break;
                    }

                }
                else
                {   /* NEngInd_dnMotpf > 200 */
                    PUT_B_temp( (NEngInd_nMotprae >=NEngInd_nMaxopn ) || 
                    			( !GET_NEngInd_wped0_5 && (NEngInd_ii==1) && 
                    			(NEngInd_dnMotpf > NEngInd_dnEngThrsh_C ) ) || 
                    			( NEngInd_M_Temp < (sint)20 ) );

                    if (!GET_NEngInd_stvfzg)    /* vfzg==0 */
                    {
                        if(     GET_B_temp ||
                            (  (NEngInd_dnMotfm <= (sint16)100) && (NEngInd_j_Z2 > 5) )       )
                        {

                            NEngInd_st = A_Zustand31;
                            /* Action Zustand 21 -> 31 */
                            NEngInd_M_Temp = 0;
                            NEngInd_j_Z3 = NEngInd_nFacState31_C;    /* 4 = 1 1/min */
                            NEngInd_j_Z3_tmp = NEngInd_nFacState31_C << 5;
                            NEngInd_k = 0;
                            /* Entry Zustand 31 */
                            NEngInd_M_Temp = sub_S16U16_S16(NEngInd_M_Temp,NEngInd_j_Z3_tmp >> 5);
                            NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
                            temp_U16 = (Word)(NEngInd_facMaxForm_C >> 1);
                            NEngInd_j_Z3_tmp = add_U16U16_U16(NEngInd_j_Z3_tmp,temp_U16 << 3);
                            NEngInd_j_Z3 = add_U16U16_U16(NEngInd_j_Z3,temp_U16 >> 2);
                            break;

                        }
                    }
                    else                /* vfzg > 0 */
                    {
                        if(  GET_B_temp || ( (NEngInd_dnMotfm <= (sint16)100) && (NEngInd_j_Z2 > 5) )  )
                        {
                            NEngInd_st = A_Zustand34;
                            /* actions */
                            NEngInd_k = 0;
                            /* Entry Zustand34 */
                            if(NEngInd_nMotgef > NEngInd_nsollopn)
                            {
                                if( (NEngInd_dnMotfm > (sint16)40) )
                                {
                                    NEngInd_j_Z3 = (uint16)64553;  /* 64553 / 2^16 =>  0.985  */
                                }
                                else
                                {   /* NEngInd_dnMotfm <= 10 */
                                    if( NEngInd_dnMotfm > (sint16)-40 )
                                    {
                                        NEngInd_j_Z3 = (uint16)65471;  /* 65471 / 2^16 =>  0.999  */
                                    }
                                    else /* NEngInd_dnMotfm <= -10 */
                                    {
                                        NEngInd_j_Z3 = (uint16)55706;  /* 55706 / 2^16 =>  0.85  */
                                    }
                                }
                            }
                            else
                            {   /* NEngInd_nMotgef <= nsol_w */
                                NEngInd_j_Z3 = 55706;  /* 55706 / 2^16 =>  0.85  */
                            }
							/* NEngInd_j_Z3 * n_rg_z */
                            temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv, NEngInd_j_Z3);      

                            temp_S16 = sub_U16U16_S16(NEngInd_j_Z3, 65535);             /* NEngInd_j_Z3 - 1 */
                            temp_S16 = mul_R16_S16U16_S16(temp_S16,NEngInd_nMotprae); /* n_m * (NEngInd_j_Z3 - 1) */

                            temp_S16 = sub_S16U16_S16(temp_S16,temp_U16);
                            NEngInd_M_Temp   = add_S16U16_S16(temp_S16,NEngInd_nMotgef);

                            NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae,NEngInd_M_Temp);
                            break;
                        }
                    }
                }

                if(NEngInd_st == A_Zustand21)
                {
                    /* kein Exit aus Zustand 2 */
                    /* Action Übergang Zustand 21*/
                    action_A_Zustand21();
                    /* Entry Zustand 21 */
                    NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
                }
                break;


              /* Zustand_3: Praediktion */
              /* ++++++++++++++++++++++ */

              case A_Zustand31:

                exit_A_Zustand_3();

                if(NEngInd_st == A_Zustand31)
                {
                    /* kein Exit aus Zustand 3 */

                    /* U_Zustand31Zustand34 */
                    if ( GET_NEngInd_stvfzg )
                    {
                        NEngInd_st = A_Zustand34;
                        /* Entry Zustand 34 */
                        if(NEngInd_nMotgef > NEngInd_nsollopn)
                        {
                            if( (NEngInd_dnMotfm > (sint16)40) )
                            {
                                NEngInd_j_Z3 = (uint16)64553;  /* 64553 / 2^16 =>  0.985  */
                            }
                            else
                            {   /* NEngInd_dnMotfm <= 10 */
                                if( NEngInd_dnMotfm > (sint16)-40 )
                                {
                                    NEngInd_j_Z3 = (uint16)65471;  /* 65471 / 2^16 =>  0.999  */
                                }
                                else /* NEngInd_dnMotfm <= -10 */
                                {
                                    NEngInd_j_Z3 = (uint16)55706;  /* 55706 / 2^16 =>  0.85  */
                                }
                            }
                        }
                        else
                        {   /* NEngInd_nMotgef <= nsol_w */
                            NEngInd_j_Z3 = 55706;  /* 55706 / 2^16 =>  0.85  */
                        }
                        temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv, NEngInd_j_Z3);      /* NEngInd_j_Z3 * n_rg_z */
                        temp_S16 = sub_U16U16_S16(NEngInd_j_Z3, 65535);             /* NEngInd_j_Z3 - 1 */
                        temp_S16 = mul_R16_S16U16_S16(temp_S16,NEngInd_nMotprae); /* n_m * (NEngInd_j_Z3 - 1) */
                        temp_S16 = sub_S16U16_S16(temp_S16,temp_U16);
                        NEngInd_M_Temp   = add_S16U16_S16(temp_S16,NEngInd_nMotgef);
                        NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae,NEngInd_M_Temp);
                        break;
                    }
                    else
                    {
                        temp_S16 = mul_Rx_S16U16_S16((sint16)-400,(Word)NEngInd_facMaxForm_C,4); /* -100 * Form_max */

                        /* U_Zustand31Zustand32 */
                        if ( NEngInd_M_Temp <= temp_S16 )
                        {
                            NEngInd_st = A_Zustand32;
                            /* Uebergang Action */
                            NEngInd_M_Temp = temp_S16;
                            /* Entry Zustand 32 */
                            if(wped_w > (uint16)6553)    /* 2^16/100 * 10 = 6553 */
                            {
                                NEngInd_k = 1;
                            }
                            if( (NEngInd_M_Temp >= NEngInd_dnMotfm) || (NEngInd_k == 1))
                            {   /*   -6554/2^16 = -0.1   */
                                temp_S16 = mul_R16_S16U16_S16((sint16)-6554,NEngInd_nMotprae);
                                temp_S16 = add_S16U16_S16(temp_S16,NEngInd_nMotgef);
                                /*   58982/2^16 = 0,9   */
                                temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv,(Word)58982);
                                NEngInd_M_Temp = sub_S16U16_S16(temp_S16,temp_U16);
                            }
                            NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae,NEngInd_M_Temp);
                            break;
                        }
                    }
                    /* Static Zustand 31 */
                    NEngInd_M_Temp = sub_S16U16_S16(NEngInd_M_Temp,NEngInd_j_Z3_tmp >> 5);
                    NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
                    temp_U16 = (Word)(NEngInd_facMaxForm_C >> 1);
                    NEngInd_j_Z3_tmp = add_U16U16_U16(NEngInd_j_Z3_tmp,temp_U16 << 3);
                    NEngInd_j_Z3 = add_U16U16_U16(NEngInd_j_Z3,temp_U16 >> 2);
                }
                break;


              	/* Zustand_32: Praediktion */
              	/* ++++++++++++++++++++++ */

              	case A_Zustand32:

                exit_A_Zustand_3();

                if(NEngInd_st== A_Zustand32)
                {
                    /* kein Exit aus Zustand 3 */

                    /*  U_Zustand32Zustand34 */
                    if ( GET_NEngInd_stvfzg )
                    {
                        NEngInd_st = A_Zustand34;
                        /* Entry Zustand 34 */
                        if(NEngInd_nMotgef > NEngInd_nsollopn)
                        {
                            if( (NEngInd_dnMotfm > (sint16)40) )
                            {
                                NEngInd_j_Z3 = (uint16)64553;  /* 64553 / 2^16 =>  0.985  */
                            }
                            else
                            {   /* NEngInd_dnMotfm <= 10 */
                                if( NEngInd_dnMotfm > (sint16)-40 )
                                {
                                    NEngInd_j_Z3 = (uint16)65471;  /* 65471 / 2^16 =>  0.999  */
                                }
                                else /* NEngInd_dnMotfm <= -10 */
                                {
                                    NEngInd_j_Z3 = (uint16)55706;  /* 55706 / 2^16 =>  0.85  */
                                }
                            }
                        }
                        else
                        {   /* NEngInd_nMotgef <= nsol_w */
                            NEngInd_j_Z3 = 55706;  /* 55706 / 2^16 =>  0.85  */
                        }
                        temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv, NEngInd_j_Z3);      /* NEngInd_j_Z3 * n_rg_z */
                        temp_S16 = sub_U16U16_S16(NEngInd_j_Z3, 65535);             /* NEngInd_j_Z3 - 1 */
                        temp_S16 = mul_R16_S16U16_S16(temp_S16,NEngInd_nMotprae); /* n_m * (NEngInd_j_Z3 - 1) */
                        temp_S16 = sub_S16U16_S16(temp_S16,temp_U16);
                        NEngInd_M_Temp   = add_S16U16_S16(temp_S16,NEngInd_nMotgef);
                        NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae,NEngInd_M_Temp);
                    }
                    else
                    {
                        temp_S16 = mul_Rx_S16U16_S16((sint16)1000,(Word)NEngInd_facMaxForm_C,4); /* 250min-1 = 1000 */

                        /* U_Zustand32Zustand33 */
                        if ( (NEngInd_dnMotpf < temp_S16) && (NEngInd_k == 0))
                        {
                            NEngInd_st = A_Zustand33;
                            /* Entry Zustand 33 */
                            /*  49152 / 2^15  = 1,5  */
                            temp_S16 = mul_R15_S16U16_S16(NEngInd_dnMotfm,(Word)49152);
                            if( NEngInd_M_Temp > temp_S16 )
                            {
                                NEngInd_M_Temp = temp_S16;
                            }
                            else
                            {   /*  58982 / 2^16 = 0.9  */
                                NEngInd_M_Temp = mul_R16_S16U16_S16(NEngInd_M_Temp,(Word)58982);
                            }
                            NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
                        }
                        else
                        {
                            /* Uebergang Zustand 32 nach Zustand 32 */
							/* -400 = -100 min-1 */
                            NEngInd_M_Temp = mul_Rx_S16U16_S16((sint16)-400,(Word)NEngInd_facMaxForm_C,4); 
                            /* Entry Zustand 32 */
                            if(wped_w > (uint16)6553)    /* 2^16/100 * 10 = 6553 */
                            {
                                NEngInd_k = 1;
                            }
                            if( (NEngInd_M_Temp >= NEngInd_dnMotfm) || (NEngInd_k == 1))
                            {   /*   -6554/2^16 = -0.1   */
                                temp_S16 = mul_R16_S16U16_S16((sint16)-6554,NEngInd_nMotprae);
                                temp_S16 = add_S16U16_S16(temp_S16,NEngInd_nMotgef);
                                /*   58982/2^16 = 0,9   */
                                temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv,(Word)58982);
                                NEngInd_M_Temp = sub_S16U16_S16(temp_S16,temp_U16);
                            }
                            NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae,NEngInd_M_Temp);
                        }
                    }
                }
                break;


              	/* Zustand_33: Praediktion */
              	/* ++++++++++++++++++++++ */

	            case A_Zustand33:

                exit_A_Zustand_3();

                if(NEngInd_st== A_Zustand33)
                {
                    /* kein Exit aus Zustand 3 */

                    /* U_Zustand33Zustand34 */
                    if ( GET_NEngInd_stvfzg )
                    {
                        NEngInd_st = A_Zustand34;
                        /* Entry Zustand 34 */
                        if(NEngInd_nMotgef > NEngInd_nsollopn)
                        {
                            if( (NEngInd_dnMotfm > (sint16)40) )
                            {
                                NEngInd_j_Z3 = (uint16)64553;  /* 64553 / 2^16 =>  0.985  */
                            }
                            else
                            {   /* NEngInd_dnMotfm <= 10 */
                                if( NEngInd_dnMotfm > (sint16)-40 )
                                {
                                    NEngInd_j_Z3 = (uint16)65471;  /* 65471 / 2^16 =>  0.999  */
                                }
                                else /* NEngInd_dnMotfm <= -10 */
                                {
                                    NEngInd_j_Z3 = (uint16)55706;  /* 55706 / 2^16 =>  0.85  */
                                }
                            }
                        }
                        else
                        {   /* NEngInd_nMotgef <= nsol_w */
                            NEngInd_j_Z3 = 55706;  /* 55706 / 2^16 =>  0.85  */
                        }
                        temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv, NEngInd_j_Z3);      /* NEngInd_j_Z3 * n_rg_z */
                        temp_S16 = sub_U16U16_S16(NEngInd_j_Z3, 65535);             /* NEngInd_j_Z3 - 1 */
                        temp_S16 = mul_R16_S16U16_S16(temp_S16,NEngInd_nMotprae); /* n_m * (NEngInd_j_Z3 - 1) */
                        temp_S16 = sub_S16U16_S16(temp_S16,temp_U16);
                        NEngInd_M_Temp   = add_S16U16_S16(temp_S16,NEngInd_nMotgef);
                        NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae,NEngInd_M_Temp);
                    }
                    else  /* kein Sprung aus Zustand 33 */
                    {
                        /* Entry Zustand 33 */
                        /*  49152 / 2^15  = 1,5  */
                        temp_S16 = mul_R15_S16U16_S16(NEngInd_dnMotfm,(Word)49152);
                        if( NEngInd_M_Temp > temp_S16 )
                        {
                            NEngInd_M_Temp = temp_S16;
                        }
                        else
                        {   /*  58982 / 2^16 = 0.9  */
                            NEngInd_M_Temp = mul_R16_S16U16_S16(NEngInd_M_Temp,(Word)58982);
                        }
                        NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
                    }
                }

                break;

              	/* Zustand_34: Praediktion */
              	/* ++++++++++++++++++++++ */

              	case A_Zustand34:

                exit_A_Zustand_3();

                if(NEngInd_st== A_Zustand34)
                {   /* keine Exit aus Zustand 34  */

                    /* U_Zustand34Zustand31 */
                    if ( !GET_NEngInd_stvfzg )
                    {
                        NEngInd_st = A_Zustand31; /* in Zustand 31 ist NEngInd_j_Z3 eine Drehzahl */
                        /* Wenn die Faktoren in Drehzahl umgerechnet werden sind dies 3 Inkr - eigentlich Schwachsinn, 
                        aber Simulink rechnet das */
                        NEngInd_j_Z3 = 3;  /*  0.85 =  3 1/min */
                                   /*  0.985 = 3 1/min */
                                   /*  0.999 = 3 1/min */
                        NEngInd_j_Z3_tmp = 96;     
                        /* Hilfsgroesse zur feineren Berechnung von NEngInd_M_Temp... 96 = 0.75 1/min */
                        /* Entry Zustand 31 */
                        NEngInd_M_Temp = sub_S16U16_S16(NEngInd_M_Temp,NEngInd_j_Z3_tmp >> 5);
                        NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
                        temp_U16 = (Word)(NEngInd_facMaxForm_C >> 1);
                        NEngInd_j_Z3_tmp = add_U16U16_U16(NEngInd_j_Z3_tmp,temp_U16 << 3);
                        NEngInd_j_Z3 = add_U16U16_U16(NEngInd_j_Z3,temp_U16 >> 2);
                    }
                    else    /* kein Sprung aus Zustand 34 */
                    {
                        /* Entry Zustand 34 */
                        if(NEngInd_nMotgef > NEngInd_nsollopn)
                        {
                            if( (NEngInd_dnMotfm > (sint16)40) )
                            {
                                NEngInd_j_Z3 = (uint16)64553;  /* 64553 / 2^16 =>  0.985  */
                            }
                            else
                            {   /* NEngInd_dnMotfm <= 10 */
                                if( NEngInd_dnMotfm > (sint16)-40 )
                                {
                                    NEngInd_j_Z3 = (uint16)65471;  /* 65471 / 2^16 =>  0.999  */
                                }
                                else /* NEngInd_dnMotfm <= -10 */
                                {
                                    NEngInd_j_Z3 = (uint16)55706;  /* 55706 / 2^16 =>  0.85  */
                                }
                            }
                        }
                        else
                        {   /* NEngInd_nMotgef <= nsol_w */
                            NEngInd_j_Z3 = 55706;  /* 55706 / 2^16 =>  0.85  */
                        }
                        temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv, NEngInd_j_Z3);      /* NEngInd_j_Z3 * n_rg_z */
                        temp_S16 = sub_U16U16_S16(NEngInd_j_Z3, 65535);             /* NEngInd_j_Z3 - 1 */
                        temp_S16 = mul_R16_S16U16_S16(temp_S16,NEngInd_nMotprae); /* n_m * (NEngInd_j_Z3 - 1) */
                        temp_S16 = sub_S16U16_S16(temp_S16,temp_U16);
                        NEngInd_M_Temp   = add_S16U16_S16(temp_S16,NEngInd_nMotgef);
                        NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae,NEngInd_M_Temp);
                    }
                }

                break;


              	/* Zustand_4: Praediktion */
              	/* ++++++++++++++++++++++ */

              	case A_Zustand41:

                /* Uebergang aus Zustand 4 */
              	exit_A_Zustand_4();

              	if(NEngInd_st== A_Zustand41)
              	{   /* keine Exit aus Zustand 4  */
              		temp_U16 = add_U16S16_U16(NEngInd_nMotprae, NEngInd_MG_Temp);

                    if ( temp_U16 >= NEngInd_nsollopn )
                    {
                        /* actions */
                        NEngInd_M_Temp = NEngInd_MG_Temp;

                        NEngInd_st = A_Zustand42;
                        entry_E_Zustand42();
                    }
                    else
                    {
                        NEngInd_st = A_Zustand43;
                        entry_E_Zustand43();
                    }

                }
              	break;


              	case A_Zustand42:

                exit_A_Zustand_4();

                if(NEngInd_st== A_Zustand42)
                {   /* keine Exit aus Zustand 4  */
                    temp_U16 = add_U16S16_U16(NEngInd_nMotprae, NEngInd_MG_Temp);

                    if ( temp_U16 >= NEngInd_nsollopn )
                    {
                        NEngInd_st = A_Zustand42;
                        /* actions */
                        NEngInd_M_Temp = NEngInd_MG_Temp;
                        /* Entry Action */
                        entry_E_Zustand42();
                    }
                    else
                    {
                        NEngInd_st = A_Zustand43;
                        entry_E_Zustand43();
                    }

                }
              	break;


              	case A_Zustand43:

                /* Übergang aus Zustand 4 */
                exit_A_Zustand_4();

                if(NEngInd_st== A_Zustand43)
                {   /* keine Exit aus Zustand 4  */

                    if (GET_NEngInd_wped0_5)
                    {
                        temp_U16 = add_U16S16_U16(NEngInd_nMotprae, NEngInd_MG_Temp);
                        if ( temp_U16 >= NEngInd_nsollopn )
                        {
                            NEngInd_st = A_Zustand42;
                            entry_E_Zustand42();
                            break;
                        }
                        else
                        {
                            NEngInd_st = A_Zustand43;
                            entry_E_Zustand43();
                            break;
                        }

                    }
                    else
                    {
                        /*  if (wped<=0.5 */
                        if (NEngInd_dnMotfm >= (sint16)60)
                        {
                            NEngInd_st = A_Zustand44;
                            /* Action Übergang Zustand 44 */
                            temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv,(uint16)64225);  /*  64225/2^16 = 0,98  */
							/* -1311/2^16 = -0.02     -0.02 = 0.98-1 */
                            temp_S16 = mul_R16_S16U16_S16((sint16)-1311,NEngInd_nMotprae);    
                            temp_S16 = sub_S16U16_S16(temp_S16,temp_U16);
                            NEngInd_M_Temp = add_S16U16_S16(temp_S16,NEngInd_nMotgef);
                            /* Entry Zustand 44 */
                            entry_E_Zustand44();
                            break;
                        }
                    }
                    entry_E_Zustand43();        /* Static Zustand 43 */
                }
              	break;

              	case A_Zustand44:

                /* Übergang aus Zustand 4 */
                exit_A_Zustand_4();

                if(NEngInd_st== A_Zustand44)
                {   /* keine Exit aus Zustand 4  */
                    if (GET_NEngInd_wped0_5)
                    {
                        temp_U16 = add_U16S16_U16(NEngInd_nMotprae, NEngInd_MG_Temp);
                        if ( temp_U16 >= NEngInd_nsollopn )
                        {
                            NEngInd_st = A_Zustand42;
                            entry_E_Zustand42();
                        }
                        else
                        {
                            NEngInd_st = A_Zustand43;
                            entry_E_Zustand43();
                        }

                    }
                    else
                    {
                        NEngInd_st = A_Zustand44;
                        /* Action Übergang Zustand 44 */
                        temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv,(uint16)64225);  /*  64225/2^16 = 0,98  */
						/* -1311/2^16 = -0.02     -0.02 = 0.98-1 */
                        temp_S16 = mul_R16_S16U16_S16((sint16)-1311,NEngInd_nMotprae);    
                        temp_S16 = sub_S16U16_S16(temp_S16,temp_U16);
                        NEngInd_M_Temp = add_S16U16_S16(temp_S16,NEngInd_nMotgef);
                        /* Entry Zustand 44 */
                        entry_E_Zustand44();
                    }
                }
              	break;

              	default:
                NEngInd_st = A_Initialisierung;
              	break;
            }
        }   /* end of statemachine */


        /*++++++++++++++++++++++++++*/
        /*     ttippin-Funktion     */
        /*++++++++++++++++++++++++++*/

        if (NEngInd_timecount==1)
        {
            if(NEngInd_tiTippin<MAXBYTE)
            {
                NEngInd_tiTippin++;
            }
        }
        else
        {
            NEngInd_tiTippin = 0;
        }
        /* ENDE tippin-Funktion */

        /*++++++++++++++++++++++++++*/
        /*       Delta_nmot         */
        /*++++++++++++++++++++++++++*/
        temp_S16 = sub_U16U16_S16(NEngInd_nMotprae,NEngInd_nMotpraedv);
        temp_U16 = add_U16S16_U16(NEngInd_nMotprae,temp_S16);
        NEngInd_dnMotpf = sub_U16U16_S16(temp_U16,NEngInd_nMotgef);

        NEngInd_nMotpraedv = NEngInd_nMotprae;   /* refresh nmotprea_dv */
        /* Ende Delta_nmot */

        /* NEngInd_facMultiz = KL_TANHDNMOT;*/
        /*ipocurve liefert sint16; ist nur halber bereich von uint16, daher lshift um 1*/
        NEngInd_facMultiz=(SrvX_IpoCurveS16(NEngInd_dnMotpf, NEngInd_facNOptMul_CUR) << 1);


        /* Vorwahl Tiefpass 4 */
        if(GET_NEngInd_stvfzg)
        {
            PUT_B_temp(GET_B_ddzmd);

            if(GET_B_autget && GET_B_temp)
            {
                NEngInd_tiFilter4 = 0;
            }
            else
            {
               	/* NEngInd_tiFilter4 = KL_TN4NMOTF;*/
            	NEngInd_tiFilter4=SrvX_IpoCurveS16(NEngInd_nMotgef, NEngInd_tiFlt4Alt_CUR);
            }
        }
        else
        {
            NEngInd_tiFilter4 = NEngInd_tiFlt4_C;
        }

        /*++++++++++++++++++++++++++*/
        /* Tiefpass 4 */
        /*++++++++++++++++++++++++++*/
        temp_U16 = NEngInd_tiFilter4;
        temp_U16++;                     /* temp_U16 = TSCHRITT + TNFILTER3 --> +1 da TSCHRITT=20ms=1 Inkr. ist */


        temp_U16_2=div_U32U16_U16( (uint32)(((uint16)NEngInd_tiFilter4<<16) + MINWORD),temp_U16);



        temp_U16_2 = mul_R16_U16U16_U16(temp_U16_2, NEngInd_nMotopg);


        temp_U16 = div_U16U16_U16(NEngInd_nMotprae,temp_U16);

        NEngInd_nMotopg = add_U16U16_U16(temp_U16,temp_U16_2);
        /* Ende Tiefpass 4 */

        /* zu DDO */
        if( NEngInd_swtNOpt_C==1 )
        {
            NEngInd_nMotopv = NEngInd_nMotged;
        }
        else
        {
            if( NEngInd_swtNOpt_C==2 )
            {
                NEngInd_nMotopv = NEngInd_nMotgef;
            }
            else
            {
                if( NEngInd_swtNOpt_C==3 )
                {
                    NEngInd_nMotopv = NEngInd_nMotopg;
                }
                else
                {
                    NEngInd_nMotopv = MINWORD;
                }
            }
        }

        /* Fehrstufe oder Anforderung Kurztrip */
        if( GET_B_fa )
        {
            NEngInd_nmotop = NEngInd_nMotged;
        }
        else
        {
            NEngInd_nmotop = NEngInd_nMotopv;
        }


    }
    /* Im Nachlauf wird die aktuelle Drehzahl geschrieben */
    else   /* CoEng_st==COENG_STOPPING)*/
    {
        NEngInd_nMotged = nmot_w1;
        NEngInd_nMotprae = nmot_w1;
        NEngInd_nMotgef = nmot_w1;
        NEngInd_nMotopv = nmot_w1;
        NEngInd_nmotop = nmot_w1;
        NEngInd_nMotopg = nmot_w1;
    }

	/**************************** Outputadapter ****************************************/
   	/* NEngInd_nOpt=(sint16)NEngInd_nmotop/2; */

    NEngInd_nOpt = (sint16)SrvB_MulDiv32((sint32)NEngInd_nmotop, NENGIND_NMOT_DEN, NENGIND_NMOT_NUM);
	NEngInd_stSigNOpt = 0;/* The status message is updated with 0 since signal is valid */

	/***********************************************************************************/

#else /* #if (SWSVW_ENGNDISPOPTM_SY == FALSE) for Normal proc calculation */	
	{
		/*Optimized engine speed sent to CAN (NEngInd_nOpt) gets the value directly from SwsVW_nEngDsplOpt*/
		NEngInd_nOpt	=	SwsVW_nEngDsplOpt;
		NEngInd_stSigNOpt = 0;/* The status message is updated with 0 since signal is valid */
	}
#endif /*  #if (SWSVW_ENGNDISPOPTM_SY == FALSE) for Normal proc calculation */	
}



/****************************************************************
process: exit_A_ZustandkeinePraediktion
purpose:
         Function is called
         from 20ms exiting state
input:   void
output:  void
****************************************************************/

#if (SWSVW_ENGNDISPOPTM_SY == FALSE)
static void exit_A_ZustandkeinePraediktion(void)
{
	if (U_ZustandkeinePraediktionInitialisierung)
    {
    	NEngInd_st = A_Initialisierung;
        /* Entry Initialisierung */
        NEngInd_nMotprae = NEngInd_nMotgef;             /* n_m = n_rg */
    }
    else
    {
        if (U_ZustandkeinePraediktionZustand11)
        {
        	NEngInd_st = A_Zustand11;
            NEngInd_ii = 0;                         /* Uebergang action */
			/* 200 1/min = 800, FVANSTIEG = b16 -> shift4  */
            NEngInd_M_Temp =  mul_Rx_S16U16_S16((sint)800,(Word)NEngInd_facEngOptSlope_C,4);
            /* 100 1/min = 400, FVSTEIG = b16 -> shift4  */ 
            NEngInd_GS_Temp = mul_Rx_S16U16_S16((sint)400,(Word)NEngInd_facEngOptSlope1_C,4); 
            /* Entry Zustand_11 */
            NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotgef,NEngInd_M_Temp);
        }
    }
}

#endif
/****************************************************************
process: exit_A_Zustand_1
purpose:
         Function is called
         from 20ms exiting state
input:   void
output:  void
****************************************************************/
#if (SWSVW_ENGNDISPOPTM_SY == FALSE)
static void exit_A_Zustand_1(void)
{
    Int16   temp_S16;
    Word    temp_U16;

    if(U_Zustand1Zustand2)
    {
    	NEngInd_st = A_Zustand21;

        /* actions */
        NEngInd_j_Z2 = 0;

        action_A_Zustand21(); /* entspricht action exit Zustand_1 */
        NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
    }
    else
    {
    	if (GET_NEngInd_stvfzg)
        {
        	if ( (NEngInd_nMotprae >= NEngInd_nMaxopn) || 
              	 (NEngInd_nMotgef <= NEngInd_nsollopn) || 
               	 (NEngInd_nMotgef <= NEngInd_nsolMINUSnllub) )
            {
            	NEngInd_st = A_Zustand34;

                /* actions */
                NEngInd_k = 0;

                /* Entry Zustand34 */
                if(NEngInd_nMotgef > NEngInd_nsollopn)
                {
                	if( (NEngInd_dnMotfm > (sint16)40) )
                    {
                    	NEngInd_j_Z3 = (uint16)64553;  /* 64553 / 2^16 =>  0.985  */
                    }
                    else
                    {   /* NEngInd_dnMotfm <= 10 */
                    	if( NEngInd_dnMotfm > (sint16)-40 )
                        {
                            NEngInd_j_Z3 = (uint16)65471;  /* 65471 / 2^16 =>  0.999  */
                        }
                        else /* NEngInd_dnMotfm <= -10 */
                        {
                            NEngInd_j_Z3 = (uint16)55706;  /* 55706 / 2^16 =>  0.85  */
                        }
                    }
                }
                else
                {   /* NEngInd_nMotgef <= nsol_w */
                    NEngInd_j_Z3 = 55706;  /* 55706 / 2^16 =>  0.85  */
                }
                temp_U16 = mul_R16_U16U16_U16(NEngInd_nmotgdv, NEngInd_j_Z3);      /* NEngInd_j_Z3 * n_rg_z */
                temp_S16 = sub_U16U16_S16(NEngInd_j_Z3, 65535);             /* NEngInd_j_Z3 - 1 */
                temp_S16 = mul_R16_S16U16_S16(temp_S16,NEngInd_nMotprae); /* n_m * (NEngInd_j_Z3 - 1) */
                temp_S16 = sub_S16U16_S16(temp_S16,temp_U16);
                NEngInd_M_Temp   = add_S16U16_S16(temp_S16,NEngInd_nMotgef);
                NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae,NEngInd_M_Temp);
            }
        }
        else
        {   /* NEngInd_stvfzg = 0 , ->  vfzg = 0  */
            if( (NEngInd_nMotprae >= NEngInd_nMaxopn) || (NEngInd_nMotgef <= NEngInd_nsolMINUSnllub) )
            {
                NEngInd_st = A_Zustand31;
                /* Action Übergang Zustand 31 */
                NEngInd_M_Temp = 0;
                NEngInd_j_Z3 = NEngInd_nFacState31_C;    /* 4 = 1 1/min */
                NEngInd_j_Z3_tmp = NEngInd_nFacState31_C << 5;
                NEngInd_k = 0;
                /* Entry Zustand 31 */
                NEngInd_M_Temp = sub_S16U16_S16(NEngInd_M_Temp,NEngInd_j_Z3_tmp >> 5);
                NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
                temp_U16 = (Word)(NEngInd_facMaxForm_C >> 1);
                NEngInd_j_Z3_tmp = add_U16U16_U16(NEngInd_j_Z3_tmp,temp_U16 << 3);
                NEngInd_j_Z3 = add_U16U16_U16(NEngInd_j_Z3,temp_U16 >> 2);
            }
        }
    }
}
#endif

/****************************************************************
process: action_A_Zustand21
purpose:
         Function is called
         from 20ms exiting state
input:   void
output:  void
****************************************************************/
#if (SWSVW_ENGNDISPOPTM_SY == FALSE)
static void action_A_Zustand21 (void)
{
    Int16   temp_S16;
    Int16   temp_S16_2;

    temp_S16 = sub_S16S16_S16(NEngInd_facEngOptConv_C,(sint16)1024);    /* v_konver_1 - 1 */

    temp_S16 = mul_Rx_S16U16_S16(temp_S16,NEngInd_nMotprae,10);

    temp_S16_2 = mul_Rx_S16U16_S16(NEngInd_facEngOptConv_C,NEngInd_nmotgdv,10);

    temp_S16 = sub_S16U16_S16(temp_S16,temp_S16_2);

    NEngInd_MG_Temp = add_S16U16_S16(temp_S16,NEngInd_nMotgef);

    NEngInd_j_Z2++;

    temp_S16 = div_S32S16_S16((NEngInd_MG_Temp>>6),(Word)(NEngInd_MG_Temp<<10),NEngInd_M_Temp); /*   1,0 = 2^10  */

    if( temp_S16 <= NEngInd_facEngOptConv_C )
    {
        NEngInd_MG_Temp = mul_Rx_S16S16_S16(NEngInd_M_Temp,NEngInd_facEngOptConv_C,10);
    }

    temp_S16 = div_S32S16_S16((NEngInd_MG_Temp>>6),(Word)(NEngInd_MG_Temp<<10),NEngInd_dnMotfm);

    if( temp_S16 >(sint16)(NEngInd_facEngOptConv_C*(-1)) && 
    	(temp_S16 < NEngInd_facEngOptConv_C) && !GET_NEngInd_stvfzg )
    {
        NEngInd_MG_Temp = mul_Rx_S16S16_S16(NEngInd_dnMotfm,NEngInd_facEngOptConv_C,10);
    }

    if( (NEngInd_MG_Temp <= NEngInd_M_Temp) || GET_NEngInd_wped0_5 )
    {
        NEngInd_M_Temp = NEngInd_MG_Temp;
    }

}
#endif

/****************************************************************
process: entry_E_Zustand41
purpose:
         Function is called
         from 20ms exiting state
input:   void
output:  void
****************************************************************/
#if (SWSVW_ENGNDISPOPTM_SY == FALSE)
static void entry_E_Zustand41(void)             /* mg = n_rg + n_m*xx - n_rg_z*yy */
{
    Int16   temp_S16;
    Int16   temp_S16_1;
    Int16   temp_S16_2;


    /* Entry Zustand 41*/
    NEngInd_l_Z4 = 0;
    NEngInd_k_Z4 = 0;
    NEngInd_nMotprae = NEngInd_n_mPLUSm;

    temp_S16 = div_S32S16_S16((NEngInd_M_Temp>>2),(Word)(NEngInd_M_Temp<<14),NEngInd_dnMotfm);

            /* 1,1 => 18022/2^14,  1,0 = 2^14 und 0.9 = 14746/2^14  */
    if((!((!GET_NEngInd_stPrae) && ((((NEngInd_dnMotpf > (sint16)-200) && (temp_S16<= (sint16)18022) &&
        (temp_S16 >= (sint16)14746))  ||  ((NEngInd_dnMotpf > (sint16)-200) && (NEngInd_nMotprae == NEngInd_nsollopn))
        || (NEngInd_dnMotpf>0)))) && (!(GET_NEngInd_stPrae))))
    {
        temp_S16   = (sint16)31949;                         /*  31949/2^15 = 0,975  */
        temp_S16_1 = (sint16)-819;                          /*   -819/2^15 = -0,025  = 1 - 0,975  */

        temp_S16_1 = mul_R15_S16U16_S16(temp_S16_1,NEngInd_nMotprae);
        temp_S16_2 = mul_R15_S16U16_S16(temp_S16,NEngInd_nmotgdv);
        temp_S16 = sub_S16S16_S16(temp_S16_1,temp_S16_2);
        NEngInd_MG_Temp = add_S16U16_S16(temp_S16,NEngInd_nMotgef);

        temp_S16 = div_S32S16_S16((NEngInd_MG_Temp>>2),((Word)NEngInd_MG_Temp<<14),NEngInd_M_Temp);
                                                                  /* 16384 = 1 */
        /* 13107 = 0,8          19661 = 1,2 */
        if( ((temp_S16 < (sint)13107) || (temp_S16 > (sint)19661)) && (NEngInd_l_Z4 == 0) )
        {
            NEngInd_MG_Temp = mul_Rx_S16S16_S16(NEngInd_M_Temp,(sint)15958,14);  /* 15958 = 0,975 */
        }

    }

}
#endif
/****************************************************************
process: entry_E_Zustand42
purpose:
         Function is called
         from 20ms exiting state
input:   void
output:  void
****************************************************************/
#if (SWSVW_ENGNDISPOPTM_SY == FALSE)
static void entry_E_Zustand42(void)             /* mg = n_rg + n_m*xx - n_rg_z*yy */
{
    Int16   temp_S16;
    Int16   temp_S16_1;
    Int16   temp_S16_2;
    Word    temp_U16;

    NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
    temp_S16 = div_S32S16_S16((NEngInd_M_Temp>>2),(Word)(NEngInd_M_Temp<<14),NEngInd_dnMotfm);
    if (!((!GET_NEngInd_stPrae) && (((NEngInd_dnMotpf > (sint16)-200) && (temp_S16<= (sint16)18022) &&
        (temp_S16 >= (sint16)14746))  ||  ((NEngInd_dnMotpf > (sint16)-200) && (NEngInd_nMotprae == NEngInd_nsollopn))
        || (NEngInd_dnMotpf>0))) && (!(GET_NEngInd_stPrae)))
    {
        if(GET_NEngInd_wped0_5)
        {
            NEngInd_l_Z4 = 1;
            NEngInd_k_Z4 = (uint16)32768;                                 /*  32768/2^15 = 1      */
        }

        temp_U16 = mul_R15_U16U16_U16(NEngInd_k_Z4,(uint16)5734);   /*   5734/2^15 = 0,175  */
        temp_S16 = sub_U16U16_S16((uint16)31949, temp_U16); /*  31949/2^15 = 0,975  */
        temp_S16_1 = sub_S16U16_S16(temp_S16,(uint16)32768);    /*  32768/2^15 = 1      */

        temp_S16_1 = mul_R15_S16U16_S16(temp_S16_1,NEngInd_nMotprae);
        temp_S16_2 = mul_R15_S16U16_S16(temp_S16,NEngInd_nmotgdv);
        temp_S16 = sub_S16S16_S16(temp_S16_1,temp_S16_2);
        NEngInd_MG_Temp = add_S16U16_S16(temp_S16,NEngInd_nMotgef);

        temp_S16 = div_S32S16_S16((NEngInd_MG_Temp>>2),((Word)NEngInd_MG_Temp<<14),NEngInd_M_Temp);
                                                                  /* 16384 = 1 */
            /* 13107 = 0,8          19661 = 1,2 */
        if( ((temp_S16 < (sint)13107) || (temp_S16 > (sint)19661)) && (NEngInd_l_Z4 == 0) )
        {
            NEngInd_MG_Temp = mul_Rx_S16S16_S16(NEngInd_M_Temp,(sint)15958,14);  /* 15958 = 0,975 */
        }
    }

}
#endif

/****************************************************************
process: entry_E_Zustand43
purpose:
         Function is called
         from 20ms exiting state
input:   void
output:  void
****************************************************************/
#if (SWSVW_ENGNDISPOPTM_SY == FALSE)
static void entry_E_Zustand43(void)             /* mg = n_rg + n_m*xx - n_rg_z*yy */
{
    Int16   temp_S16;
    Int16   temp_S16_1;
    Int16   temp_S16_2;
    Word    temp_U16;

    NEngInd_nMotprae = NEngInd_nsollopn;
    temp_S16 = div_S32S16_S16((NEngInd_M_Temp>>2),(Word)(NEngInd_M_Temp<<14),NEngInd_dnMotfm);
    if (!((!GET_NEngInd_stPrae) && (((NEngInd_dnMotpf > (sint16)-200) && (temp_S16<= (sint16)18022) &&
        (temp_S16 >= (sint16)14746))  ||  ((NEngInd_dnMotpf > (sint16)-200) && (NEngInd_nMotprae == NEngInd_nsollopn))
        || (NEngInd_dnMotpf>0))) && (!(GET_NEngInd_stPrae)))
    {
        if(GET_NEngInd_wped0_5)
        {
            NEngInd_l_Z4 = 1;
            NEngInd_k_Z4 = (uint16)32768;                                 /*  32768/2^15 = 1      */

            temp_U16 = mul_R15_U16U16_U16(NEngInd_k_Z4,(uint16)5734);   /*   5734/2^15 = 0,175  */
            temp_S16 = sub_U16U16_S16((uint16)31949, temp_U16); /*  31949/2^15 = 0,975  */
            temp_S16_1 = sub_S16U16_S16(temp_S16,(uint16)32768);    /*  32768/2^15 = 1      */

            temp_S16_1 = mul_R15_S16U16_S16(temp_S16_1,NEngInd_nMotprae);
            temp_S16_2 = mul_R15_S16U16_S16(temp_S16,NEngInd_nmotgdv);
            temp_S16 = sub_S16S16_S16(temp_S16_1,temp_S16_2);
            NEngInd_MG_Temp = add_S16U16_S16(temp_S16,NEngInd_nMotgef);
        }
    }

}
#endif
/****************************************************************
process: entry_E_Zustand44
purpose:
         Function is called
         from 20ms exiting state
input:   void
output:  void
****************************************************************/
#if (SWSVW_ENGNDISPOPTM_SY == FALSE)
static void entry_E_Zustand44(void)             /* mg = n_rg + n_m*xx - n_rg_z*yy */
{
    Int16   temp_S16;
    Int16   temp_S16_1;
    Int16   temp_S16_2;
    Word    temp_U16;

    temp_S16 = add_S16U16_S16(NEngInd_M_Temp,NEngInd_nMotprae);
    if(temp_S16 <= NEngInd_nsollopn)
    {
        NEngInd_M_Temp = 0;
    }
    NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
    temp_S16 = div_S32S16_S16((NEngInd_M_Temp>>2),(Word)(NEngInd_M_Temp<<14),NEngInd_dnMotfm);

    if (!((!GET_NEngInd_stPrae) && (((NEngInd_dnMotpf > (sint16)-200) && (temp_S16<= (sint16)18022) &&
        (temp_S16 >= (sint16)14746))  ||  ((NEngInd_dnMotpf > (sint16)-200) && (NEngInd_nMotprae == NEngInd_nsollopn))
        || (NEngInd_dnMotpf>0))) && (!(GET_NEngInd_stPrae)))
    {
        if(GET_NEngInd_wped0_5)
        {
            NEngInd_l_Z4 = 1;
            NEngInd_k_Z4 = (uint16)32768;                                 /*  32768/2^15 = 1      */

            temp_U16 = mul_R15_U16U16_U16(NEngInd_k_Z4,(uint16)5734);   /*   5734/2^15 = 0,175  */
            temp_S16 = sub_U16U16_S16((uint16)31949, temp_U16); /*  31949/2^15 = 0,975  */
            temp_S16_1 = sub_S16U16_S16(temp_S16,(uint16)32768);    /*  32768/2^15 = 1      */

            temp_S16_1 = mul_R15_S16U16_S16(temp_S16_1,NEngInd_nMotprae);
            temp_S16_2 = mul_R15_S16U16_S16(temp_S16,NEngInd_nmotgdv);
            temp_S16 = sub_S16S16_S16(temp_S16_1,temp_S16_2);
            NEngInd_MG_Temp = add_S16U16_S16(temp_S16,NEngInd_nMotgef);
        }
    }

}
#endif
/****************************************************************
process: exit_A_Zustand_3
purpose:
         Function is called
         from 20ms exiting state
input:   void
output:  void
****************************************************************/
#if (SWSVW_ENGNDISPOPTM_SY == FALSE)
static void exit_A_Zustand_3 (void)
{
    Int16   temp_S16;
    Int16   temp_S16_2;
    Word    temp_U16;
    bit     B_temp;

    temp_S16 = div_S32S16_S16((NEngInd_M_Temp>>2),(Word)(NEngInd_M_Temp<<14),NEngInd_dnMotfm);
    temp_U16 = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);  /* NEngInd_n_mPLUSm mit aktuellem NEngInd_M_Temp */

    if(!GET_NEngInd_stPrae)
    {
        if( NEngInd_dnMotpf <= (sint16)200 )  /* 200 = 50 min-1  */
        {

                          /* 1,1 => 18022/2^14,  1,0 = 2^14 und 0.9 = 14746/2^14  */
            PUT_B_temp( (temp_S16 <= (sint16)18022) && (temp_S16 >= (sint16)14746) );
            if( (GET_B_temp)  ||  (GET_NEngInd_wped0_5) || (temp_U16 <= NEngInd_nsollopn) || 
            	(NEngInd_k == 1) || (NEngInd_nMotgef <= NEngInd_nsolMINUSnllub) || (GET_NEngInd_stvfzg) )
            {
                if((temp_U16 <= NEngInd_nsollopn) && (NEngInd_nMotgef > NEngInd_nsolMINUSnllub))
                {
                    NEngInd_st = A_ZustandkeinePraediktion3;
                    NEngInd_timecount=0;
                    /* Entry Zustand ZP3 */
                    NEngInd_nMotprae = NEngInd_nsollopn;

                }
                else
                {
                    NEngInd_st = A_ZustandkeinePraediktion1;
                    NEngInd_timecount=0;
                    /* Entry_A_Zustand_ZP1 */
                    NEngInd_nMotprae = NEngInd_nMotgef;             /* n_m = n_rg */
                }
            }
            else
            {
                if (NEngInd_dnMotpf <= 0)
                {
                    NEngInd_st = A_Zustand41;
                    /* Action Übergang Zustand 41 */
                    NEngInd_timecount=0;
                    /* Entry Zustand 41*/
                    entry_E_Zustand41();
                }
            }
        }
    }
    else
    {
        if(NEngInd_tiTippin > NEngInd_facTippIn_C)
        {
            NEngInd_st = A_Zustand12;
            /* Action Übergang Zustand 12 */
            NEngInd_timecount=0;
            NEngInd_ii = 1;
            /* Entry Zustand 12 */
            temp_S16 = mul_R15_S16U16_S16(NEngInd_dnMotpf,(uint16)24576); /* 24576/2^15 = 0,75 */
            NEngInd_MG_Temp =  temp_S16*(-1);
            temp_S16 = div_S32S16_S16(NEngInd_M_Temp,MINWORD,NEngInd_MG_Temp);

            if(  (temp_S16 >= (sint16)6552)  ) /* 6552/2^15 = 0,1  with q_new = 1/(2^16) */
            {
                NEngInd_M_Temp = NEngInd_MG_Temp;
            }
            else
            {
                temp_S16 = mul_S16S16_S16(NEngInd_M_Temp, (sint16)10);
                temp_S16_2 = add_S16U16_S16(temp_S16,NEngInd_nMotprae);
                if ( temp_S16_2 < NEngInd_nsollopn )
                {
                    NEngInd_M_Temp = NEngInd_MG_Temp;
                }
                else
                {
                    NEngInd_M_Temp = temp_S16;
                }
            }
            NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
        }
    }
}
#endif
/****************************************************************
process: exit_A_Zustand_4
purpose:
         Function is called
         from 20ms exiting state
input:   void
output:  void
****************************************************************/
#if (SWSVW_ENGNDISPOPTM_SY == FALSE)
static void exit_A_Zustand_4 (void)
{
    Int16   temp_S16;
    Word    temp_U16;

    /* Uebergang aus Zustand 4 */

    if( !GET_NEngInd_stPrae )
    {
    	temp_S16 = div_S32S16_S16((NEngInd_M_Temp>>2),(Word)(NEngInd_M_Temp<<14),NEngInd_dnMotfm);

                                                        /* 1,1 => 18022/2^14,  1,0 = 2^14 und 0.9 = 14746/2^14  */
        if(  ( (NEngInd_dnMotpf > (sint16)-200) && (temp_S16<= (sint16)18022) && (temp_S16 >= (sint16)14746) )
        	                || ( (NEngInd_dnMotpf > (sint16)-200) && (NEngInd_nMotprae == NEngInd_nsollopn)  )
                            || (NEngInd_dnMotpf>0)
           )
        {
			/* NEngInd_n_mPLUSm mit aktuellem NEngInd_M_Temp */
       		temp_U16 = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);  

            if( (temp_U16 <= NEngInd_nsollopn ) && (NEngInd_nMotgef > NEngInd_nsolMINUSnllub) )
            {
            	NEngInd_st = A_ZustandkeinePraediktion3;
                /* Entry Zustand ZP3 */
                NEngInd_nMotprae = NEngInd_nsollopn;
            }
            else
            {
            	NEngInd_st = A_ZustandkeinePraediktion1;
                /* Entry_A_Zustand_ZP1 */
                NEngInd_nMotprae = NEngInd_nMotgef;             /* n_m = n_rg */
            }
        }
	}
    else    /* NEngInd_stPrae == TRUE */
    {
    	NEngInd_st = A_Zustand13;
        /* Actions */
        NEngInd_ii = 2;

        /* NEngInd_facMultiz 0..2 (2^15 = 1), (Byte)FVANSTIEG 0..16 (2^4 = 1) */
        temp_U16 = mul_Rx_U16U16_U16((Word)NEngInd_facEngOptSlope_C,NEngInd_facMultiz,4);
        NEngInd_M_Temp = mul_R15_S16U16_S16((sint)800,temp_U16);     /* 800 = 200 1/min */

        temp_U16 = mul_Rx_U16U16_U16((Word)NEngInd_facEngOptSlope1_C,NEngInd_facMultiz,4);
        NEngInd_GS_Temp = mul_R15_S16U16_S16((sint)400,temp_U16);    /* 400 = 100 1/min */

        /* Entry Zustand 13 */
        NEngInd_nMotprae = add_U16S16_U16(NEngInd_nMotprae, NEngInd_M_Temp);
	}
}
#endif
/****************************************************************
process: Uebergang aus Z_11 oder Z_13
purpose:
         Function is called
         from 20ms exiting state
input:   void
output:  void
****************************************************************/
#if (SWSVW_ENGNDISPOPTM_SY == FALSE)
static void Uebergang_Zustand_11oder13 (void)
{

	if( (NEngInd_dnMotfm >= 0) || (!GET_NEngInd_stvfzg) )
    {
    	if(NEngInd_M_Temp > NEngInd_GS_Temp)
        {
        	/*  0,9 --> 58982/2^16 */
            NEngInd_M_Temp = (sint16)mul_R16_U16U16_U16(NEngInd_M_Temp,(Word)58982);
		}
        else
        {
        	NEngInd_M_Temp = NEngInd_GS_Temp;
        }
	}
    else
    {
        /*  0,25 --> 16384/2^16 */
    	NEngInd_M_Temp = (sint16)mul_R16_U16U16_U16(NEngInd_GS_Temp,(Word)16384);
    }
}
#endif
__PRAGMA_USE__CODE__com__NormalSpeed__END


#else
/* Leervariante */
__PRAGMA_USE__CODE__com__NormalSpeed__START
void    NEngInd_Calc_Proc(void)
{
    /* Neccessary to satisfy the receiver message in comcil */
    NEngInd_nOpt=0;
	NEngInd_stSigNOpt = 3;/* The status message is updated with 3 since signal is invalid */
}
__PRAGMA_USE__CODE__com__NormalSpeed__END

#endif
/* Ende des Variantenschalters für NENGIND */
