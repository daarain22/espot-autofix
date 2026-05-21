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
 *    Administrative Information (automatically filled in by [N]estor)   *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Repository:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $generated_:$
 *************************************************************************
 *
 * $FDEF______:%DMDMIL 200.100$
 *
 *************************************************************************
 * Points to be taken into consideration when/if the C-module is modified:
 *
 * $LinkTo____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
#define     DMDMIL_ModId                    /* module identifier        */

/* Include Headerfiles                                                  */
/* ===================                                                  */
#include    PROJECT_H       /* project specific header file             */
                            /*  (defined in MAKE-file)                  */
#include    "dsm.h"
#include    "misfdet.h"
#include    "syc.h"
#include    "epm.h"
#include    <dmdmil.d>      /* DAMOS definitions and declarations:      */
                            /*  - definitions of local RAMs, exported   */
                            /*    RAMs and Application Parameters       */
                            /*  - declarations of imported RAMs and     */
                            /*    Application Parameters                */
#include "MILLmp_VD.H"

/*              check of system constants used in this module           */

#ifndef AVSVLEX_SY
  #error >>>> 'AVSVLEX_SY' undefined!
#endif

#ifndef AVSVLIN_SY
  #error >>>> 'AVSVLIN_SY' undefined!
#endif

#ifndef DIBOX_SY
  #error >>>> 'DIBOX_SY' undefined!
#endif

#if (NUMCYLCAL_SY == 0)
    #ifndef EXHBNKNUM_SY
      #error >>>> 'EXHBNKNUM_SY' undefined!
    #endif
    #if (EXHBNKNUM_SY < 1)
        #error >>>> 'no support for 0 exhaust banks!'
    #elif (EXHBNKNUM_SY > 2)
        #error >>>> 'no support for more than 2 exhaust banks for 1 ECU !'
    #endif
#endif

#ifndef FFVE100_SC
  #error >>>> 'FFVE100_SC' undefined!
#endif

#ifndef IGNARCDURMONI_SY
  #error >>>> 'IGNARCDURMONI_SY' undefined!
#endif

#ifndef MISFDET_CYLSELVDI_SC
  #error >>>> 'MISFDET_CYLSELVDI_SC' undefined!
#elif (MISFDET_CYLSELVDI_SC > 0) && (SY_DMDZAG == 1)
  #error >>>> cylinder selective deactivation only supported if DMDZAG interface is implemented in injection device driver
#endif

#ifndef NUMCYLCAL_SY
    #error >>>> 'NUMCYLCAL_SY' undefined
#elif ((NUMCYLCAL_SY == 1) && (MISFDET_CYLSELVDI_SC == 0))
    #error set 'MISFDET_CYLSELVDI_SC' to 1 to support calibrateable number of cylinders
#endif

#ifndef SY_ABMZND
  #error >>>> 'SY_ABMZND' undefined!
#endif

#ifndef SY_BDE
  #error >>>> 'SY_BDE' undefined!
#endif

#ifndef SY_CK240
  #error >>>> 'SY_CK240' undefined!
#endif

#ifndef SY_CK200
  #error >>>> 'SY_CK200' undefined!
#endif

#ifndef SY_DMDCYLID
  #error >>>> 'SY_DMDCYLID' undefined!
#endif

#if ((SY_DMDCYLID > 0) && (SY_NG > 1))
  #error >>>> cylinder identification by active testing not for CNG!
#endif

#if ((SY_DMDCYLID > 0) && ((SY_HMB > 0) || (SY_HMBMBA > 0)) && (MISFDET_CYLSELVDI_SC == 0))
  #error >>>> cylinder identification by active testing not for HMB and HMBMBA with not stopping cylinder individually misfire counters in case of injection cut-off!
#endif

#ifndef SY_DMDFCER
  #error >>>> 'SY_DMDFCER' undefined!
#endif

#ifndef SY_DMDHSC
  #error >>>> 'SY_DMDHSC' undefined!
#elif (SY_DMDHSC == 1)
  #error >>>> 'SY_DMDHSC = 1 no longer supported'
#endif

#ifndef SY_DMDTAL
  #error >>>> 'SY_DMDTAL' undefined!
#endif

#ifndef SY_DMDZAG
  #error >>>> 'SY_DMDZAG' undefined!
#endif

#ifndef SY_FFV
  #error >>>> 'SY_FFV' undefined!
#endif

#ifndef SY_HMB
  #error >>>> 'SY_HMB' undefined!
#endif

#ifndef SY_HOS
  #error >>>> 'SY_HOS' undefined!
#endif

#ifndef SY_HSP
  #error >>>> 'SY_HSP' undefined!
#endif

#ifndef SY_KRZMF
  #error >>>> 'SY_KRZMF' undefined!
#endif

#ifdef SY_MDMXEXC
    #if (SY_MDMXEXC == 0)
        #error >>>> 'SY_MDMXEXC no longer used -  For compatibilty reasons with other functions set SY_MDMXEXC = 1'
    #endif
#endif

#ifndef SY_NG
  #error >>>> 'SY_NG' undefined!
#elif ( (SY_NG > 1) && (SY_DMDHSC > 2) )
  #error >>>> no support for '(SY_NG > 1) && (SY_DMDHSC > 2)'
#elif ( (SY_NG > 1) && (SY_DMDCYLID > 0) )
  #error >>>> 'DMDCYLID functionality not implemented for (SY_NG > 1)'
#elif ( (SY_NG > 1) && (SY_HMB > 0) )
  #error >>>> no support for '(SY_NG > 1) && (SY_HMB > 0)'
#elif ( (SY_NG > 1) && (ECUNUM_SY > 1) )
  #error >>>> no support for '(SY_NG > 1) && (ECUNUM_SY > 1)'                /* azycntb, flgtiab,... */
#endif

#ifndef SY_SCH
  #error >>>> 'SY_SCH' undefined!
#endif

#ifndef ECUNUM_SY
  #error >>>> 'ECUNUM_SY' undefined (default=1)
#elif (ECUNUM_SY == 0)
  #error >>>> 'ECUNUM_SY' has to be greater than 0!
#elif (ECUNUM_SY > 2)
  #error >>>> no support for 'ECUNUM_SY > 2'
#endif

#if (NUMCYLCAL_SY == 0)

    #if (NUMCYLMAX_SY > 8)
        #error >>>> no support for more than 8 cylinders per 1 ECU!  /* flgtiab,.. */
    #endif

    #ifndef SY_ZZBANK
      #error >>>> 'SY_ZZBANK' undefined!
    #endif
    #if (SY_ZZBANK != 0)
        #ifndef SY_ZZYLB1
          #error >>>> 'SY_ZZYLB1' undefined!
        #endif
        #ifndef SY_ZZYLB2
          #error >>>> 'SY_ZZYLB2' undefined!
        #endif
    #endif

    #if (ECUNUM_SY > 1)
        #ifndef SY_ZZSG
          #error >>>> 'SY_ZZSG' undefined!
        #endif
        #ifndef SY_ZZBANKB
          #error >>>> 'SY_ZZBANKB' undefined!
        #endif
    #endif

    #if (SY_ZZBANK != 0)
        #if (SY_HMB == 1)
            #if ( ( SY_ZYLZG % 4 )  != 0 )
                #error '>>>> No asymmetric HMB-constellation supported !'
            #endif
        #endif
    #endif
#endif

#if (SY_HMB > 0)
    #ifndef SY_ZZHMB
        #error >>>> 'SY_ZZHMB' undefined!
    #endif
#endif



#ifndef XDI_SC
  #error >>>> 'XDI_SC' undefined!
#endif

/* Define-Constants                                                     */
#define     IVKATMX         ((200u*MISFDET_NUMCYLENG_SC)/2u)    /* no of ignitions for kat iv */
#define     IVABGMX         ((1000u*MISFDET_NUMCYLENG_SC)/2u)   /* no of ignitions for abg iv  */
#define     IVARVMX         ((60u*MISFDET_NUMCYLENG_SC)/2u)     /* no of ignitions for arv iv */
#define     NMOT_375        1500u   /* 1500dez = 375 rpm; q=0.25 rpm */
#define     RL_20           51u     /* 51dez = 20 %; q=0.390625 % */
#define     NO_OF_EXHAUST_IV 4u

#define BITPOS_CAT      0u
#define BITPOS_EXH      1u
#define BITPOS_EXHSTR   2u
#define BITPOS_HEAL     3u


#if (SY_NG > 1)
    #define _DFC_MD_actMode_   (GET_B_gasts ? DFC_MDG : DFC_MDBZ)
    #define _DFC_MDCyl_actMode_   (GET_B_gasts ? DFC_MDGCyl : DFC_MDBZCyl)
#else
    #define _DFC_MD_actMode_   (DFC_MD)
    #define _DFC_MDCyl_actMode_   (DFC_MDCyl)
#endif

#if (SY_BDE == 0)
    #if (MISFDET_NUMCYLMAX_SC <= 8)
        #define _FLGEVOK_   flgevok
    #else
        #define _FLGEVOK_   flgevok_w
    #endif
#endif

#if (MISFDET_NUMCYLMAX_SC <= 8)
    #define _GETBIT    GETBIT_B
#else
    #define _GETBIT    GETBIT_W
#endif

    /* ----------------------   100_obd_kat_stat   ------------------------ */
#if (NUMCYLCAL_SY == 0)
    #define _SY_ZZSG_    (SY_ZZSG)
    #define _SY_ZZBANK_  (SY_ZZBANK)
    #define _SY_ZZBANKB_ (SY_ZZBANKB)

    #if (TOTALNUMEXHBNK_SY == 1)
        #define _BANKINDEX_     0u
    #else
        #define _BANKINDEX_     bankindex
    #endif

    #if(TOTALNUMEXHBNK_SY == 1)
        #define _NumbCylOnExBk_         (SY_ZYLZG)
    #elif (TOTALNUMEXHBNK_SY == 2)
        #if((EXHBNKNUM_SY == 2) && (SY_ZZYLB1 != SY_ZZYLB2) )
            #define _NumbCylOnExBk_         ((_BANKINDEX_ == 0u) ? SY_ZZYLB1 : SY_ZZYLB2)  /* for 1 SG 5 Cyl with 2 Cat  */
        #else
            #define _NumbCylOnExBk_         (SY_ZYLZG >> 1u)    /* for 1 SG 2 Cat, symmetric and 2 SG 2Cat*/
        #endif
    #elif (TOTALNUMEXHBNK_SY == 4)
        #if(SY_ZZYLB1 != SY_ZZYLB2)
            #define _NumbCylOnExBk_         (((_BANKINDEX_ & 0x01) == 0u) ? SY_ZZYLB1 : SY_ZZYLB2)  /* for 10 Cyl with 4 Cat */
        #else
            #define _NumbCylOnExBk_         (SY_ZYLZG >> 2u)    /* 2 SG 4 Cat */
        #endif
    #endif
#else
    #define _SY_ZZSG_    (KW_MisfDet_zzSG)
    #define _SY_ZZBANK_  (KW_MisfDet_zzBank)
    #define _SY_ZZBANKB_ (KW_MisfDet_zzBankB)
    #define _BANKINDEX_  bankindex

    #if (ECUNUM_SY == 1)
        #define _NumbCylOnExBk_     (MisfDet_numCylOnExhBk[GETBIT_B(KW_MisfDet_zzBank, zzyllfb)])
    #else
        #define _NumbCylOnExBk_     (MisfDet_numCylOnExhBk[GETBIT_W(KW_MisfDet_zzSG, zzyllfb) ? 2 + GETBIT_B(KW_MisfDet_zzBankB, zzyllfb) : GETBIT_B(KW_MisfDet_zzBank, zzyllfb)])
    #endif
#endif

#if(SY_HMB == 1)  /* only for cylinder deactivation (SY_HMB = 1), not for exhaust bench deactivation (SY_HMB = 2) */
    #define _NumbCylActOnExBk_      ( GET_IgnSys_bHEMNxtCmb ? (_NumbCylOnExBk_ >> 1u): (_NumbCylOnExBk_) )
#else
    #define _NumbCylActOnExBk_      (_NumbCylOnExBk_)
#endif

    /* ----------------------   200_obd_abg_stat   ------------------------ */

#if(SY_HMB > 0)
    #define _FZABGS_        fzabgshm_w
    #define _FZABGSWIN_     fzabgwinTmp_w
#else
    #define _FZABGS_        (*p_fzabgsw)
    #define _FZABGSWIN_     fzabgwin_w
#endif
#if(!((MISFDET_VAR_SY == 1) || (MISFDET_VAR_SY == 289)))
    #if(SY_FFV > 0)
        #define _AHEAGW_    (KL_KLAHEAGWETH)
    #else
        #define _AHEAGW_    (AHEAGW)
    #endif
#else
    #if (SY_FFV > 0)
        #define _AHEAGW_    ((uint16)(((uint32)KL_KLAHEAGWETH * (uint32)KL_KLAHEAGWTFAK) >> 5u))
    #else
        #define _AHEAGW_    ((uint16)(((uint32)AHEAGW * (uint32)KL_KLAHEAGWTFAK) >> 5u))
    #endif
#endif

    /* ----------------------   cylinder selective disabling   ------------------------ */
#if (MISFDET_CYLSELVDI_SC > 0)
    #define _AND_NOT_GET_B_fzstop_ && (!GET_B_fzstop)
    #define _INJECTION_ENABLED_ (!GET_B_fzstop)
#else
    #define _AND_NOT_GET_B_fzstop_ /* replace by nothing */
    #if (ECUNUM_SY == 1)
        #define _INJECTION_ENABLED_ (!GETBIT_B(flgabfz,zzyllfb))
    #else
        #define _INJECTION_ENABLED_ (!GETBIT_W(flgabfz_w,zzyllfb))
    #endif
#endif


/* Declarations (Prototypes) of functions, only used in this module     */
static void reset_syn(void);
static void abgStat(uint16* p_ivzabgw, uint8* p_abgivctr, uint16* p_fzabgsw, uint8* p_fivzabg, uint16* p_fzabgzylw);
static void reportAbgCylErr(uint16 const *p_reFzabgs_w, uint16 const *p_reFzabgzyl_w);
static void reportDfcmdSetAf(void);
static void resetKat(void);
static void resetFuelCutoff(void);
static uint32 cnt_ones(uint32 in);

    /* Local Module RAM-Definitions (attribute static)                      */
    /* ===============================================                      */

    /* Definition of variables only local to this module. That is, not to   */
    /* be exported to other modules and not relevant for calibration.       */
#if(SY_DMDCYLID > 0)
    static uint16 flgcyldeact_old;
#endif


/* Processes prototypes definition */
void dmdmil_ini(void);
void dmdmil_syn(void);
void dmdmil_50ms(void);
void dmdmil_100ms(void);
void dmdmil_200ms(void);
void dmdmil_bgSwOff(void);
void dmdmil_Proc_DSM_Clear(void);

/*                  Process/Function Definitions                        */
#define START_SECTION_Task_rini
#include "pragma.h"
void dmdmil_ini(void)       /* DMD initialisation */
{
    uint16 aheagw_korr;     /* temporary variable for AHEAGW threshold */

#if (ECUNUM_SY > 1)
        /*-------------  cylinder assignment of ignition sequence to ecu for 2SG ------------------------------*/
    uint8 idxS = (uint8)(ZZYLDELTAMS/2);             /*  example :         SY_ZZSG : 0 1 0 1 1 0 1 0 */
    uint8 idxM = 0;                                             /*  zzyldmd : 0 1 2 3 4 5 6 7 */
    uint8 i;                                                    /*  zzyl-M  : 0 0 1 1 1 2 2 3 */
                                                                /*  zzyl-S  : 3 0 0 1 2 2 3 3 */
    for (i=0;i<MISFDET_NUMCYLENG_SC;i++)                                    /*  -> Set ZZYLDELTAMS to 1 */
    {                                                           /*  MisfDet_Cyl2EcuCyl:0 0 1 1 2 2 3 3 */
        if(GETBIT_W( (uint16)_SY_ZZSG_, i))
        {
            MisfDet_Cyl2EcuCyl[i] = idxS;                /* or      SY_ZZSG : 0 1 0 1 0 1 0 1 0 1  0 1 */
            idxS++;                                             /*  zzyldmd : 0 1 2 3 4 5 6 7 8 9 10 11 */
            if(idxS > (MISFDET_NUMCYLECU_SC-1) )                            /*  zzyl-M  : 0 0 1 1 2 2 3 3 4 4  5 5 */
            {                                                   /*  zzyl-S  : 2 3 3 4 4 5 5 0 0 1 1  2  */
                idxS = (uint8)(idxS - (sint8)MISFDET_NUMCYLECU_SC);         /*  -> Set ZZYLDELTAMS to 7 */
            }                                         /*  MisfDet_Cyl2EcuCyl:0 3 1 4 2 5 3 0 4 1 5  2 */
        }
        else
        {
            MisfDet_Cyl2EcuCyl[i] = idxM;
            idxM++;
        }
    }
    /*-------------  cylinder assignment of ignition sequence to exhaust bank for 2SG  ------------------------------*/
  #if(TOTALNUMEXHBNK_SY == 2)
    {
        uint8 zzbankCyl;
        uint16 temp;
        for (i=0;i<MISFDET_NUMCYLENG_SC;i++)                                    /*  Number of relevant Bitpos of SY_ZZBANK = SY_ZYLZG /2 ! */
        {                 /* necessary if assignment Cyl to Ecu is different then assignment Cyl to exhaust bank for 2sg & 2ExhBnk */
            temp = (uint16)(GETBIT_W((uint16)_SY_ZZSG_,i) ? _SY_ZZBANKB_ : _SY_ZZBANK_);
            zzbankCyl = (uint8)( (temp>>MisfDet_Cyl2EcuCyl[i]) & 0x01);     /* if bitpos of zzbank = 0: assingnment ECU and ExhBnk identical; = 1: assignment inverted */
            MisfDet_Cyl2ExhBnk[i] = (uint8)(((_SY_ZZSG_>>i) + zzbankCyl) & 0x01);     /* XOR of Bits of SY_ZZSG and zzbankCyl */
        }
    }
  #elif(TOTALNUMEXHBNK_SY == 4)
    for (i=0;i<MISFDET_NUMCYLENG_SC;i++)
    {                                                           /*  Number of relevant Bitpos of SY_ZZBANK = SY_ZYLZG /2 ! */
        MisfDet_Cyl2ExhBnk[i] = (uint8) ((( ( ((uint16)_SY_ZZBANK_)>>MisfDet_Cyl2EcuCyl[i]) & 0x01) * ( ((~((uint16)_SY_ZZSG_))>>i) & 0x01) ) + /* Master BitPos 0 */
                                          (( (((uint16)_SY_ZZBANKB_)>>MisfDet_Cyl2EcuCyl[i]) & 0x01) * ( ((((uint16)_SY_ZZSG_))>>i) & 0x01) )  + /* Slave BitPos 0 */
                                          ((( (((uint16)_SY_ZZSG_)>>i) & 0x01)) << 1u));                        /* BitPos 1*/
    }
  #endif

    if (GET_B_masterhw)
    {
        return;
    }
#endif  /* (ECUNUM_SY > 1) */

#if (NUMCYLCAL_SY > 0)
    MisfDet_numCylOnExhBk[0] = cnt_ones((~KW_MisfDet_zzBank) & ((1<<MISFDET_NUMCYLECU_SC)-1));
    MisfDet_numCylOnExhBk[1] = cnt_ones(( KW_MisfDet_zzBank) & ((1<<MISFDET_NUMCYLECU_SC)-1));
    #if (ECUNUM_SY > 1)
    MisfDet_numCylOnExhBk[2] = cnt_ones((~KW_MisfDet_zzBankB) & ((1<<MISFDET_NUMCYLECU_SC)-1));
    MisfDet_numCylOnExhBk[3] = cnt_ones(( KW_MisfDet_zzBankB) & ((1<<MISFDET_NUMCYLECU_SC)-1));
    #endif
#endif

    MILLmp_VD_SetReq(MILLmp_DMDMIL_MSK, MILLmp_NOREQ_MSK);
    if (GET_B_cdmd)
    {
    /* ----------------------   100_obd_kat_stat   ------------------------ */
        SET_B_ivzkat1;                                      /* 100/ini_1 */
        aintkamin = MAXUINT8;                               /* 130/ini_1 */
    /* ----------------------   200_obd_abg_stat   ------------------------ */
#if (SY_NG > 1)                                             /* 202/ini_1 */
        DSM_DltSusFrzFrm(DFC_MDBZ);
        DSM_DltSusFrzFrm(DFC_MDG);
#else
        DSM_DltSusFrzFrm(DFC_MD);
#endif
        SET_B_ivzabg1;                                      /* 203/ini_1 */
    /* ----------------------      400_arv_stat    ------------------------ */
        aheagw_korr = muldiv_U16U16U16_U16(_AHEAGW_, IVARVMX, IVABGMX);     /* 400/ini_1 */
        if (AHEARV < aheagw_korr)
        {
            ahearv_w = aheagw_korr;
        }else
        {
            ahearv_w = AHEARV;
        }
    /* ----------------------   500_sim_cond_heal  ------------------------ */
#if (SY_DMDHSC > 0)
    #if (SY_DMDHSC > 2)
        healint_w = (mul_U16U16_U16(HEALINT,(uint16)MISFDET_NUMCYLENG_SC)) >> 1;  /* healint_w: length of healing interval in ignitions;  */
    #endif                                                             /* HEALINT: length of healing interval in crankshaft revolutions */
    #if(SY_NG < 2)
        if( DSM_DfcGetFcmFrzExists(DFC_MD) )
    #else  /* (SY_NG < 2) */
        if( DSM_DfcGetFcmFrzExists(DFC_MDBZ) || DSM_DfcGetFcmFrzExists(DFC_MDG) )
    #endif /* (SY_NG < 2) */
        {
            uint16 fcmEngSpeed, fcmEngSpP375, fcmEngSpM375;
            uint8 fcmLoadCond;
            /* Conversion formula as defined in ISO 15031-5:2006(E) */
            /* fcmEngSpeed  q=0.25 1/min    0 ... 16384 1/min   */
            /* fcmLoadCond  q=100/256 %     0 ... 100 %         */
            /* CoolTemp     q=1 deg C        -40 ... 215 Grad C    */
            /* tmotafmd     q=0.75 deg C     -48 ... 143.25 Grad C */
            /* TMWUC        q=0.75 deg C     -48 ... 143.25 Grad C */
    #if(SY_NG < 2)
            fcmEngSpeed = DSM_DfcGetFcmEngineSpeedP0C(DFC_MD);  /* EngSpeed : p123 Table B13 and (0.25rpm/bit) */
            fcmLoadCond = DSM_DfcGetFcmLoadCondP04(DFC_MD);     /* Load : p119 Table B5 and (100%/255bit) */
    #else
            {
                DSM_DFCType temp_DFC;
                temp_DFC = DSM_DfcGetFcmFrzExists(DFC_MDBZ) ? DFC_MDBZ : DFC_MDG;
                fcmEngSpeed = DSM_DfcGetFcmEngineSpeedP0C(temp_DFC);  /* EngSpeed : p123 Table B13 and (0.25rpm/bit) */
                fcmLoadCond = DSM_DfcGetFcmLoadCondP04(temp_DFC);     /* Load : p119 Table B5 and (100%/255bit) */
            }
    #endif
            fcmEngSpP375 = add_U16U16_U16(fcmEngSpeed, (uint16)NMOT_375);
            fcmEngSpM375 = sub_U16U16_U16(fcmEngSpeed, (uint16)NMOT_375);
    #if (SY_DMDHSC > 2)
            afnmx_w = fcmEngSpP375;
            afnmn_w = fcmEngSpM375;
    #endif
            afnmx = (uint8) div_U16U16_U16(fcmEngSpP375, 160);  /* for tester needed */
            afnmn = (uint8) div_U16U16_U16(fcmEngSpM375, 160);  /* for tester needed */
            afmimx  = add_U8U8_U8(fcmLoadCond, (uint8)RL_20);
            afmimn  = sub_U8U8_U8(fcmLoadCond, (uint8)RL_20);
        }
        else /* ( DSM_DfcGetFcmFrzExists(DFC_MDxx) )*/
        {
    #if (SY_DMDHSC > 2)
            afnmn_w = MAXWORD;
            afnmx_w = 0;
            SET_B_healend;
    #endif
            afnmn   = MAXBYTE;
            afnmx   = 0;
            afmimn  = MAXBYTE;
            afmimx  = 0;
        }
#endif /* (SY_DMDHSC > 0) */
    }
    else /* (GET_B_cdmd) */
    {
        uint8 j;
        DSM_RepCheck( DFC_MD, DSM_FAULT_PERCENT_00 , DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00 , 0u );
        SETBIT_B(flgmdetyp,BITPOS_HEAL);
#if(SY_NG < 2)
        for (j=0; j<(uint8)MISFDET_NUMCYLENG_SC; j++)
        {
            DSM_RepCheck( DSM_DFCArray(DFC_MDCyl,j), DSM_FAULT_PERCENT_00 , DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00 , 0u );
            SETBIT_B(flgmdetypCyl[j],BITPOS_HEAL);
        }
#else   /* SY_NG < 2 */
        DSM_RepCheck( DFC_MDG, DSM_FAULT_PERCENT_00 , DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00 , 0u );
        DSM_RepCheck( DFC_MDBZ, DSM_FAULT_PERCENT_00 , DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00 , 0u );
        for (j=0; j<(uint8)MISFDET_NUMCYLENG_SC; j++)
        {
            DSM_RepCheck( DSM_DFCArray(DFC_MDGCyl,j), DSM_FAULT_PERCENT_00 , DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00 , 0u );
            DSM_RepCheck( DSM_DFCArray(DFC_MDBZCyl,j), DSM_FAULT_PERCENT_00 , DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00 , 0u );
            SETBIT_B(flgmdetypCyl[j],BITPOS_HEAL);
        }
#endif  /* SY_NG < 2 */
    }/* (GET_B_cdmd) */
    /* ----------------------  600_fuel_cutoff_err ------------------------ */
#if(SY_DMDFCER > 0)
    if(flgtiabmil_w == 0u)
    {
        DSM_RepCheck( DFC_MDFC, DSM_FAULT_PERCENT_00 , DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00 , 0u );
    }
#endif
}
#define STOP_SECTION_Task_rini
#include "pragma.h"


#define START_SECTION_Task_rsyn
#include "pragma.h"
void dmdmil_syn(void)
{
    uint32 cat_iv_length;
    
    #if (TOTALNUMEXHBNK_SY > 1)
    uint8 bankindex;
    #endif

	if(GET_B_ClrReq_syn)
	{
		reset_syn();
	}
    if (GET_B_resetFuelCutoff)
    {
        resetFuelCutoff();
        CLR_B_resetFuelCutoff;
    }

    #if (MISFDET_CYLSELVDI_SC > 0)
    wfzstop_l >>= 1;
    if (GET_InjSys_flgNoInjReq)
    {
        SETBIT_L(wfzstop_l, (TSKDELAY_SY + MisfDet_cylCor) + KW_INJ2TSDEL);
    }
        #if(SY_BDE == 0)
        PUT_B_fzstop(GETBIT_L(wfzstop_l,0) && !(_GETBIT(_FLGEVOK_,zzyllfb)));
        #else
        PUT_B_fzstop(GETBIT_L(wfzstop_l,0));
        #endif
    #endif

    #if (ECUNUM_SY > 1)
    if (GET_B_masterhw)             /* 2SG MASTER */
    {
        bit B_cntmde_tmp=FALSE;
        if (!GET_B_milstp)          /* Calculation of ivzabg_w, fzabgs_w, fzabgzyl_w only for inj   */
        {                           /* and ign diag functions (injvlvps_dia, dhdevo, dzbdu,...)     */
            ivzabg_w++;
            if (GET_B_mderk _AND_NOT_GET_B_fzstop_)        /* increment exhaust gas misfire counter */
            {
        #if (SY_DMDZAG !=1)
            #if (MISFDET_CYLSELVDI_SC == 0)
                if (GETBIT_B(KW_CWSTPCNF2, 1) && (!GETBIT_W((uint16)_SY_ZZSG_,zzyllfb)) )
            #else
                if (!GETBIT_W((uint16)_SY_ZZSG_,zzyllfb))
            #endif
                {
                    fzMstCyl[MisfDet_Cyl2EcuCyl[zzyllfb]]++;            /* count MasterCyl on Master ECU */
                    B_cntmde_tmp = true;
                }
        #endif
                fzabgs_w++;
                fzabgzyl_w[zzyllfb]++;
            }
            if( ivzabg_w >= IVABGMX )       /* exhaust gas interval end */
            {
                uint8 i;
                ivzabg_w = 0u;
                fzabgs_w = 0u;
                for (i=0; i<(uint8)MISFDET_NUMCYLENG_SC; i++)
                {
                    fzabgzyl_w[i] = 0u;
                }
            }
        }
        PUT_B_cntmde(B_cntmde_tmp);
        return;
    }

    /* cylinder selective deactivation, add delta master cyl to slave */
    #if (SY_DMDZAG !=1)
    if ( (DSM_GetDscPermission(FID_DMDMIL_2EcuCom))
    #if (MISFDET_CYLSELVDI_SC == 0)
        && GETBIT_B(KW_CWSTPCNF2, 1)
    #endif
        )
    {
        uint8 i;
        if (!GET_B_masterhw)  /* SLAVE */
        {
            if (cnt_100ms_cpy != cnt_100ms)
            {
                cnt_100ms_cpy = cnt_100ms;
                for(i=0u; i<MISFDET_NUMCYLENG_SC; i++)
                {
                    if( !GETBIT_W((uint16)_SY_ZZSG_,i) ) /* get counter values of Master */
                    {
                        uint8 tempDfz;
                        tempDfz = dfzContc[MisfDet_Cyl2EcuCyl[i]];
                        fzkatzyl_w[i]                    += kswf * tempDfz;
                        fzkatsb_w[MisfDet_Cyl2ExhBnk[i]] += kswf * tempDfz;
                        fzabgs_w      += tempDfz;
                        fzabgzyl_w[i] += tempDfz;
                        fzarv_w       += tempDfz;
                        if (GETBIT_B(KW_CWDALA,0))
                        {
                            fzmdzyl_w[i] += tempDfz;
                        }
            #if(SY_DMDHSC > 2)
                        if(!GETBIT_B(CWDMDE,0) && GET_B_inaswin && !GET_B_healend)
                        {
                            fzabgwin_w += tempDfz;
                        }
            #endif
                    }
                }
            }
        } /* END SLAVE*/
    }/* END cylinder selective deactivation */
    #endif   /* #if (SY_DMDZAG !=1)  */

    #endif   /* #if (ECUNUM_SY > 1) */

    if(!GET_B_milstp)               /* 1SG and 2SG SLAVE*/
    {
#if(ECUNUM_SY == 1)                                                      /*  10/_syn */
        PUT_B_cntmde( GET_B_mderk && _INJECTION_ENABLED_ );
#else
    #if (SY_DMDZAG !=1)
        if((DSM_GetDscPermission(FID_DMDMIL_2EcuCom))
        #if(MISFDET_CYLSELVDI_SC == 0)
            && GETBIT_B(KW_CWSTPCNF2, 1)
        #endif
           )
        {
            PUT_B_cntmde( GET_B_mderk _AND_NOT_GET_B_fzstop_ && (GETBIT_W((uint16)_SY_ZZSG_,zzyllfb))); /* count SlaveCyl on Slave ECU */
        }
        else
    #endif
        {
            PUT_B_cntmde( GET_B_mderk && _INJECTION_ENABLED_); /* count all Cyl on slave ECU */
        }
#endif  /* #if (ECUNUM_SY > 1) */

    /* ----------------------   100_obd_kat_stat   ------------------------ */
#if(ECUNUM_SY == 1)                                                                  /* 100/_syn */
    #if (TOTALNUMEXHBNK_SY == 2)
        bankindex =((uint8)( (_SY_ZZBANK_>>zzyllfb) & 0x01));
    #endif
#else
        bankindex = MisfDet_Cyl2ExhBnk[zzyllfb];
#endif
        cat_iv_length = (uint32)((GET_B_ivzkat1 && (tengstdmd <= TMASKIV1)) ? (FASKIV1*IVKATMX):(IVKATMX) );
        ivzkat_w++;                                                                     /* 101/_syn */
        {
            uint8 kswf_tmp;
#if(SY_BDE > 0)
            kswf_tmp = kswf;
#else
            {
                uint8   maxKswf;
                maxKswf = (kswf > KSWFEVE) ? kswf : KSWFEVE;
                kswf_tmp = (uint8)_GETBIT(_FLGEVOK_,zzyllfb) ? kswf : maxKswf;  /* unnecessary uint8 cast for MISRA*/
            }
#endif
            if(GET_B_cntmde)                                                               
            {
                fzkatzyl_w[zzyllfb] += kswf_tmp;
                fzkatsb_w[_BANKINDEX_] += kswf_tmp;
                MisfDet_cntrMisfCatNotWght++;  /* for tester */
            }/* END - if(GET_B_cntmde) */
#if (SY_DMDPAT == 3)
            if (zzyllfb == 0)
            {
                /* add misfires w/o assignment to cylinder */
                fzkatsb_w[_BANKINDEX_] += kswf_tmp * MisfDet_nrMisfNoCylId;
                MisfDet_cntrMisfCatNotWght += MisfDet_nrMisfNoCylId;
            }
#endif        
        }
        MisfDet_thdCatDmg = ((GET_B_ivzkat1 && (tengstdmd <= TMASKIV1)) ? AHEKS1A(_BANKINDEX_) : AHEKSA(_BANKINDEX_));
        if(fzkatsb_w[_BANKINDEX_] > MisfDet_thdCatDmg)
        {
            SETBIT_B(flgmdkatbnk,_BANKINDEX_);
            if(!GET_B_katerr)                                      /*  120_kat_err   */
            {
                SET_B_mdkat;
                SET_B_katerr;
                SETBIT_B(flgmdetyp,BITPOS_CAT);
                reportDfcmdSetAf();
#if(SY_DMDTAL == 0)
                MILLmp_VD_SetReq(MILLmp_DMDMIL_MSK,MILLmp_MILBLN_MSK);
#else
                if(!GET_B_taempty)
                {
                    MILLmp_VD_SetReq(MILLmp_DMDMIL_MSK,MILLmp_MILBLN_MSK);
                }
#endif
            }
        } /* END - if(fzkatsb_w[_BANKINDEX_] > MisfDet_thdCatDmg) */
    /* ----------- BEGIN ------ 130_kat_zylerr ------- BEGIN --------------------*/
        if(GET_B_katerr && !GETBIT_W(flgkaterr_w,zzyllfb) && ((Epm_stSync == EPM_CAS_SYNC)||(Epm_stSync == EPM_FULL_SYNC)))
        {            
            if(  (fzkatsb_w[_BANKINDEX_] > MisfDet_thdCatDmg) &&
                    (fzkatzyl_w[zzyllfb] >= (fzkatsb_w[_BANKINDEX_] / ((uint16) _NumbCylActOnExBk_ )) ) )
            {
                SETBIT_W(flgkaterr_w,zzyllfb);
                DSM_RepCheck(DSM_DFCArray(_DFC_MDCyl_actMode_,zzyllfb), DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0u);
				SETBIT_W(MisfDet_stCylErr, zzyllfb);
                SETBIT_B(flgmdetypCyl[zzyllfb],BITPOS_CAT);
    /* ----------- BEGIN ------ 131_fuel_cut_off ------- BEGIN --------------------*/
                if( (fzkatzyl_w[zzyllfb] > AHEKABB(_BANKINDEX_))
#if(SY_BDE == 0)
                        && (_GETBIT(_FLGEVOK_,zzyllfb))
#endif
                        && (!GETBIT_W(flgaintzyl_w,zzyllfb))
                        && (anzainten >= FAINTEN)
                   )
                {
                    uint8 aintkan_temp;
#if (TOTALNUMEXHBNK_SY > 1)
                    uint8 azycntb_sum = 0;
                    uint8 i;
                    for (i=0; i<(uint8)TOTALNUMEXHBNK_SY; i++)
                    {
                        azycntb_sum += azycntb[i];
                    }
#endif
                    SETBIT_W(flgaintzyl_w,zzyllfb);
                    aintzyl[zzyllfb] = add_U8U8_U8(aintzyl[zzyllfb],1); /* increment number of intervals for fuel-cutoff */
                    aintkan_temp = GKL_AINTKAN;
                    if (aintkan_temp < aintkamin)   /* calculate minimum of AINTKAN */
                    {
                        aintkamin = aintkan_temp;
                    }
#if(SY_NG < 2)
                    if( (aintzyl[zzyllfb] > aintkamin) && !GETBIT_W(flgtiabmil_w,zzyllfb) && (azycntb[_BANKINDEX_] < AZYTIABB(_BANKINDEX_))
    #if (TOTALNUMEXHBNK_SY > 1)
                        && (azycntb_sum < AZYTIABENG)
    #endif
                       )
                    {
                        SETBIT_W(flgtiabmil_w,zzyllfb);
    #if (SY_GDIPFI == 0)
                        SETBIT_W(flgtiabmd_w,zzyllfb);
        #if(ECUNUM_SY == 1)
                        SETBIT_B(flgtiab,zzyllfb);
        #else
                        if(GETBIT_W((uint16)_SY_ZZSG_, zzyllfb) )
                        {
                            SETBIT_B(flgtiab, MisfDet_Cyl2EcuCyl[zzyllfb]);      /* Slave */
                        }
                        else
                        {
                            SETBIT_B(flgtiabt, MisfDet_Cyl2EcuCyl[zzyllfb]);     /* Master */
                        }
        #endif
    #endif
                        azycntb[_BANKINDEX_]++;
                    }
#else /* (SY_NG < 2) */
                    if( aintzyl[zzyllfb] > aintkamin )
                    {
                        uint8 *p_act_flgtiab;
                        uint8 *p_act_azycntb;

                        p_act_flgtiab = (GET_B_gasts) ? (&flgtiabCng) : (&flgtiabBz);
                        p_act_azycntb = (GET_B_gasts) ? (azycntbCng) : (azycntb);
                        if( !GETBIT_B(*p_act_flgtiab,zzyllfb) && (p_act_azycntb[_BANKINDEX_] < AZYTIABB(_BANKINDEX_))
    #if (EXHBNKNUM_SY == 2)
                            && ((p_act_azycntb[0]+p_act_azycntb[1]) < AZYTIABENG)
    #endif
                           )
                        {
                            SETBIT_W(flgtiabmil_w,zzyllfb);
                            SETBIT_W(flgtiabmd_w,zzyllfb);
                            SETBIT_B(*p_act_flgtiab,zzyllfb);
                            flgtiab = *p_act_flgtiab;
                            p_act_azycntb[_BANKINDEX_]++;
                        }
                    }
#endif /* (SY_NG < 2) */
                }       /*  END - 131_fuel_cut_off - END */
            }
        }               /* END - 130_kat_zylerr - END */

    /* -------------- BEGIN ------ 110_kat_iv_end ------- BEGIN -----------------------*/
        if(ivzkat_w >= cat_iv_length)                           /* 103/_syn */
        {
            uint32 i;
            if (anzainten < MAXBYTE)
            {
                anzainten++;
            }
            for (i=0; i<MISFDET_NUMCYLENG_SC; i++)
            {
                if(!GETBIT_W(flgaintzyl_w,i))
                {
                    aintzyl[i] = sub_U8U8_U8(aintzyl[i],1);
                }
            }
            if(!GET_B_katerr)
            {
                CLR_B_mdkat;
                flgmdkatbnk = 0u;
                MILLmp_VD_SetReq(MILLmp_DMDMIL_MSK, MILLmp_NOREQ_MSK);
            }
            MisfDet_stCylErrCatCurr = flgkaterr_w;
			PUT_MisfDet_stCatDmg(GET_B_katerr);
            flgaintzyl_w = 0u;
            CLR_B_ivzkat1;
            resetKat();
        }

    /* -------------------------- cng_change_mode_req ----------------------------*/
#if(SY_NG > 1)
        if( GET_B_split && (fzkatsb_w[_BANKINDEX_] > (( (uint32)MisfDet_thdCatDmg * (uint32)FAFZNGSW) >>7) ))
        {
            SET_B_mdfchrq;
        }
        if(GET_B_mdfchrq && !GET_B_split)
        {
            CLR_B_mdfchrq;
            resetKat();
        }
#endif

    /* --------- Interface to special cylinder identification SY_DMDCYLID, flgcyldeact ------ */
#if ( (SY_NG < 2) && (SY_DMDCYLID > 0) && (SY_DMDZMS > 0) )
        if( GETBIT_B(KW_CWDMDMILCYLID,0) && _GETBIT(flgcyldeact,zzyllfb) &&
           ( GETBIT_B(KW_CWDMDMILCYLID,1) || (DSM_GetSFCErr(DSM_GetCheckStatus(DFC_MD) ) == DSM_FAULT_PERCENT_100)  )
           )
        {
            reportDfcmdSetAf();
            DSM_RepCheck(DSM_DFCArray(_DFC_MDCyl_actMode_,zzyllfb), DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0u);
			SETBIT_W(MisfDet_stCylErr, zzyllfb);

            if( !GETBIT_W(flgtiabmil_w,zzyllfb) && (azycntb[_BANKINDEX_] < AZYTIABB(_BANKINDEX_))
  #if (TOTALNUMEXHBNK_SY == 2)
                && ((azycntb[0] + azycntb[1]) < AZYTIABENG)
  #elif (TOTALNUMEXHBNK_SY == 4)
                && ((azycntb[0] + azycntb[1] + azycntb[2] + azycntb[3]) < AZYTIABENG)
  #endif
                )
            {
                SETBIT_W(flgtiabmil_w,zzyllfb);
  #if (SY_GDIPFI == 0)
                SETBIT_W(flgtiabmd_w,zzyllfb);
      #if(ECUNUM_SY == 1)
                SETBIT_B(flgtiab,zzyllfb);
      #else
                if(GETBIT_W((uint16)_SY_ZZSG_, zzyllfb) )
                {
                    SETBIT_B(flgtiab, MisfDet_Cyl2EcuCyl[zzyllfb]);      /* Slave */
                }
                else
                {
                    SETBIT_B(flgtiabt, MisfDet_Cyl2EcuCyl[zzyllfb]);     /* Master */
                }
      #endif
  #endif
                azycntb[_BANKINDEX_]++;
            }
        }
#endif  /* #if ( (SY_NG < 2) && (SY_DMDCYLID > 0) && (SY_DMDZMS > 0) ) */

    /* ---------------------------   200_obd_abg_stat   -------------------------------- */
#if(SY_HMB > 0)
        if( ! (GET_IgnSys_bHEMNxtCmb && GETBIT_B(zzhmb,zzyllfb))  )
        {
            vzivabg_w++;            /* Counter for combustions */
        }
#endif

#if(SY_NG > 1)
        if(GET_B_gasts)
        {
            abgStat(&ivzabgCng_w, &abgivctrCng, &fzabgsCng_w, &fivzabgCng, fzabgzylCng_w);
        }else
        {
            abgStat(&ivzabg_w, &abgivctr, &fzabgs_w, &fivzabg, fzabgzyl_w);
        }
#else
        abgStat(&ivzabg_w, &abgivctr, &fzabgs_w, &fivzabg, fzabgzyl_w);
#endif  /* #if(SY_NG > 1) */

    /* ----------------------   300_longterm_stat  ------------------------ */
        if (GETBIT_B(KW_CWDALA,0))
        {
            if(zzuend_l < MAXUINT32)
            {
                zzuend_l++;
            }

#if (SY_SCH == 1)
            if(GET_CoEOM_flgStrat && (zzuends_l < MAXUINT32) )
            {
                zzuends_l++;
            }
#endif

#if (SY_HSP == 1)
            if(GET_CoEOM_flgHsp && (zzuendhsp_l < MAXUINT32) )
            {
                zzuendhsp_l++;
            }
#endif

#if (SY_HOS == 1)
            if(GET_B_hos && (zzuendhos_l < MAXUINT32) )
            {
                zzuendhos_l++;
            }
#endif
#if (SY_NG > 1)
            if (GET_B_gasts)
            {
                if (zzuendng_l < MAXUINT32)
                {
                    zzuendng_l++;
                }
            }
            else
            {
                if (zzuendbz_l < MAXUINT32)
                {
                    zzuendbz_l++;
                }
            }
#endif            

            if (GET_B_cntmde)
            {
                if ((fzmdzyl_w[zzyllfb] < MAXUINT16)
#if (SY_SCH == 1)
                           && GET_CoEOM_bHOM
#endif
#if (SY_HSP == 1)
                           && !GET_CoEOM_flgHsp
#endif
                )
                {
                    fzmdzyl_w[zzyllfb]++;
                }

#if(SY_SCH == 1)
                if(GET_CoEOM_flgStrat && (fzmdzyls_w[zzyllfb] < MAXUINT16) )
                {
                    fzmdzyls_w[zzyllfb]++;
                }
#endif

#if(SY_HSP == 1)
                if(GET_CoEOM_flgHsp && (fzmdzylhsp_w[zzyllfb] < MAXUINT16) )
                {
                    fzmdzylhsp_w[zzyllfb]++;
                }
#endif

#if(SY_HOS == 1)
                if(GET_B_hos && (fzmdzylhos_w[zzyllfb] < MAXUINT16) )
                {
                    fzmdzylhos_w[zzyllfb]++;
                }
#endif
#if (SY_NG > 1)
                if(GET_B_gasts)
                {
                    if (fzmdzylng_w[zzyllfb] < MAXUINT16)
                    {
                        fzmdzylng_w[zzyllfb]++;
                    }
                }
                else
                {
                    if (fzmdzylbz_w[zzyllfb] < MAXUINT16)
                    {
                        fzmdzylbz_w[zzyllfb]++;
                    }
                }
#endif

            }
        }

    /* ----------------------      400_arv_stat    ------------------------ */
        if(GET_B_cntmde)                                         /* 400 / _syn */
        {
            fzarv_w++;
        }
#if (SY_DMDPAT == 3)
        if (zzyllfb == 0)
        {
            fzarv_w += MisfDet_nrMisfNoCylId;
        }
#endif         
        ivzarv_w++;                                         /* 401 / _syn */
        if(ivzarv_w >= IVARVMX )                            /* 402 / _syn */
        {
            if(fzarv_w <= ahearv_w)
            {
                CLR_B_mdarv;
#if(ECUNUM_SY > 1)
                CLR_B_mdarvt;
#endif
                CLR_B_mdarvdmd;
                CLR_B_mdarvOld;
            }
            else
            {
                SET_B_mdarv;
#if(ECUNUM_SY > 1)
                SET_B_mdarvt;
#endif
                SET_B_mdarvdmd;
                if( !GET_B_mdarvOld)
                {
                    SET_B_mdarvOld;         /* count only once for x times 60 KWU */
                    if( cntbmdarv < 255)
                    {
                        cntbmdarv++;
                    }
                }
            }
            ivzarv_w = 0u;
            fzarv_w  = 0u;
        }
    /* ----------------------   500_sim_cond_heal  ------------------------ */
#if(SY_DMDHSC > 2)
        if(!GETBIT_B(CWDMDE,0) && GET_B_inaswin && !GET_B_healend)                 /* 500 / _syn */
        {
    #if(SY_HMB > 0)
            uint16 fzabgwinTmp_w = 0;
    #endif
            if(GET_B_cntmde)
            {
                fzabgwin_w++;
            }
    #if (SY_DMDPAT == 3)
            if (zzyllfb == 0)
            {
                fzabgwin_w += MisfDet_nrMisfNoCylId;
            }
    #endif
            ivzwin_w++;

    #if(SY_HMB > 0)
            if( ! (GET_IgnSys_bHEMNxtCmb && GETBIT_B(zzhmb,zzyllfb))  )
            {
                vzivwin_w++;            /* Counter for combustions */
            }
            if(vzivwin_w != 0u)
            {
                fzabgwinTmp_w = (uint16)(( (uint32)(fzabgwin_w) * (uint32)(ivzwin_w) ) /  (uint32)vzivwin_w);
            }
    #endif

            if(ivzwin_w >= healint_w) /* healing interval end */
            {
                uint16 tmwuc_iso;
                bool b_curTempAbv, b_afTempAbv;
                /* DSM_DfcGetFcmCoolTempP05, tmwuc_iso      q=1 deg C        -40 ... 215 Grad C    */
                /* TMWUC                                    q=0.75 deg C     -48 ... 143.25 Grad C */
                tmwuc_iso = ( ((uint16)TMWUC*3u)>>2 ) - (uint16)8u;    /* conversion : temp_ub_q0p75_o48 -> ISO */
                b_curTempAbv = (bool)( DSM_GetCurrCoolTempP05()         >= tmwuc_iso );
                b_afTempAbv  = (bool)( DSM_DfcGetFcmCoolTempP05(DFC_MD) >= tmwuc_iso );
                if( ( b_curTempAbv &&  b_afTempAbv) || (!b_curTempAbv && !b_afTempAbv) )
                {
                    if( _FZABGSWIN_ < _AHEAGW_)
                    {
                        SET_B_scwinok;
                        SET_B_healend;
                    }
                }
                else
                {
                    if(b_curTempAbv && !b_afTempAbv)
                    {
                        SET_B_healend;
                    }
                }
                ivzwin_w   = 0u;
                fzabgwin_w = 0u;
    #if(SY_HMB > 0)
                vzivwin_w  = 0u;
    #endif
            }
        } /* (GET_B_inaswin && !GET_B_healend) */
#endif  /* #if(SY_DMDHSC > 2) */
    }/* if(!GET_B_milstp) */
    else
    {
        CLR_B_cntmde;
    }
#if(SY_DMDCYLID > 0)
	if(flgcyldeact != flgcyldeact_old)
	{
		uint32 cyl_idx;
		for(cyl_idx=0; cyl_idx < MISFDET_NUMCYLENG_SC; cyl_idx++)
		{
			if(GETBIT_W( (flgcyldeact^flgcyldeact_old) & flgcyldeact ,cyl_idx))
			{
	#if (SY_DMDPAT != 3)
				uint8 bankidx = GETBIT_B(_SY_ZZBANK_,cyl_idx) ? 1 : 0;
                fzkatsb_w[bankidx]  = AddU16(fzkatsb_w[bankidx] , zmsfzkat_w[cyl_idx]);
                fzabgs_w            = AddU16(fzabgs_w           , zmsfzabg_w[cyl_idx]);
                fzarv_w             = AddU16(fzarv_w            , zmsfzabg_w[cyl_idx]);
        #if(SY_DMDHSC > 2)
				if(!GETBIT_B(CWDMDE,0) && GET_B_inaswin && !GET_B_healend)
				{
					fzabgwin_w = AddU16(fzabgwin_w, zmsfzabg_w[cyl_idx]);
				}
        #endif                
    #endif                    
				fzkatzyl_w[cyl_idx] = AddU16(fzkatzyl_w[cyl_idx], zmsfzkat_w[cyl_idx]);
				fzabgzyl_w[cyl_idx] = AddU16(fzabgzyl_w[cyl_idx], zmsfzabg_w[cyl_idx]);
				if (GETBIT_B(KW_CWDALA,0))
				{
					fzmdzyl_w[zzyllfb]  = AddU16(fzmdzyl_w[zzyllfb] , zmsfzabg_w[cyl_idx]);
				}

			}
		}
		flgcyldeact_old = flgcyldeact;
	}
#endif

}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

#define START_SECTION_Task_r50ms
#include "pragma.h"
void dmdmil_50ms(void)      /* cyclic DMD process */
{
    /* -- 700 -- Interfaces ----- */
	if(SyC_stSub == SYC_DRIVE)
	{
    	#if (ECUNUM_SY > 1)
    	if (GET_B_masterhw)
    	{
        	flgtiab = flgtiabc;
        	PUT_B_mdarv(GET_B_mdarvc);  /* B_mdarv of other ECU == TRUE ? */
        	flgmdkatbnk = flgmdkatbnkc;
        	PUT_B_mdkat(flgmdkatbnk > 0);
        	return;
    	}
    	#endif
    	if(GET_B_cdmd)
    	{
    	/* ----------------------   100_obd_kat_stat   ------------------------ */
    	#if(SY_NG > 1)          /* cng_switch_fuel_cutoff */        /* 100 / _50ms */
        if(GET_B_gasts)
        {
            flgtiab = flgtiabCng;
        }
		else
        {
            flgtiab = flgtiabBz;
        }
    	#endif
    /* ----------------------   500_sim_cond_heal  ------------------------ */
    	#if ((SY_DMDHSC > 2))               /* test, if operating point is in healing window */
        if(!GETBIT_B(CWDMDE,0) && !GET_B_milstp && !GET_B_healend)
        {
            uint16 nmot_sc_w;
            uint8  mi_sc;
            nmot_sc_w   = DSM_GetCurrEngineSpeedP0C();
            mi_sc       = DSM_GetCurrLoadCondP04();
            PUT_B_inaswin( (nmot_sc_w > afnmn_w) && (nmot_sc_w < afnmx_w) && (mi_sc > afmimn)   && (mi_sc < afmimx) ); /* inside healing window */
        }
    	#endif
    	#if(SY_SCH > 0)
    	/* -- 700 -- Interface for %NLKO : handle B_abgien to notify %NLKO when 1000 KWU are passed -- */
        	PUT_B_abgien(GET_B_abgien_syn);                     /*  701 / _50ms  */  /* For 2SG systems which need B_abgien for %NLKO*/
        	CLR_B_abgien_syn;                                   /*  702 / _50ms  */  /* B_abgien must be copied or calculated */
    	#endif
    	}
	}
}
#define STOP_SECTION_Task_r50ms
#include "pragma.h"

#define START_SECTION_Task_r100ms
#include "pragma.h"
void dmdmil_100ms(void)
{
	if(SyC_stSub == SYC_DRIVE)
	{
    	if(GET_B_cdmd)
    	{
    		/* ---------------------- cyl_inj_not_disabled - flgabfz calculation ------------------------ */
    		#if (SY_BDE == 0)
        		PUTBIT_B(flgevok,0u, DSM_GetDscPermission(FID_DMDMIL_EevMin01));        /* FID_DMDMIL_EevMin0x is set if InjValv is continously open */
    			#if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 1)
                PUTBIT_B(flgevok,1u,DSM_GetDscPermission(FID_DMDMIL_EevMin02));         /* due to a short circuit. So InjValv can not be deactivated */
    			#endif
    			#if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 2)                                                           /* !! So error counters must not stop !! */
                PUTBIT_B(flgevok,2u, DSM_GetDscPermission(FID_DMDMIL_EevMin03));
    			#endif
    			#if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 3)
                PUTBIT_B(flgevok,3u, DSM_GetDscPermission(FID_DMDMIL_EevMin04));
    			#endif
    			#if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 4)
                PUTBIT_B(flgevok,4u, DSM_GetDscPermission(FID_DMDMIL_EevMin05));
    			#endif
    			#if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 5)
                PUTBIT_B(flgevok,5u, DSM_GetDscPermission(FID_DMDMIL_EevMin06));
    			#endif
    			#if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 6)
                PUTBIT_B(flgevok,6u, DSM_GetDscPermission(FID_DMDMIL_EevMin07));
    			#endif
    			#if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 7)
                PUTBIT_B(flgevok,7u, DSM_GetDscPermission(FID_DMDMIL_EevMin08));
    			#endif
			#endif

    #if (MISFDET_CYLSELVDI_SC == 0)
        uint8 flgabfz_tmp;
        flgabfz_tmp = flgtiab;

	    #if (SY_ABMZND > 0)                                                             /* 4/_100ms */
            if( GETBIT_B(CWDMDMILC,1u) )
                {
                    uint8 abmznd_tmp  = 0u;
                    PUTBIT_B(abmznd_tmp,0u, DSM_GetDscPermission(FID_DMDMIL_IgnCyl0));
    	            #if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 1)
                    PUTBIT_B(abmznd_tmp,1u, DSM_GetDscPermission(FID_DMDMIL_IgnCyl1));
    	            #endif
    	            #if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 2)
                    PUTBIT_B(abmznd_tmp,2u, DSM_GetDscPermission(FID_DMDMIL_IgnCyl2));
    	            #endif
    	            #if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 3)
                    PUTBIT_B(abmznd_tmp,3u, DSM_GetDscPermission(FID_DMDMIL_IgnCyl3));
    	            #endif
    	            #if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 4)
                    PUTBIT_B(abmznd_tmp,4u, DSM_GetDscPermission(FID_DMDMIL_IgnCyl4));
    	            #endif
    	            #if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 5)
                    PUTBIT_B(abmznd_tmp,5u, DSM_GetDscPermission(FID_DMDMIL_IgnCyl5));
    	            #endif
    	            #if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 6)
                    PUTBIT_B(abmznd_tmp,6u, DSM_GetDscPermission(FID_DMDMIL_IgnCyl6));
    	            #endif
    	            #if((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 7)
                    PUTBIT_B(abmznd_tmp,7u, DSM_GetDscPermission(FID_DMDMIL_IgnCyl7));          /* Ign error can lead to inj cut off  */
    	            #endif                                                                              /* depending on ign configuration     */
                    abmznd_tmp = (uint8)(  (~((uint)abmznd_tmp)) & ((uint)abmznd)  );        /* error in ignition with fuel cutoff */
                    flgabfz_tmp |= abmznd_tmp;
                }
  	    #endif /*  #if (SY_ABMZND > 0)  */

	    #if ( (AVSVLEX_SY > 0) || (AVSVLIN_SY > 0) )                                            /* error in AVS (Cam) actuator which        */
                {                                                                               /* leads to injection cut off               */
                    uint8 abmavs_tmp  = 0u;                                                     /* The AVS erros always lead to inj cut off */
    	            #if( ((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 0) && ( (SY_ZZHMB & 0x01) > 0) )                                  /* not configurable in DAVSE, so zzfvhmb or */
                        PUTBIT_B(abmavs_tmp,0u, !DSM_GetDscPermission(FID_DMDMIL_AvsCyl1));          /* zzhmbkgw need not be considered          */
    	            #endif                                                                              /* Cyl indivdual negation necessary because SY_ZZHMB can be 0101..*/
    	            #if( ((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 1) && ( (SY_ZZHMB & 0x02) > 0) )
                        PUTBIT_B(abmavs_tmp,1u, !DSM_GetDscPermission(FID_DMDMIL_AvsCyl2));
    	            #endif
    	            #if( ((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 2) && ( (SY_ZZHMB & 0x04) > 0) )
                        PUTBIT_B(abmavs_tmp,2u, !DSM_GetDscPermission(FID_DMDMIL_AvsCyl3));
    	            #endif
    	            #if( ((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 3) && ( (SY_ZZHMB & 0x08) > 0) )
                        PUTBIT_B(abmavs_tmp,3u, !DSM_GetDscPermission(FID_DMDMIL_AvsCyl4));
    	            #endif
    	            #if( ((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 4) && ( (SY_ZZHMB & 0x10) > 0) )
                        PUTBIT_B(abmavs_tmp,4u, !DSM_GetDscPermission(FID_DMDMIL_AvsCyl5));
    	            #endif
    	            #if( ((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 5) && ( (SY_ZZHMB & 0x20) > 0) )
                        PUTBIT_B(abmavs_tmp,5u, !DSM_GetDscPermission(FID_DMDMIL_AvsCyl6));
    	            #endif
    	            #if( ((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 6) && ( (SY_ZZHMB & 0x40) > 0) )
                        PUTBIT_B(abmavs_tmp,6u, !DSM_GetDscPermission(FID_DMDMIL_AvsCyl7));
    	            #endif
    	            #if( ((MISFDET_NUMCYLMAX_SC / ECUNUM_SY) > 7) && ( (SY_ZZHMB & 0x80) > 0) )
                        PUTBIT_B(abmavs_tmp,7u, !DSM_GetDscPermission(FID_DMDMIL_AvsCyl8));
    	            #endif
                        flgabfz_tmp |= abmavs_tmp;
                }
	    #endif  /*  #if ( (AVSVLEX_SY > 0) || (AVSVLIN_SY > 0) )  */

            #if (SY_BDE == 0)
                flgabfz_tmp &= flgevok;
            #else                                                                           /* 3/_100ms */
            if( GETBIT_B(CWDMDMILC,0u) && (!DSM_GetDscPermission(FID_DMDMIL_Inj)) )
            {                              /* No cylinder individual assignement as with abmznd possible */
                                       /* It is possible that one error DFC_HDEV.. can lead to deactivation of two cylinders */
                flgabfz_tmp |= abmhdev;
            }
            #endif  /* #if (SY_BDE == 0)     */

            #if (SY_KRZMF > 0) 
                                                                 /* 2/_100ms */
				#if(ECU_GENR_SY < 6)
					flgabfz_tmp |= evabve;
				#else
					flgabfz_tmp |= IKCtl_stReqInjD_b8;
				#endif
            #endif

            flgabfz = flgabfz_tmp;          /* 6/_100ms */
    #endif /* #if (MISFDET_CYLSELVDI_SC == 0) */
        }
    #if (ECUNUM_SY > 1)
    /* ----------------------------------  2 ECU  -------------------------------- */
    #if ((MISFDET_CYLSELVDI_SC == 0) || (SY_BDE == 0))
    /*****  calc of flgabfz_w, flgevok  *****/
            if (GET_B_masterhw)         /* MASTER */
            {
        #if (MISFDET_CYLSELVDI_SC == 0)
                flgabfzt = flgabfz;
        #endif
            }
            else                        /* SLAVE */
            {                                   /* abmhdev, abmznd and flgabfz are split in 2*SY_ZYLZA   */
                uint8 i;                        /* flgabfz_w has 1*SY_ZYLZG number of valid bitpositions */
                for(i=0u; i<MISFDET_NUMCYLENG_SC; i++)
                {
                    uint8 val;
                    uint8 temp_flg;

        #if (MISFDET_CYLSELVDI_SC == 0)
                    temp_flg = (uint8)(GETBIT_W( (uint16)_SY_ZZSG_,i) ? flgabfz : ((DSM_GetDscPermission(FID_DMDMIL_2EcuCom)) ? flgabfzc : (uint8)0));  /* unnecessary uint8 cast for MISRA*/
                    val = GETBIT_B( temp_flg, MisfDet_Cyl2EcuCyl[i]);
                    PUTBIT_W(flgabfz_w,i,val);
        #endif
        #if (SY_BDE == 0)
                    temp_flg = (uint8)(GETBIT_W( (uint16)_SY_ZZSG_,i) ? flgevok : ((DSM_GetDscPermission(FID_DMDMIL_2EcuCom)) ? flgevokc : (uint8)255));   /* unnecessary uint8 cast for MISRA*/
                    val = GETBIT_B( temp_flg, MisfDet_Cyl2EcuCyl[i]);
                    PUTBIT_W(flgevok_w,i,val);
        #endif
                }
            }
    #endif /*((MISFDET_CYLSELVDI_SC == 0) || (SY_BDE == 0)) */
    #if (SY_DMDZAG !=1) 
    if ( (DSM_GetDscPermission(FID_DMDMIL_2EcuCom))
    #if (MISFDET_CYLSELVDI_SC == 0)
        && GETBIT_B(KW_CWSTPCNF2, 1)
    #endif
        )
            {
                uint8 i;
                if (GET_B_masterhw)  /* MASTER */
                {
                    for(i=0u; i<MISFDET_NUMCYLECU_SC; i++)
                    {
                        dfzCont[i] = (uint8)(fzMstCyl[i] - fzMstCyl_old[i]); /* M: send delta misfire counter */
                        fzMstCyl_old[i] = fzMstCyl[i];
                    }
                }
                else
                {
                    cnt_100ms++;
                }
                
            }/* END cylinder selective deactivation */
    #endif   /* #if (SY_DMDZAG !=1)  */
    #endif  /* #if (ECUNUM_SY > 1) */

    /* ----------------------   700_interface   ------------------------ */
        #if (SY_NG > 1)
        {
            DSM_SFCType actSfc, sfcG, sfcBz;
            sfcG  = GET_B_bz  ? (0u) : (DSM_GetCheckStatus(DFC_MDG));
            sfcBz = GET_B_cng ? (0u) : (DSM_GetCheckStatus(DFC_MDBZ));
            actSfc = (sfcG | sfcBz);    /* Tested state is also or'ed - DSM does not allow to take back a tested state in driving cycle  */
                                    /* So tested state is wrongly in state tested after switching from a tested to a untested state   */
            DSM_RepCheck(DFC_MD, DSM_GetSFCErr(actSfc), DSM_GetSFCTst(actSfc), DSM_GetSFCDeb(actSfc), 0u );
        }
        #endif /* #if (SY_NG > 1) */
	}
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"

/************************************************************************/

#define START_SECTION_Task_r200ms
#include "pragma.h"
void dmdmil_200ms(void)
{
	if(SyC_stSub == SYC_DRIVE)
	{
    	#if (ECUNUM_SY > 1)
    	if (GET_B_masterhw)
    	{
        	return;
    	}
    	#endif
    	if(GET_B_cdmd)
    	{
    	#if (MISFDET_CYLSELVDI_SC == 0)
        	#if(ECUNUM_SY == 1)
        	if(flgabfz > 0)
        	#else
        	if(flgabfz_w > 0)
        	#endif
        	{
            	SET_B_abfzdc;   /* supress healing for fuel cutoff */
        	}
    	#endif
    /* ----------------------   100_obd_kat_stat   ------------------------ */

    	#if (FFVE100_SC > 0)
        	{
            	uint8 kswf_temp;
            	uint8 kswfEth_temp;
            	uint8 fethmnmx_temp;

            	kswf_temp     = KF_KFKSWF;
            	kswfEth_temp  = KF_KFKSWFETH;
            	fethmnmx_temp = fethmnmx;       /* fethmnmx : fak_ub_b2 / E0(E20) = 0(int:0)  E85(E100) = 1(int: 128) */

            	if(fethmnmx_temp > 128u)
            	{
                	fethmnmx_temp = 128u;
            	}
            	kswfEth_temp =  (uint8)( ((uint32)          fethmnmx_temp                * (uint32)kswfEth_temp) >>7u );
            	kswf_temp    =  (uint8)( ((uint32)((sint16)128 - (sint16)fethmnmx_temp) * (uint32)kswf_temp   ) >>7u );
            	kswf_temp = kswf_temp + kswfEth_temp;
            	kswf = kswf_temp;
        	}
    	#else  /* #if (FFVE100_SC > 0) */
        	kswf = KF_KFKSWF;
    	#endif  /* #if (FFVE100_SC > 0) */


    	#if (SY_NG > 1)
			{
           	 uint32 kswfCng_temp;
            	uint32 kswf_tmp;

            	kswf_tmp  = kswf;
            	kswfCng_temp  = KF_KFKSWFCNG;

            	kswfCng_temp =   ((uint32)        splitng    * kswfCng_temp);
            	kswf_tmp    =   ((uint32)(256 -   splitng ) * kswf_tmp);
            	kswf_tmp = (kswf_tmp + kswfCng_temp) >>8;
            	kswf = (uint8) kswf_tmp;

        	}

    	#endif  /* #if (SY_NG > 1)) */

    	#if((MISFDET_VAR_SY == 1) || (MISFDET_VAR_SY == 289))
        	kswf = (uint8)(((uint16)kswf * (uint16)KF_KFKSWFTFAK)>>7u);
    	#endif

    	#if(SY_SCH > 0)
        	if (GET_CoEOM_flgStrat)
        	{
            	kswf = (uint8)(((uint16)kswf * (uint16)KF_KFKSWFSFAK)>>7u);
        	}
    	#endif

        /* --------------------- plaus_fuel_cutoff ------------------------ */
        if(flgtiabmil_w != 0u)                               /* 110 / _200ms */
        {
            uint16 flgtiab_temp;
            uint8  azycntsum_temp = 0;
            uint8  azycnt_0;
    	#if(TOTALNUMEXHBNK_SY > 1)
            uint8 azycnt_1;
    	#endif
    	#if(TOTALNUMEXHBNK_SY > 2)
            uint8 azycnt_2, azycnt_3;
    	#endif
    	#if (SY_NG < 2)
            uint8 i;
            flgtiab_temp = flgtiabmil_w;
            azycnt_0     = azycntb[0];
            for (i=0; i<(uint8)TOTALNUMEXHBNK_SY; i++)
            {
                azycntsum_temp += azycntb[i];
            }
        	#if (TOTALNUMEXHBNK_SY > 1)
            azycnt_1 = azycntb[1];
        	#endif
        	#if (TOTALNUMEXHBNK_SY > 2)
            azycnt_2 = azycntb[2];
            azycnt_3 = azycntb[3];
        	#endif
            if(flgtiab_temp != flgtiabmil_w)   /* prevent changes due to interrupts */
            {                                 /* emulation of an atomic sequence */
                azycntsum_temp = 0;
                flgtiab_temp = flgtiabmil_w;
                azycnt_0     = azycntb[0];
                for (i=0; i<TOTALNUMEXHBNK_SY; i++)
                {
                    azycntsum_temp += azycntb[i];
                }
				#if (TOTALNUMEXHBNK_SY > 1)
                	azycnt_1 = azycntb[1];
        		#endif
        	#if (TOTALNUMEXHBNK_SY > 2)
                azycnt_2 = azycntb[2];
                azycnt_3 = azycntb[3];
        	#endif
            }
    	#else /* (SY_NG < 2) */
            if(GET_B_gasts)
            {
                flgtiab_temp = (uint16)flgtiabCng;
                azycnt_0     = azycntbCng[0];
        	#if (EXHBNKNUM_SY == 1)
                azycntsum_temp = azycntbCng[0];
        	#elif (EXHBNKNUM_SY == 2)
                azycntsum_temp = azycntbCng[0] + azycntbCng[1];
                azycnt_1 = azycntbCng[1];
        	#endif
                if(flgtiab_temp != (uint16)flgtiabCng)   /* prevent changes due to interrupts */
                {                             /* emulation of an atomic sequence */
                    flgtiab_temp = (uint16)flgtiabCng;
                    azycnt_0     = azycntbCng[0];
        	#if (EXHBNKNUM_SY == 1)
                    azycntsum_temp = azycntbCng[0];
        	#elif (EXHBNKNUM_SY == 2)
                    azycntsum_temp = azycntbCng[0] + azycntbCng[1];
                    azycnt_1 = azycntbCng[1];
        	#endif
                }
            }
            else{
                flgtiab_temp = (uint16)flgtiabBz;
                azycnt_0     = azycntb[0];
        	#if (EXHBNKNUM_SY == 1)
                azycntsum_temp = azycntb[0];
        	#elif (EXHBNKNUM_SY == 2)
                azycntsum_temp = azycntb[0] + azycntb[1];
                azycnt_1 = azycntb[1];
        	#endif
                if(flgtiab_temp != (uint16)flgtiabBz)   /* prevent changes due to interrupts */
                {                             /* emulation of an atomic sequence */
                    flgtiab_temp = (uint16)flgtiabBz;
                    azycnt_0     = azycntb[0];
        	#if (EXHBNKNUM_SY == 1)
                    azycntsum_temp = azycntb[0];
        	#elif (EXHBNKNUM_SY == 2)
                    azycntsum_temp = azycntb[0] + azycntb[1];
                    azycnt_1 = azycntb[1];
        #endif
                }
            }
    	#endif /* (SY_NG < 2) */
            if((cnt_ones(flgtiab_temp) != azycntsum_temp) || (azycnt_0 > AZYTIABB(0))
#if (TOTALNUMEXHBNK_SY > 1)
                    || (azycntsum_temp > AZYTIABENG)
                    || (azycnt_1 > AZYTIABB(1))
#endif
#if (TOTALNUMEXHBNK_SY > 2)
                    || (azycnt_2 > AZYTIABB(2))
                    || (azycnt_3 > AZYTIABB(3))
#endif
                )   /* reset fuel cut off */
            {
                SET_B_resetFuelCutoff;
            }
        }        /* END - plaus_fuel_cutoff - END */
    /* ----------------------   200_obd_abg_stat   ------------------------ */
        if(GET_B_kh && GET_B_ivzabg1)                                       /* 200 / _200ms */
        {
            SET_B_kh1i;
        }
    /* ------------ SusFrzFrm_200ms ------------------ */
        if( ( DSM_GetSFCErr(DSM_GetCheckStatus(_DFC_MD_actMode_)) == DSM_FAULT_PERCENT_00) ) /* 201 / _200ms */
        {
            uint16 aheatmp1;
            uint8 fivzabgTmp = 0;
            uint16 fzabgs_wTmp = 0;
            bool   b_abvThrsh;

#if (SY_NG > 1)
            fzabgs_wTmp = (GET_B_gasts ? fzabgsCng_w : fzabgs_w);
            fivzabgTmp = (GET_B_gasts ? fivzabgCng : fivzabg);
#elif (SY_HMB > 0)
            uint32 tmpNen;

            tmpNen = ( (IVABGMX - ivzabg_w) >>1u ) + (uint32)vzivabg_w;
            if(tmpNen != 0u)
            {
                fzabgs_wTmp = (uint16)(( (uint32)(fzabgs_w) * (uint32)(IVABGMX) ) /  tmpNen);
            }
            fivzabgTmp = fivzabg;
#else
            fzabgs_wTmp = fzabgs_w;
            fivzabgTmp  = fivzabg;
#endif
            #if(!((MISFDET_VAR_SY == 1) || (MISFDET_VAR_SY == 289)))
                aheatmp1 = GET_B_kh1i ? AHEAGWSK : AHEAGWS;
            #else
                aheatmp1 = (uint16)(((uint32)((GET_B_kh1i)? AHEAGWSK : AHEAGWS) * (uint32)KL_KLAHEAGWTFAK)>>5u);
            #endif
            b_abvThrsh = (bool)( ( GET_B_ivzabg1 && !GETBIT_B(CWDMDE,1) && ( fzabgs_wTmp > aheatmp1)) ||
                                ( ( fivzabgTmp == 3) && ( fzabgs_wTmp > _AHEAGW_) ) );

            if(!GET_B_ffrset && b_abvThrsh)
            {
                SET_B_ffrset;
                DSM_CreatSusFrzFrm(_DFC_MD_actMode_);
            }
#if(SY_HMB > 0)
            else
            {
                if(GET_B_ffrset && !b_abvThrsh  )
                {
                    CLR_B_ffrset;
                    DSM_DltSusFrzFrm(_DFC_MD_actMode_);
                }
            }
#endif
        }
    /* ----------------------   300_longterm_stat  ------------------------ */
        if (GETBIT_B(CWDALA,1))
        {
            bool b_dcy;
            b_dcy = DSM_GetTrigger(DTRG_DrivingCycleFLC);
            if(b_dcy && !GET_B_dcy_old)
            {
                cdcy++;
            }
            PUT_B_dcy_old(b_dcy);
        }
        if ( GETBIT_B(KW_CWDALA,7) || (cdcy >= KW_ADCY) )
        {
            uint32 i;
            for (i=0; i<MISFDET_NUMCYLENG_SC; i++)
            {
                fzmdzyl_w[i] = 0u;

#if(SY_SCH == 1)
                fzmdzyls_w[i] = 0u;
#endif

#if(SY_HSP == 1)
                fzmdzylhsp_w[i] = 0u;
#endif

#if(SY_HOS == 1)
                fzmdzylhos_w[i] = 0u;
#endif
#if (SY_NG > 1)
                fzmdzylng_w[i] = 0u;
                fzmdzylbz_w[i] = 0u;
#endif

            }

            zzuend_l = 0u;
            cdcy = 0u;

#if(SY_SCH == 1)
            zzuends_l = 0u;
#endif

#if(SY_HSP == 1)
            zzuendhsp_l = 0u;
#endif

#if(SY_HOS == 1)
            zzuendhos_l = 0u;
#endif
#if (SY_NG > 1)
            zzuendbz_l = 0u;
            zzuendng_l = 0u;
#endif
        }
        /* ----------------------      400_arv_stat    ------------------------ */
        if (GETBIT_B(CWDALA,6))
        {
            cntbmdarv = 0u;
        }
        /* ----------------------  600_fuel_cutoff_err ------------------------ */
#if(SY_DMDTAL > 0)
        PUT_B_taempty( GET_B_tal && GET_B_talval );     /* 600 / _200ms */
#endif
#if(SY_DMDFCER > 0)
            if( GETBIT_B(KW_CWDMDFCER, 0) )
            {
        #if (SY_DMDTAL > 0)
                if(!GET_B_flgtiabGrtZero_Old && (flgtiabmil_w > 0) && !( GETBIT_B(KW_CWDMDFCER, 2) && GET_B_taempty ) )    /* 601,602 / _200ms */
    #else
                if(!GET_B_flgtiabGrtZero_Old && (flgtiabmil_w > 0) )
    #endif
                {
                    DSM_RepCheck( DFC_MDFC, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0u );
                }else
                {
                    if(GET_B_flgtiabGrtZero_Old  && !(flgtiabmil_w > 0) && GETBIT_B(KW_CWDMDFCER, 1) )                    /* 603,604 / _200ms */
                    {
                        DSM_RepCheck( DFC_MDFC, DSM_FAULT_PERCENT_00 , DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00 , 0u );
                    }
                }
                PUT_B_flgtiabGrtZero_Old(flgtiabmil_w > 0);
            }
#endif /* (SY_DMDFCER > 0) */
        }
    }
}
#define STOP_SECTION_Task_r200ms
#include "pragma.h"

#define START_SECTION_Task_rbgSwOff
#include "pragma.h"
void dmdmil_bgSwOff(void)       /* DMDMIL switch off */
{
    if(SyC_stSub == SYC_POSTDRIVE)
    {
    	#if (ECUNUM_SY > 1)
    	if (GET_B_masterhw)
   		{
        	return;
    	}
    	#endif
    	if ( GET_B_cdmd && !GET_B_DmdmilComplete )  /*  function activated by code word - process should only run once in a dcy */
    	{
        	if(DSM_GetTrigger(DTRG_DrivingCycleFLC)
    		#if(SY_DMDHSC > 2)
          		&& (GETBIT_B(CWDMDE,0) || GET_B_scwinok)
    		#endif
    		#if (MISFDET_CYLSELVDI_SC == 0)
          		&& (!GET_B_abfzdc)
    		#endif
          		)
        	{
            DSM_SetTrigger(bbsp2_17);
        	}
        	SET_B_DmdmilComplete;
    	}
    }
}
#define STOP_SECTION_Task_rbgSwOff
#include "pragma.h"

#define START_SECTION_Task_rfcmclr
#include "pragma.h"
void dmdmil_Proc_DSM_Clear(void)        /* Delete fault code memory */
{
#if (ECUNUM_SY > 1)
    if (GET_B_masterhw)
    {
        return;
    }
#endif
    if(GET_B_cdmd)                  /* function activated by code word */
    {
        bool b_ClrReq = FALSE;
        uint8 i;
#if(SY_NG < 2)
        if (DFES_DFCClrRequest(DFC_MD))        /* reset DMD values if any B_clmdx is set */
#else
        if (DFES_DFCClrRequest(DFC_MDBZ) || DFES_DFCClrRequest(DFC_MDG) )        /* reset DMD values if any B_clmdx is set */
#endif
        {
            b_ClrReq = TRUE;
        }
        else
        {
            for (i=0; i<(uint8)MISFDET_NUMCYLENG_SC; i++)
            {
#if(SY_NG < 2)
                if( DFES_DFCClrRequest(DSM_DFCArray(DFC_MDCyl,i)) )
#else
                if( DFES_DFCClrRequest(DSM_DFCArray(DFC_MDBZCyl,i)) ||
                     DFES_DFCClrRequest(DSM_DFCArray(DFC_MDGCyl,i)))
#endif
                {
                    b_ClrReq = TRUE;
                    break;
                }
            }
        }
        if(b_ClrReq)
        {
			SET_B_ClrReq_syn;
		}
    }
}
#define STOP_SECTION_Task_rfcmclr
#include "pragma.h"

#define START_SECTION_Task_rsyn
#include "pragma.h"
static void reset_syn(void)
{
	uint8 i;
    CLR_B_ClrReq_syn;
    flgmdetyp = 0u;
    for (i=0; i<(uint8)MISFDET_NUMCYLENG_SC; i++)
    {
        flgmdetypCyl[i] = 0u;
    }
    MisfDet_stCylErr = 0u;
/* ----------------------   100_obd_kat_stat   ------------------------ */
    resetKat();                                       /* 100 / fcmclr_1 */
    resetFuelCutoff();                                /* 110 / fcmclr_1 */
    CLR_MisfDet_stCatDmg;
/* ----------------------   200_obd_abg_stat   ------------------------ */
    ivzabg_w = 0u;                                     /* 200 / fcmclr_1 */
    abgivctr = 0u;
    fzabgs_w = 0u;
    fivzabg  = 0u;
    for (i=0; i<(uint8)MISFDET_NUMCYLENG_SC; i++)
    {
        fzabgzyl_w[i] = 0u;
    }
    CLR_MisfDet_stExhDmg;
#if(SY_NG > 1)
    ivzabgCng_w = 0u;
    abgivctrCng = 0u;
    fzabgsCng_w = 0u;
    fivzabgCng  = 0u;
    for (i=0; i<(uint8)MISFDET_NUMCYLENG_SC; i++)
    {
        fzabgzylCng_w[i] = 0u;
    }
#endif
#if(SY_HMB > 0)
    vzivabg_w  = 0u;
    fzabgshm_w = 0u;
#endif
/* ----------------------      400_arv_stat    ------------------------ */
    fzarv_w  = 0u;
    ivzarv_w = 0u;

#if(ECUNUM_SY > 1)
    CLR_B_mdarvt;
    if (!GET_B_masterhw)
#endif
    {
        CLR_B_mdarv;
    }
    CLR_B_mdarvdmd;
/* ----------------------   500_sim_cond_heal  ------------------------ */
#if(SY_DMDHSC > 0)
    afnmn   = MAXBYTE;
    afnmx   = 0u;
    afmimn  = MAXBYTE;
    afmimx  = 0u;
#endif
#if(SY_DMDHSC > 2)
    afnmn_w = MAXWORD;
    afnmx_w = 0u;
    fzabgwin_w = 0u;
    ivzwin_w   = 0u;
    SET_B_healend;
    CLR_B_scwinok;
#if(SY_HMB > 0)
    vzivwin_w  = 0u;
#endif
#endif
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

/************************************************************************/

#define START_SECTION_Task_rsyn
#include "pragma.h"
static void abgStat(uint16* p_ivzabgw, uint8* p_abgivctr, uint16* p_fzabgsw, uint8* p_fivzabg, uint16* p_fzabgzylw)
{
    uint8 i;
    (*p_ivzabgw)++;                                         /* 200 / syn */
    if(GET_B_cntmde)                                        /* 201 / syn */
    {
        (*p_fzabgsw)++;
        p_fzabgzylw[zzyllfb]++;
    }
#if (SY_DMDPAT == 3)
    if (zzyllfb == 0)
    {
        (*p_fzabgsw) += MisfDet_nrMisfNoCylId;
    }
#endif    
#if(SY_HMB > 0)
    if(vzivabg_w != 0u)
    {
        fzabgshm_w = (uint16)(( (uint32)(*p_fzabgsw) * (uint32)(*p_ivzabgw) ) /  (uint32)vzivabg_w);
    }
#endif

    /* exhaust gas interval end */
    if( (*p_ivzabgw) >= IVABGMX )                           /* 202 / syn */
    {
        if( GET_B_ivzabg1 && !GETBIT_B(CWDMDE,1) )   /* first emission IV for US */
        {
          #if(!((MISFDET_VAR_SY == 1) || (MISFDET_VAR_SY == 289)))
            if( _FZABGS_ > ((GET_B_kh1i) ? AHEAGWSK : AHEAGWS))
          #else
            if( _FZABGS_ > (uint16)(((uint32)((GET_B_kh1i) ? AHEAGWSK : AHEAGWS) * (uint32)KL_KLAHEAGWTFAK)>>5u))
          #endif
            {
                reportDfcmdSetAf();
                SETBIT_B(flgmdetyp,BITPOS_EXHSTR);
                reportAbgCylErr(p_fzabgsw, p_fzabgzylw);
				SET_MisfDet_stExhDmg;
            }
			else
			{
				CLR_MisfDet_stExhDmg;
			}
        }else
        {
            if( _FZABGS_ > _AHEAGW_) /* exhaust gas interval passed with number of misfires above threshold */
            {
                (*p_fivzabg) = add_U8U8_U8((*p_fivzabg),1u);
                if((*p_fivzabg) >= NO_OF_EXHAUST_IV)
                {
                    reportDfcmdSetAf();
                    SETBIT_B(flgmdetyp,BITPOS_EXH);
                    reportAbgCylErr(p_fzabgsw, p_fzabgzylw);
                }
				SET_MisfDet_stExhDmg;
            }
			else
			{
				CLR_MisfDet_stExhDmg;
			}
        }
        (*p_abgivctr) = add_U8U8_U8((*p_abgivctr), 1u);
        /* report OK to DSM if 1 or 4 exhaust intervals have past and no error has been set */
        if( (  GETBIT_B(CWDMDE,1) ? ((*p_abgivctr) == NO_OF_EXHAUST_IV) : ((*p_abgivctr) == 1) ) )
        {
            if(DSM_GetSFCTst(DSM_GetCheckStatus(_DFC_MD_actMode_)) != DSM_TST_READY)
            {
                DSM_RepCheck(_DFC_MD_actMode_, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
                SETBIT_B(flgmdetyp,BITPOS_HEAL);
            }
            for (i=0; i<(uint8)MISFDET_NUMCYLENG_SC; i++)
            {
                if(DSM_GetSFCTst(DSM_GetCheckStatus(DSM_DFCArray(_DFC_MDCyl_actMode_, i))) != DSM_TST_READY)
                {
                    DSM_RepCheck(DSM_DFCArray(_DFC_MDCyl_actMode_, i), DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
                    SETBIT_B(flgmdetypCyl[i],BITPOS_HEAL);
                }
            }
        }
         /*  reset counters and bits at interval end */
        (*p_ivzabgw) = 0u;
        (*p_fzabgsw) = 0u;
        for (i=0; i<(uint8)MISFDET_NUMCYLENG_SC; i++)
        {
            p_fzabgzylw[i] = 0u;
        }
#if(SY_HMB > 0)
        vzivabg_w = 0u;
        fzabgshm_w = 0u;
#endif
#if(SY_SCH > 0)
        SET_B_abgien_syn;
#endif
        CLR_B_ivzabg1;
        CLR_B_kh1i;
    }   /* if((*p_ivzabgw) >= IVABGMX) */
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

#define START_SECTION_Task_rsyn
#include "pragma.h"
static void reportDfcmdSetAf(void)
{
    DSM_RepCheck(_DFC_MD_actMode_, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0u);
    DSM_SetTrigger(bbsp1_17);
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"


#define START_SECTION_Task_rsyn
#include "pragma.h"
static void reportAbgCylErr(uint16 const *p_reFzabgs_w, uint16 const *p_reFzabgzyl_w)
{
    if((Epm_stSync == EPM_CAS_SYNC)||(Epm_stSync == EPM_FULL_SYNC))
    {
        uint8 i;
        uint16 fzabg_rate;
        fzabg_rate = mul_R16_U16U16_U16((*p_reFzabgs_w), MISFRATE);
        for (i=0; i<(uint8)MISFDET_NUMCYLENG_SC; i++)
        {
            if(p_reFzabgzyl_w[i] >= fzabg_rate)   /* report cyl err to DSM */
            {
                DSM_RepCheck(DSM_DFCArray(_DFC_MDCyl_actMode_,i), DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0u);
				SETBIT_W(MisfDet_stCylErr, i);
                if(GETBIT_B(flgmdetyp,BITPOS_EXHSTR))
                {
                    SETBIT_B(flgmdetypCyl[i],BITPOS_EXHSTR);
                }
                if(GETBIT_B(flgmdetyp,BITPOS_EXH))
                {
                    SETBIT_B(flgmdetypCyl[i],BITPOS_EXH);
                }
                SETBIT_W(MisfDet_stCylErrExhCurr, i);
            }
            else
            {
                CLRBIT_W(MisfDet_stCylErrExhCurr, i);
            }
        }
    }
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

#define START_SECTION_Task_rsyn
#include "pragma.h"
static void resetKat(void)
{
    uint8 i;
    ivzkat_w = 0u;
    for (i=0; i<(uint8)MISFDET_NUMCYLENG_SC; i++)
    {
        fzkatzyl_w[i] = 0u;
    }
    for (i=0; i<(uint8)TOTALNUMEXHBNK_SY; i++)
    {
        fzkatsb_w[i] = 0u;
    }
    MisfDet_cntrMisfCatNotWght = 0u;
    CLR_B_katerr;
    flgkaterr_w  = 0u;
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

#define START_SECTION_Task_r200ms
#include "pragma.h"
static uint32 cnt_ones(uint32 in)    /* count number of set bits in Word */
{
    uint32 num_ones = 0;

    while(in != 0UL)
    {
        num_ones += (in & 1UL);
        in >>= 1UL;
    }
    return (num_ones);
}
#define STOP_SECTION_Task_r200ms
#include "pragma.h"

#define START_SECTION_Task_r200ms
#include "pragma.h"
static void resetFuelCutoff(void)
{
    uint32 i;
#if ((SY_NG < 2) && (SY_GDIPFI == 0))
    flgtiab = 0u;
#endif
    flgtiabmil_w = 0u;
#if (SY_GDIPFI == 0)
    flgtiabmd_w = 0u;
#endif
#if(ECUNUM_SY > 1)
    flgtiabt = 0u;
#endif
    for (i=0; i<(uint8)TOTALNUMEXHBNK_SY; i++)
    {
        azycntb[i] = 0u;
    }
    for (i=0; i<MISFDET_NUMCYLENG_SC; i++)
    {
        aintzyl[i] = 0u;
    }
    flgaintzyl_w = 0u;

#if(SY_NG > 1)
    flgtiabBz = 0u;
    flgtiabCng = 0u;
    azycntbCng[0] = 0u;
  #if (EXHBNKNUM_SY == 2)
    azycntbCng[1] = 0u;
  #endif
#endif
}
#define STOP_SECTION_Task_r200ms
#include "pragma.h"
/************************************************************************/
