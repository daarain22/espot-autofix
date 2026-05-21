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

#define     KONCW_ModId         /* Module Identifier */

/* Include Headerfiles                                                  */
/* ===================                                                  */

#include    PROJECT_H       /* project specific header file             */
                            /*  (defined in MAKE-file)                  */

#include    <koncw.d>       /* DAMOS definitions and declarations:      */
                            /*  - definitions of local RAMs, exported   */
                            /*    RAMs and Application Parameters       */
                            /*  - declarations of imported RAMs and     */
                            /*    Application Parameters                */

/************************************************************************/
/*          check of system constants used in this module               */
/************************************************************************/

#ifndef SY_SGANZ
  #error >>>> 'SY_SGANZ' undefined!
#endif
#ifndef SY_CJ120
  #error >>>> 'SY_CJ120' undefined!
#endif
#ifndef SY_CJ125
  #error >>>> 'SY_CJ125' undefined!
#endif
#ifndef SY_HFM
  #error >>>> 'SY_HFM' undefined!
#endif
#ifndef SY_DSS
  #error >>>> 'SY_DSS' undefined!
#endif
#ifndef SY_DSU
  #error >>>> 'SY_DSU' undefined!
#endif
#ifndef SY_DSVDK
  #error >>>> 'SY_DSVDK' undefined!
#endif
#ifndef SY_BKVP
  #error >>>> 'SY_BKVP' undefined!
#endif
#ifndef SY_LSFV
  #error >>>> 'SY_LSFV' undefined!
#endif
#ifndef SY_ATR
  #error >>>> 'SY_ATR' undefined!
#endif
#ifndef SY_STETLR
  #error >>>> 'SY_STETLR' undefined!
#endif
#ifndef SY_DLSHV
  #error >>>> 'SY_DLSHV' undefined!
#endif
#ifndef SY_GRDWRT
  #error >>>> 'SY_GRDWRT' undefined!
#endif
#ifndef SY_GRDWOF
  #error >>>> 'SY_GRDWOF' undefined!
#endif
#ifndef SY_ZZBANK
  #error >>>> 'SY_ZZBANK' undefined!
#endif
#if (SY_SGANZ > 1)
    #ifndef SY_ZZBANKB
      #error >>>> 'SY_ZZBANKB' undefined!
    #endif
    #if (SY_SGANZ > 2)
        #ifndef SY_ZZBANKC
          #error >>>> 'SY_ZZBANKC' undefined!
        #endif
    #endif
#endif
#ifndef SY_DKATSP
  #error >>>> 'SY_DKATSP' undefined!
#endif
#ifndef SY_LSFNVK
  #error >>>> 'SY_LSFNVK' undefined!
#endif
#ifndef SY_DMDMODE
  #error >>>> 'SY_DMDMODE' undefined!
#endif
#ifndef SY_DKVSSC
  #error >>>> 'SY_DKVSSC' undefined!
#endif
#ifndef SY_PREDRV
  #error >>>> 'SY_PREDRV' undefined!
#endif

#ifndef SY_DCV
  #error >>>> 'SY_DCV' undefined!
#endif

#ifndef SY_NVLD
  #error >>>> 'SY_NVLD' undefined!
#endif
/************************************************************************/
/*                  Module Internal Definitions                         */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                     */
/*
#define     <constant>      <value>
*/

/* Macros Local To This Module                                          */
/* ===========================                                          */

/* Local Module RAM-Definitions (attribute static)                      */
/* ===============================================                      */

/* Definition of variables only local to this module. That is, not to   */
/* be exported to other modules and not relevant for calibration.       */


/* Local Prototypes (attribute static)                                  */
/* ===================================                                  */

/* Declarations (Prototypes) of functions, only used in this module     */


/************************************************************************/
/*                  Global Definitions                                  */
/************************************************************************/

/* Exported RAM-Definitions                                             */
/* ========================                                             */

/* Definition of variables to be exported to other modules but not      */
/* relevant for application                                             */
/*
<data type>     <name>;
*/

/* Imported RAM-Definitions                                             */
/* ========================                                             */

/* Declaration of variables to be imported from other modules but not   */
/* relevant for application                                             */
/*
extern <data type>      <name>;
*/

/* Local Prototypes (attribute static)                                  */
/* ===================================                                  */

/* Declarations (Prototypes) of functions, only used in this module     */
static void get_cw_sy_flags (void);
static void calc_sgid (void);

/*{static_function_prototype...}*/


/************************************************************************/
/*                  Process Definitions                                 */
/************************************************************************/
void koncw_ini (void);
void koncw_100ms (void);
void koncw_1000ms (void);

/********************************************************************/
/* koncw_ini                                                        */
/********************************************************************/
#define START_SECTION_Task_rini
#include "pragma.h"
void koncw_ini (void)
{
  calc_sgid();
  get_cw_sy_flags();
}
#define STOP_SECTION_Task_rini
#include "pragma.h"

/********************************************************************/
/* koncw_100ms                                                      */
/********************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
void koncw_100ms (void)
{
  /******************************************************************/
  /**   engine speed thresholds                                     */
  /******************************************************************/
  PUT_B_nswo1(nmot > KW_NSWO1);
  PUT_B_nswo1_msg (nmot > KW_NSWO1);
  PUT_B_nswo2 (nmot > KW_NSWO2);

}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"

/****************************************************************
process: koncw_1000ms
purpose: cyclic refresh of all code words
****************************************************************/

#define START_SECTION_Task_r1000ms
#include "pragma.h"
void koncw_1000ms(void)
{
    calc_sgid();
    get_cw_sy_flags();
}
#define STOP_SECTION_Task_r1000ms
#include "pragma.h"

/****************************************************************
process: get_cw_flags, called in ini and 1000ms process
purpose: Set all code words to its proper values
****************************************************************/

#define START_SECTION_Task_r1000ms
#include "pragma.h"
static void get_cw_sy_flags (void)
{

  /******************************************************************/
  /**   CWKONFZ1    Config. Vehicle                                 */
  /******************************************************************/
  PUT_B_autget  ( GETBIT_B(KW_CWKONFZ1,0) );
  PUT_B_mt      ( GETBIT_B(KW_CWKONFZ1,1) );
  PUT_B_cvt     ( GETBIT_B(KW_CWKONFZ1,2) );
  PUT_B_asm     ( GETBIT_B(KW_CWKONFZ1,3) );
  PUT_B_dkg     ( GETBIT_B(KW_CWKONFZ1,4) );
  PUT_B_niveau  ( GETBIT_B(KW_CWKONFZ1,5) );
  PUT_B_asrfz   ( GETBIT_B(KW_CWKONFZ1,6) );
  PUT_B_4wd     ( GETBIT_B(KW_CWKONFZ1,7) );

  /******************************************************************/
  /**   CWTF        Config. Temperature Sensors                     */
  /******************************************************************/
  PUT_B_tfu     ( GETBIT_B(KW_CWTF,0) );

  /******************************************************************/
  /**   CWUHR       Config. Clock                                   */
  /******************************************************************/
  PUT_B_uhrrmin ( GETBIT_B(KW_CWUHR,0) );
  PUT_B_uhrrsec ( GETBIT_B(KW_CWUHR,1) );
  PUT_B_abstnl  ( GETBIT_B(KW_CWUHR,2) );

  /******************************************************************/
  /**   CWKONLS Config. LambdaSensors                               */
  /******************************************************************/
  PUT_B_lsv     ( GETBIT_B(KW_CWKONLS,0) );
  PUT_B_lsh     ( GETBIT_B(KW_CWKONLS,1) );
  PUT_B_lsf     ( GETBIT_B(KW_CWKONLS,2) );
//PUT_B_xxx     ( GETBIT_B(KW_CWKONLS,3) );
  PUT_B_lsv2    ( GETBIT_B(KW_CWKONLS,4) );
  PUT_B_lsh2    ( GETBIT_B(KW_CWKONLS,5) );
  PUT_B_lsf2    ( GETBIT_B(KW_CWKONLS,6) );
//PUT_B_xxx     ( GETBIT_B(KW_CWKONLS,7) );

  /******************************************************************/
  /**   CWKONABG    Config. Emission Handling                       */
  /******************************************************************/
  PUT_B_katfz   ( GETBIT_B(KW_CWKONABG,0) );
  PUT_B_kath    ( GETBIT_B(KW_CWKONABG,1) );
  PUT_B_slsfz   ( GETBIT_B(KW_CWKONABG,2) );

  /******************************************************************/
  /**   CWKLIMA     Config. AirCondition                            */
  /******************************************************************/
  PUT_B_klima   ( GETBIT_B(KW_CWKLIMA,0) );

  /******************************************************************/
  /**   CWOBD       Config. OBD                                     */
  /******************************************************************/
  cw_obd = KW_CWOBD;

  /******************************************************************/
  /**   CWERFIL                                                     */
  /******************************************************************/
  cw_erfil = KW_CWERFIL;

  /******************************************************************/
  /**   CWDKATNO                                                    */
  /******************************************************************/
  PUT_B_cdkatno     ( GETBIT_B(KW_CWDKATNO,0) );

  /******************************************************************/
  /**   CWLSHA                                                      */
  /******************************************************************/
  PUT_B_cwlshsch    ( GETBIT_B(KW_CWLSHA,0) );
  PUT_B_cwlshdyn    ( GETBIT_B(KW_CWLSHA,1) );
  PUT_B_cwsnosch    ( GETBIT_B(KW_CWLSHA,2) );
  PUT_B_cwsnodyn    ( GETBIT_B(KW_CWLSHA,3) );
  PUT_B_cwlshvl     ( GETBIT_B(KW_CWLSHA,4) );
  PUT_B_cwsnslow    ( GETBIT_B(KW_CWLSHA,5) );
  PUT_B_cwslow      ( GETBIT_B(KW_CWLSHA,6) );

  /******************************************************************/
  /**   CWLSFA calc. of LSFA-bits                                     */
  /******************************************************************/
  PUT_B_cwlsfsch    ( GETBIT_B(KW_CWLSFA,0) );
  PUT_B_cwlsfdyn    ( GETBIT_B(KW_CWLSFA,1) );
  PUT_B_cwsfnsch    ( GETBIT_B(KW_CWLSFA,2) );
  PUT_B_cwsfndyn    ( GETBIT_B(KW_CWLSFA,3) );
  PUT_B_cwlsfvl     ( GETBIT_B(KW_CWLSFA,4) );
  PUT_B_cwlsfoff    ( GETBIT_B(KW_CWLSFA,5) );

  /******************************************************************/
  /**   SY_EGFE conditions, now seperate system constants                                           */
  /******************************************************************/

  PUT_B_hfmv    ( SY_HFM ); /* Bit(0) SY_EFGE, system include HFM */
  PUT_B_dssv    ( SY_DSS ); /* Bit(1) SY_EFGE, system with pressure sensor as main signal in intake pipe ('Hauptlast') */
  PUT_B_dslvh   ( SY_DSVDK );   /* Bit(2) SY_EFGE, system with pressure sensor in intake pipe */
  PUT_B_dsuv    ( SY_DSU ); /* Bit(3) SY_EFGE, system with pressure sensor */

  /******************************************************************/
  /**   CWMDAPP     Calibration without torque functions            */
  /******************************************************************/
  PUT_B_zwappl  ( GETBIT_W(KW_CWMDAPP,0) );
  PUT_B_fpwdkap ( GETBIT_W(KW_CWMDAPP,1) );
  PUT_B_wdksap  ( GETBIT_W(KW_CWMDAPP,2) );
    /*PUT_B_xx  ( GETBIT_W(KW_CWMDAPP,3) ); use see below, B_ldsapp */
  PUT_B_ldsafw  ( GETBIT_W(KW_CWMDAPP,4) );
  PUT_B_plsolap ( GETBIT_W(KW_CWMDAPP,5) );
  PUT_B_hldstfw ( GETBIT_W(KW_CWMDAPP,6) );
  PUT_B_tvfwldst( GETBIT_W(KW_CWMDAPP,7) );
  PUT_B_tvkfldst( GETBIT_W(KW_CWMDAPP,8) );

  /******************************************************************/
  /**   B_ldsapp    LDR controlled by KFLDRAPP                      */
  /******************************************************************/
  PUT_B_ldsapp  (GET_B_zwappl || GET_B_fpwdkap || GET_B_wdksap || ( GETBIT_W(KW_CWMDAPP,3)) );

  /******************************************************************/
  /**   CWBDE1  Config. for BDE                                     */
  /******************************************************************/
  cwbdebits_w = KW_CWBDE1;   /* Bit(0):
                                Bit(1):
                                Bit(2): B_rkapp
                                Bit(3): B_rlsschap
                                Bit(4): B_wdkschap
                                Bit(5): B_wdkhomap
                                Bit(6): B_zwschap
                                Bit(7): B_psmxrkap
                                Bit(8): B_esbkhap
                                Bit(9): B_esbsap
                                Bit(10): B_esbhap
                                Bit(11): B_prsolap
                                Bit(12): B_dsvap
                                Bit(13): B_lamhap
                                Bit(14): B_esesap
                                Bit(15):
                              */
  /******************************************************************/
  /**   CWBDEMD Config. for BDE                                     */
  /******************************************************************/
  PUT_B_fgzwhmmc    ( GETBIT_W(KW_CWBDEMD,0) );
  PUT_B_hmmlb       ( GETBIT_W(KW_CWBDEMD,1) );
  PUT_B_fglahmm     ( GETBIT_W(KW_CWBDEMD,2) );
  PUT_B_mdvur       ( GETBIT_W(KW_CWBDEMD,3) );
  PUT_B_hspmd       ( GETBIT_W(KW_CWBDEMD,4) );

  /******************************************************************/
  /**   CWFRST  Config. for Fuel System Diagnosis                   */
  /******************************************************************/
  PUT_B_cdfrst      ( GETBIT_B(KW_CWFRST,0) );

  /******************************************************************/
  /**   CWADRES Config. for deleting adaption values                */
  /******************************************************************/
  PUT_B_adrsta      ( GETBIT_B(KW_CWADRES,0) );
  PUT_B_adrldra     ( GETBIT_B(KW_CWADRES,1) );
  PUT_B_adrkra      ( GETBIT_B(KW_CWADRES,2) );
  PUT_B_adrlra      ( GETBIT_B(KW_CWADRES,3) );
  PUT_B_adrmdver    ( GETBIT_B(KW_CWADRES,4) );
  PUT_B_adrmsdk     ( GETBIT_B(KW_CWADRES,5) );

  /******************************************************************/
  /**   CWAGR calc. of EGR-bits                                     */
  /******************************************************************/
  PUT_B_cwagrh      ( GETBIT_B(KW_CWAGR,0) );
  PUT_B_cwagrs      ( GETBIT_B(KW_CWAGR,1) );
  PUT_B_cwagrlsr    ( GETBIT_B(KW_CWAGR,2) );
  PUT_B_cwagrap     ( GETBIT_B(KW_CWAGR,4) );
  PUT_B_cwagrhap    ( GETBIT_B(KW_CWAGR,5) );

  /******************************************************************/
  /**   CWRR                                                        */
  /******************************************************************/
  PUT_B_rrisolap    ( GETBIT_B(KW_CWRR,0) );
  PUT_B_rriesap     ( GETBIT_B(KW_CWRR,1) );

  /******************************************************************/
  /**   CDDYLSF                                                     */
  /******************************************************************/
  PUT_B_cddylsf     ( GETBIT_B(KW_CDDYLSF,0) );

  /******************************************************************/
  /**   CWGRABH Config. for GRA control lever                       */
  /******************************************************************/
  PUT_B_gracan      ( GETBIT_B(KW_CWGRABH,0) );
  PUT_B_gra6p       ( GETBIT_B(KW_CWGRABH,1) );

  /******************************************************************/
  /**   CWSCTMDE    Config. for switch off scan tool modes/servieces*/
  /******************************************************************/
  PUT_B_mde8e       ( GETBIT_B(KW_CWSCTMDE,0) );
  PUT_B_mde9e       ( GETBIT_B(KW_CWSCTMDE,1) );

  /******************************************************************/
  /**   CWKMMILSCT  Config. for switch off km display of scan tool  */
  /******************************************************************/
  PUT_B_kmmilsct        ( GETBIT_B(KW_CWKMMILSCT,0) );

  /******************************************************************/
  /**   CDLSHV      Config. for switched lambda sond after catalyst */
  /******************************************************************/
#if (SY_DLSHV == 1)
        PUT_B_cdlshv(GETBIT_B(KW_CDLSHV,0));
#endif

#if (SY_STETLR == 1)
  /******************************************************************/
  /**   CDLSVV      Config. for switch ???                          */
  /******************************************************************/
  PUT_B_cdlsvv          ( GETBIT_B(KW_CDLSVV,0));
#endif

  /******************************************************************/
  /**   WESBM                                                       */
  /******************************************************************/
  wessbm = KW_WESBM;

  /******************************************************************/
  /**   CDDMTL      Config. for switch ???                          */
  /******************************************************************/
  PUT_B_cddmtl          ( GETBIT_B(KW_CDDMTL,0));

  /******************************************************************/
  /**   CWNSABG     Config. for switch ???                          */
  /******************************************************************/
  PUT_B_ndsav           ( GETBIT_B(KW_CWNSABG,0));

  /******************************************************************/
  /**   CDATVV   Config. for diagnosis exhaust temperatur sensor VK */
  /******************************************************************/
  PUT_B_cdatvv          ( GETBIT_B(KW_CDATVV,0));

    /******************************************************************/
  /**   CWZGST      Codewort für Zylindergleichstellung             */
  /******************************************************************/
    PUT_B_cwzgst        ( GETBIT_B(KW_CWZGST,0) );

  /******************************************************************/
  /**   CDEONV      Codewort für EONV                               */
  /******************************************************************/
    PUT_B_cdeonv        ( GETBIT_B(KW_CDEONV,0) );

  /******************************************************************/
  /******************************************************************/
  /**   CDDTESK     Codewort für DTESK                              */
  /******************************************************************/
    PUT_B_cddtesk       ( GETBIT_B(KW_CDDTESK,0) );

  /******************************************************************/
  /******************************************************************/
  /**   CDDTKA      Codewort für DTKA                               */
  /******************************************************************/
    PUT_B_cdtka     ( GETBIT_B(KW_CDDTKA,0) );

  /******************************************************************/
  /******************************************************************/
  /**   CDNOLSU     Codewort für NOLSU                              */
  /******************************************************************/
    PUT_B_cdnolsu   ( GETBIT_B(KW_CDNOLSU,0) );

  /******************************************************************/
  /*    EUROSWITCHES  ---> external ram                             */
  /******************************************************************/
  /******************************************************************/

  PUT_B_cdmd    ( GETBIT_B(KW_CDMD,0) );    /* bits of cd_bits1 */
  PUT_B_cdswe   ( GETBIT_B(KW_CDSWE,0) );

  PUT_B_cdlsv   ( GETBIT_B(KW_CDLSV,0) );
  PUT_B_cdlsh   ( GETBIT_B(KW_CDLSH,0) );
  PUT_B_cdhsv   ( GETBIT_B(KW_CDHSV,0) );

  PUT_B_cdlsvst ( GETBIT_B(KW_CDLSVST,0) );

  PUT_B_cdlash  ( GETBIT_B(KW_CDLASH,0) );  /* bits of cd_bits2 */
  PUT_B_cdlatv  ( GETBIT_B(KW_CDLATV,0) );
  PUT_B_cdlatp  ( GETBIT_B(KW_CDLATP,0) );

  PUT_B_cdhsvsa ( GETBIT_B(KW_CDHSVSA,0) );
  PUT_B_cdkvs   ( GETBIT_B(KW_CDKVS,0) );
  PUT_B_cdkvs_msg   ( GETBIT_B(KW_CDKVS,0) );
  PUT_B_cddsbkv ( GETBIT_B(KW_CDDSBKV,0) );

  PUT_B_cdlasf  ( GETBIT_B(KW_CDLASF ,0) );

#if ( SY_BKVP > 0)
  PUT_B_cdbkvp  ( GETBIT_B(KW_CDBKVP ,0) );
#endif

#if ( SY_LSFV == 1)
  PUT_B_cdlsfv  ( GETBIT_B(KW_CDLSFV ,0) );
#endif

#if (SY_NVLD > 0)
  PUT_B_cnvldfc ( GETBIT_B(KW_CDNVLDFC,0) );
#endif
  PUT_B_cddst   ( GETBIT_B(KW_CDDST,0) );   /* bits of cd_bits3 */
  PUT_B_cdtes_msg   ( GETBIT_B(KW_CDTES,0) );
  PUT_B_cdldp   ( GETBIT_B(KW_CDLDP,0) );
  PUT_B_cdagr   ( GETBIT_B(KW_CDAGR,0) );
  PUT_B_cdsls   ( GETBIT_B(KW_CDSLS,0) );
  PUT_B_cdslse  ( GETBIT_B(KW_CDSLSE,0) );
  PUT_B_cdatvh  ( GETBIT_B(KW_CDATVH,0) );

  PUT_B_cdhsh   ( GETBIT_B(KW_CDHSH,0) );   /* bits of cd_bits4 */
  PUT_B_cdkat   ( GETBIT_B(KW_CDKAT,0) );
  PUT_B_cdnws   ( GETBIT_B(KW_CDNWS,0) );
  PUT_B_cdenws  ( GETBIT_B(KW_CDNWS,1) );
  PUT_B_cdanws  ( GETBIT_B(KW_CDNWS,2) );

  PUT_B_cdatnv  ( GETBIT_B(KW_CDATNV,0) );
  PUT_B_cdvkt   ( GETBIT_B(KW_CDVKT,0) );
  PUT_B_cdagrv  ( GETBIT_B(KW_CDAGRV,0) );

  PUT_B_cdllr   ( GETBIT_B(KW_CDLLR,0) ); /* bit0 of cd_bits5 */
  PUT_B_cdllrkh ( GETBIT_B(KW_CDLLR,1) );

  PUT_B_cdlbk   ( GETBIT_B(KW_CDLBK,0) ); /* bit1 of cd_bits5 */
  PUT_B_cdlbko  ( GETBIT_B(KW_CDLBK,1) ); /* bit2 of cd_bits5 */
  PUT_B_cdlbkp  ( GETBIT_B(KW_CDLBK,2) ); /* bit3 of cd_bits5 */
  PUT_B_cdlbkf  ( GETBIT_B(KW_CDLBK,3) );

  PUT_B_cdtankl ( GETBIT_B(KW_CDTANKL,0) );

  PUT_B_cdagrl  ( GETBIT_B(KW_CDAGRL,0) );
  PUT_B_cdagrs  ( GETBIT_B(KW_CDAGRS,0) );
  PUT_B_cdhshe  ( GETBIT_B(KW_CDHSHE,0) );
  PUT_B_cdagre  ( GETBIT_B(KW_CDAGRE,0) );

  PUT_B_cdhnohk  ( GETBIT_B(KW_CDHNOHK,0) );    /* bits of cd_bits6 */
  PUT_B_cdhnohke ( GETBIT_B(KW_CDHNOHKE,0) );
  PUT_B_cdnohk   ( GETBIT_B(KW_CDNOHK,0) );

  PUT_B_cdskno   ( GETBIT_B(KW_CDSKNO,0) );
  PUT_B_cdedss   ( GETBIT_B(KW_CDEDSS,0) );
  PUT_B_cdehfm   ( GETBIT_B(KW_CDEHFM,0) );

#if ( SY_ATR > 0 )
  PUT_B_cdats    ( GETBIT_B(KW_CDATS,0) );
  PUT_B_cdatr    ( GETBIT_B(KW_CDATR,0) );
#endif

  PUT_B_cdkatsp  ( GETBIT_B(KW_CDKATSP,0) );    /* bits of cd_bits7 */
  PUT_B_cdkatspt ( GETBIT_B(KW_CDKATSP,1) );
  PUT_B_cdkatspf ( GETBIT_B(KW_CDKATSP,2) );

  PUT_B_cdgts    ( GETBIT_B(KW_CDGGGTS,0) );
#if (SY_DCV > 0)
  PUT_B_cddcv    ( GETBIT_B(KW_CDDCV,0) );
#endif

#if ((SY_CJ120 > 0) || (SY_CJ125 > 0) || (CJ135_SC > 0))
PUT_B_cdhrlsu  ( GETBIT_B(KW_CDHRLSU,0));
#endif

#if ((SY_CJ120 > 0) || (SY_CJ125 > 0))
    PUT_B_cdhrlsue ( GETBIT_B(KW_CDHRLSUE,0));
#endif
  PUT_B_cdnohkp  ( GETBIT_B(KW_CDNOHKP,0));
  PUT_B_cdaav    ( GETBIT_B(KW_CDAAV,0));

  PUT_B_cdlsf    ( GETBIT_B(KW_CDLSF,0) );    /* bits of cd_bits8 */
  PUT_B_cdhsf    ( GETBIT_B(KW_CDHSF,0) );
  PUT_B_cdhsfe   ( GETBIT_B(KW_CDHSFE,0) );
  PUT_B_cdsalsu  ( GETBIT_B(KW_CDSALSU,0) );

  PUT_B_cddylsu  ( GETBIT_B(KW_CDDYLSU,0) );    /* bits of cd_bits9 */
  PUT_B_cdhelsu  ( GETBIT_B(KW_CDHELSU,0) );
  PUT_B_cdpllsu  ( GETBIT_B(KW_CDPLLSU,0) );
  PUT_B_cdulsu   ( GETBIT_B(KW_CDULSU,0) );
  PUT_B_cdiclsu  ( GETBIT_B(KW_CDICLSU,0) );
  PUT_B_cdftdla  ( GETBIT_B(KW_CDFTDLA,0) );

  PUT_B_cdegfe   ( GETBIT_B(KW_CDEGFE,0) );

  PUT_B_canfgr   ( GETBIT_B(KW_CWKONFGR,0) );
  PUT_B_ainfgr   ( GETBIT_B(KW_CWKONFGR,1) );
  PUT_B_dinfgr   ( GETBIT_B(KW_CWKONFGR,2) );
  PUT_B_varfgr   ( GETBIT_B(KW_CWKONFGR,7) );

 /******************************************************************/
  /**                        CWWAKSH                */
  /******************************************************************/
  #if (SY_PREDRV == 0)
       if (KW_CWWAKSH ==0)
       {
          SET_B_waksh;
		  SET_B_waksh_msg;
       }
 #endif

  /******************************************************************/
  /**   CWFRST  Config. for Fuel System Diagnosis                   */
  /******************************************************************/
  PUT_B_brport      ( GETBIT_B(KW_CWBRCFG,0) );
  PUT_B_etsport     ( GETBIT_B(KW_CWBRCFG,1) );

  /******************************************************************/
  /**   CDDIONSG     Diagnosis ION-sense                            */
  /******************************************************************/

#if (SY_DMDMODE == 2)
  PUT_B_cdionsg     (GETBIT_B(KW_CDDIONSG,0));
#endif
  /******************************************************************/
  /**   CDDSPLAUS    Diagnosis pressure-sensor                      */
  /******************************************************************/
#if ((SY_DSS > 0) && (SY_DSU > 0) && (SY_DSVDK > 0) && (SY_SGANZ > 1))
  PUT_B_cddspl      (GETBIT_B(KW_CDDSPLAUS,0));
#endif

  /******************************************************************/
  /**   CDKATF      Codewort für DKATSPFK                           */
  /******************************************************************/
#if ((SY_DKATSP == 1) && (SY_LSFNVK == 1))
  PUT_B_cdkatf      ( GETBIT_B(KW_CDKATF,0) );
#endif

  /******************************************************************/
  /**   CDKVSSC     Codewort für for Fuel System Diagnosis          */
  /******************************************************************/
#if (SY_DKVSSC != 0)
  PUT_B_cdkvssc     ( GETBIT_B(KW_CDKVSSC,0) );
#endif

  /******************************************************************/
  /**   CDKVSCMB     Codewort für for Fuel System Diagnosis         */
  /******************************************************************/
  PUT_B_cdkvscmb        ( GETBIT_B(KW_CDKVSCMB,0) );

  /******************************************************************/
  /**   CDLSVE                                                      */
  /******************************************************************/
  PUT_B_cdlsve          ( GETBIT_B(KW_CDLSVE,0) );

  /******************************************************************/
  /**   CDALLR                                                      */
  /******************************************************************/
  PUT_B_png             ( GETBIT_B(KW_CDALLR,0) );

/******************************************************************/
  /**   CDRHLSH                                                         */
  /******************************************************************/
  PUT_B_cdrhsh          ( GETBIT_B(KW_CDRHLSH,0) );

  /******************************************************************/
  /**   CDDYLSH                                                     */
  /******************************************************************/
  PUT_B_cddylsh         ( GETBIT_B(KW_CDDYLSH,0) );

  /******************************************************************/
  /**   CDDPL                                                       */
  /******************************************************************/
  PUT_B_cddpl           ( GETBIT_B(KW_CDDPL,0) );

  /******************************************************************/
  /**   CDTABKOM                                                    */
  /******************************************************************/
  PUT_B_cdtabkom        ( GETBIT_B(KW_CDTABKOM,0) );

  /******************************************************************/
  /**   CDMKATS                                                     */
  /******************************************************************/
  PUT_B_cdmkats         ( GETBIT_B(CDMKATS,0) );



  PUT_B_cdfstr    (GETBIT_B(CDFSTR, 0));
  PUT_B_cdfst     (GETBIT_B(CDEFST, 0));
  PUT_B_fgkfhst   (GETBIT_B(CDFGKFHST, 0));
  PUT_B_cdlshv    ( GETBIT_B(KW_CDLSHV,0) );
  PUT_B_cdylsdth (GETBIT (CDYLSDTH, 0));
  PUT_B_cdylstrh (GETBIT (CDYLSTRH, 0));
  PUT_HEGOD_bCDLim (GETBIT (CDDYLIM, 0));
  PUT_KONCW_bBKVHBV (GETBIT (CDBKVHBV, 0));
  
  /* start of update with swadp inits to v210*/
  
  PUT_B_autget_msg ( GETBIT_B(KW_CWKONFZ1,0) );
  PUT_B_cdbkvp_msg ( GETBIT_B(KW_CDBKVP ,0) );
  PUT_B_cddsbkv_msg ( GETBIT_B(KW_CDDSBKV,0) );
  PUT_B_cdehfm_msg ( GETBIT_B(KW_CDEHFM,0) );
  PUT_B_cdhsh_msg ( GETBIT_B(KW_CDHSH,0) );
  PUT_B_cdllr_msg ( GETBIT_B(KW_CDLLR,0) );
  PUT_B_cdllrkh_msg ( GETBIT_B(KW_CDLLR,1) );
  PUT_B_cdlsh_msg ( GETBIT_B(KW_CDLLR,1) );
  PUT_B_cdmd_msg ( GETBIT_B(KW_CDMD,0) );
  PUT_B_cdpllsu_msg( GETBIT_B(KW_CDPLLSU,0) );
  PUT_B_cdulsu_msg ( GETBIT_B(KW_CDULSU,0) );
  PUT_B_cvt_msg ( GETBIT_B(KW_CWKONFZ1,2) );
  PUT_B_zwappl_msg ( GETBIT_W(KW_CWMDAPP,0) );
  PUT_B_cdtankl_msg ( GETBIT_B(KW_CDTANKL,0) );
  
  /* end of update with swadp inits to v210*/

}
#define STOP_SECTION_Task_r1000ms
#include "pragma.h"

/****************************************************************
process: calc_sgid, called in ini- and 1000ms process
purpose: calculate ecu identification
****************************************************************/

#define START_SECTION_Task_r1000ms
#include "pragma.h"

static void calc_sgid (void)
{
#if (SY_SGANZ > 1)                  /* Mehrsteuergerätekonzept */
  if (sgid == 1)                    /* sgid == 1 => Slave1 */
  {
    zzbank    = SY_ZZBANKB;
	zzbank_msg   = SY_ZZBANKB;
  }
  else
  {
    #if (SY_SGANZ > 2)
    if (sgid == 2)                  /* sgid == 2 => Slave2 */
    {
      zzbank    = SY_ZZBANKC;
	  zzbank_msg    = SY_ZZBANKC;
    }
    else
    {
    #endif
#endif
      zzbank    = SY_ZZBANK; 
       /* or default (1-SG-Konzept) */
	   zzbank_msg    = SY_ZZBANK;
    #if (SY_SGANZ > 2)
    }
    #endif
#if (SY_SGANZ > 1)                  /* Mehrsteuergerätekonzept */
  }
#endif

  grundwert = SY_GRDWRT;
  grdwof = SY_GRDWOF;

}
#define STOP_SECTION_Task_r1000ms
#include "pragma.h"
