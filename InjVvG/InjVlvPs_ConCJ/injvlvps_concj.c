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

#include PROJECT_H
#include "ivgdips.h"
#include "injvlvps_concj_priv.h"
#include "injvlvps_concj_dat.h"
#include "injvlvps_concj_auto_conf.h"

/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

#ifndef INJVLV_CRNTPRFLMOD_SY
#error >>>> 'INJVLV_CRNTPRFLMOD_SY' not defined!
#endif

#ifndef INJVLV_ENDC_SY
#error >>>> 'INJVLV_ENDC_SY' not defined!
#endif

#ifndef ECU_GENR_SY
#error >>>> 'ECU_GENR_SY' not defined!
#endif

#ifndef SY_DHDEVOE
#error >>>> 'SY_DHDEVOE' not defined!
#endif

#ifndef NUMCYLMAX_SY
#error >>>> 'NUMCYLMAX_SY' not defined!
#endif

/************************************************************************/
/*                              MDG1                                    */
/************************************************************************/
#if (ECU_GENR_SY == 6)      /* MDGC1 */

typedef rba_IoExtFscInjS_xDatasetHex_tst FscInjS_xDatasetHex_t;

#endif

#if (MDG1MSGCNCPT_SC>0)     /* MDG1 Message Concept */
#define     BSTARTEND   GET_EngStrt_bStrtEnd
#define     BINJVLVBCD  GET_B_invlvbcd_msg
#define     BINJVLVHPR  GET_B_invlvhpr_msg
#if (INJVLV_CRNTPRFLMOD_SY == 1)    /* Mode "very high pressure" */
#define     BINJVLVVHP  GET_B_invlvvhp_msg
#endif
#if (INJVLV_ENDC_SY == 1)
#define     BINJRELAYON B_injron_msg
#endif
#else
#define     BSTARTEND   GET_B_stend
#define     BINJVLVBCD  GET_B_invlvbcd
#define     BINJVLVHPR  GET_B_invlvhpr
#if (INJVLV_CRNTPRFLMOD_SY == 1)    /* Mode "very high pressure" */
#define     BINJVLVVHP  GET_B_invlvvhp
#endif
#if (INJVLV_ENDC_SY == 1)
#define     BINJRELAYON B_injron
#endif
#endif

/************************************************************************/
/*                          Process Prototypes                          */
/************************************************************************/
void   InjVlvPs_ConCJ_Proc_Ini(void);
void   InjVlvPs_ConCJ_Proc_10ms(void);

/************************************************************************/
/*                              Prototypen                              */
/************************************************************************/
static bool   InjVlvPs_ConCJ_ICSetDset(uint8 temp_InjDset_u8, const FscInjS_xDatasetPhys_t* temp_InjDset_sp);
static bool   InjVlvPs_ConCJ_ICGetDset(uint8 temp_InjDset_u8, const FscInjS_xDatasetPhys_t* temp_InjDset_sp);
static bool   InjVlvPs_ConCJ_ICInitDSet(uint8 temp_InjDset_u8, const FscInjS_xDatasetPhys_t* temp_InjDset_sp);

static void   InjVlvPs_ConCJ_ICGetData(void);
static bool   InjVlvPs_ConCJ_ICCheckData(void);

static uint8  InjVlvPs_ConCJ_GetOperatingPoint (uint8 cyl);
static uint32 InjVlvPs_ConCJ_GetParSentenceAssign(void);
static FscInjS_xDatasetPhys_t InjVlvPs_ConCJ_Inj_GetDesDset(uint8 Inj_DsetSel_u8);
static InjVlvPs_Dcdc_Dset_t InjVlvPs_ConCJ_Dcdc_GetDesDset(uint8 Dcdc_DsetSel_u8);

static  void    InjVlvPs_ConCJ_CylInfoInin(void);

/************************************************************************/
/*                     Module Internal Definitions                      */
/************************************************************************/

/* State ueber auszulesende Daten aus IC */
static InjVlvPs_State_GetData_t  InjVlvPs_ICGetDataState;

/* Datensatz mit aktuellen Einspritz-Stromparameter aus IC */
static FscInjS_xDatasetPhys_t  InjVlvPs_IC_Curr_Dset_s;


/**********************************************************************************************/
/* Dienste und Prozesse                                                                       */
/**********************************************************************************************/


/**********************************************************************************************/
/* InjVlvPs_ConCJ_ICSetDset                                                                   */
/* Sendet einen Datensatz an den Endstufen-IC und gibt einen Uebertragungsstatus zurueck      */
/* Uebergabeparameter: Datensatznummer, Quelladresse des zu schreibenden Datensatzes          */
/* Rueckgabewert:      TRUE/FALSE Ergebnis: Anforderung erfolgreich                           */
/**********************************************************************************************/

static bool   InjVlvPs_ConCJ_ICSetDset(uint8 temp_InjDset_u8, const FscInjS_xDatasetPhys_t* temp_InjDset_sp)
{
    bool    temp_return_b = 0;

    switch(temp_InjDset_u8)
    {

        case 0:     /* Datensatz 0 schreiben */
            temp_return_b = (bool) Fsc_CmplxSetDSet(INJ_DSET_0, temp_InjDset_sp);
            break;

        case 1:     /* Datensatz 1 schreiben */
            temp_return_b = (bool) Fsc_CmplxSetDSet(INJ_DSET_1, temp_InjDset_sp);
            break;

        case 2:     /* Datensatz 2 schreiben */
            temp_return_b = (bool) Fsc_CmplxSetDSet(INJ_DSET_2, temp_InjDset_sp);
            break;

        case 3:     /* Datensatz 3 schreiben */
            temp_return_b = (bool) Fsc_CmplxSetDSet(INJ_DSET_3, temp_InjDset_sp);
            break;

        default:
            break;

    } /* switch(temp_InjDset_u8) */

    return(temp_return_b);

} /* InjVlvPs_ConCJ_ICSetDset */


/**********************************************************************************************/
/* InjVlvPs_ConCJ_ICGetDset                                                                   */
/* Fordert einen Datensatz aus dem Endstufen-IC an und gibt einen Uebertragungsstatus zurueck */
/* Uebergabeparameter: Datensatznummer, Zieladresse des ausgelesenen Datensatzes              */
/* Rueckgabewert:      TRUE/FALSE Ergebnis: Anforderung erfolgreich                           */
/**********************************************************************************************/

static bool   InjVlvPs_ConCJ_ICGetDset(uint8 temp_InjDset_u8, const FscInjS_xDatasetPhys_t* temp_InjDset_sp)
{
    bool    temp_return_b = 0;

    switch(temp_InjDset_u8)
    {

        case 0:     /* Datensatz 0 auslesen */
            temp_return_b = (bool) Fsc_CmplxGetDSet(INJ_DSET_0, temp_InjDset_sp);
            break;

        case 1:     /* Datensatz 1 auslesen */
            temp_return_b = (bool) Fsc_CmplxGetDSet(INJ_DSET_1, temp_InjDset_sp);
            break;

        case 2:     /* Datensatz 2 auslesen */
            temp_return_b = (bool) Fsc_CmplxGetDSet(INJ_DSET_2, temp_InjDset_sp);
            break;

        case 3:     /* Datensatz 3 auslesen */
            temp_return_b = (bool) Fsc_CmplxGetDSet(INJ_DSET_3, temp_InjDset_sp);
            break;

        default:
            break;

    } /* switch(temp_InjDset_u8) */

    return(temp_return_b);

} /* InjVlvPs_ConCJ_ICGetDset */


/**********************************************************************************************/
/* InjVlvPs_ConCJ_ICInitDSet                                                                  */
/* Uebergibt den entsprechenden Parametersatz als Endstufen-Initalwert an die HWE.            */
/* Uebergabeparameter: Datensatznummer, Quelladresse des Datensatzes                          */
/* Rueckgabewert:      TRUE/FALSE Ergebnis: Anforderung erfolgreich                           */
/**********************************************************************************************/

static bool InjVlvPs_ConCJ_ICInitDSet(uint8 temp_InjDset_u8, const FscInjS_xDatasetPhys_t* temp_InjDset_sp)
{
    bool temp_return_b = 0;

    switch(temp_InjDset_u8)
    {
        case 0:     /* Datensatz 0 initialisieren */
            temp_return_b = (bool) Fsc_CmplxInitDSet(INJ_DSET_0, temp_InjDset_sp);
            break;

        case 1:     /* Datensatz 1 initialisieren */
            temp_return_b = (bool) Fsc_CmplxInitDSet(INJ_DSET_1, temp_InjDset_sp);
            break;

        case 2:     /* Datensatz 2 initialisieren */
            temp_return_b = (bool) Fsc_CmplxInitDSet(INJ_DSET_2, temp_InjDset_sp);
            break;

        case 3:     /* Datensatz 3 initialisieren */
            temp_return_b = (bool) Fsc_CmplxInitDSet(INJ_DSET_3, temp_InjDset_sp);
            break;

        default:
            break;

    } /* switch(temp_InjDset_u8) */

    return(temp_return_b);

} /* InjVlvPs_ConCJ_ICInitDSet */


/**********************************************************************************************/
/* InjVlvPs_ConCJ_ICGetData                                                                   */
/* Fordert verschiedene Daten aus dem IC an, abhaengig vom aktuellen Auslese-Schritt bzw.     */
/* Zustand InjVlvPs_ICGetDataState.                                                           */
/* Es wird ein globales Flag gesetz, ob die Anforderung erfolgreich war.                      */
/**********************************************************************************************/

static void   InjVlvPs_ConCJ_ICGetData(void)
{
    switch(InjVlvPs_ICGetDataState)
    {
        case INJVLVPS_STATE_GETDSET:
            InjVlvPs_ICGetDataFbk_b = InjVlvPs_ConCJ_ICGetDset(InjVlvPs_ICGetData_Dset_u8, &InjVlvPs_IC_Curr_Dset_s);
            break;

        case INJVLVPS_STATE_GETDSETSEL:
            InjVlvPs_ICGetDataFbk_b = (bool) Fsc_CmplxGetVar(INJ_DSETSEL, &InjVlvPs_IC_Curr_DSetSel);
            break;

        case INJVLVPS_STATE_GETDCDCCHRGCURL:
            InjVlvPs_ICGetDataFbk_b = (bool) Fsc_CmplxGetVar(DCDC_CHRGCURRL, &InjVlvPs_IC_Curr_iDcdcChrgL_s32);
            break;

        case INJVLVPS_STATE_GETDCDCCHRGCURH:
            InjVlvPs_ICGetDataFbk_b = (bool) Fsc_CmplxGetVar(DCDC_CHRGCURRH, &InjVlvPs_IC_Curr_iDcdcChrgH_s32);
            break;

        case INJVLVPS_STATE_GETDCDCSETPNTVOLT:
            InjVlvPs_ICGetDataFbk_b = (bool) Fsc_CmplxGetVar(DCDC_SETPNTVOLT, &InjVlvPs_IC_Curr_uDcdcSp_s32);
            break;

        default:
            break;

    } /* switch(InjVlvPs_ICGetDataState) */

} /* InjVlvPs_ConCJ_ICGetData */


/**********************************************************************************************/
/* InjVlvPs_ConCJ_ICCheckData                                                                 */
/* Ueberprueft, ob die aus dem IC zurueckgelesenen Daten korrekt sind und gibt einen          */
/* Fehlerstatus zurueck                                                                       */
/* Uebergabeparameter: ---                                                                    */
/* Rueckgabewert:      TRUE/FALSE Ergebnis: Abgleich fehlerhaft                               */
/**********************************************************************************************/

static bool InjVlvPs_ConCJ_ICCheckData(void)
{
    bool                    dummy_b;
    bool                    temp_return_value_b;    /* Rueckgabewert */
    FscInjS_xDatasetPhys_t  temp_InjDset_s;         /* Soll-Parametersatz */
    InjVlvPs_Dcdc_Dset_t    temp_Dcdc_DsetPhys_s;   /* Dcdc desired charge currents */

    temp_return_value_b = FALSE;

    switch(InjVlvPs_ICGetDataState)
    {
        case INJVLVPS_STATE_GETDSET:

            /* Soll-Parametersatz ermitteln */
            temp_InjDset_s = InjVlvPs_ConCJ_Inj_GetDesDset(InjVlvPs_ICGetData_Dset_u8);

            /* If the diff. between current and requested Parameter-set is out of tolerances,... */
            if ((SrvB_AbsDiff_S32S32_U32(InjVlvPs_IC_Curr_Dset_s.iBoostMin_s32, temp_InjDset_s.iBoostMin_s32)
                    > Fsc_CmplxGetConfig(INJ_IBOOSTMIN_TOLR))
                    || (SrvB_AbsDiff_S32S32_U32(InjVlvPs_IC_Curr_Dset_s.iBoostMax_s32, temp_InjDset_s.iBoostMax_s32)
                            > Fsc_CmplxGetConfig(INJ_IBOOSTMAX_TOLR))
                    || (SrvB_AbsDiff_S32S32_U32(InjVlvPs_IC_Curr_Dset_s.iPullMin_s32, temp_InjDset_s.iPullMin_s32)
                            > Fsc_CmplxGetConfig(INJ_IPULLMIN_TOLR))
                    || (SrvB_AbsDiff_S32S32_U32(InjVlvPs_IC_Curr_Dset_s.iPullMax_s32, temp_InjDset_s.iPullMax_s32)
                            > Fsc_CmplxGetConfig(INJ_IPULLMAX_TOLR))
                    || (SrvB_AbsDiff_S32S32_U32(InjVlvPs_IC_Curr_Dset_s.iHoldMin_s32, temp_InjDset_s.iHoldMin_s32)
                            > Fsc_CmplxGetConfig(INJ_IHOLDMIN_TOLR))
                    || (SrvB_AbsDiff_S32S32_U32(InjVlvPs_IC_Curr_Dset_s.iHoldMax_s32, temp_InjDset_s.iHoldMax_s32)
                            > Fsc_CmplxGetConfig(INJ_IHOLDMAX_TOLR))
                    || (SrvB_AbsDiff_U32U32_U32(InjVlvPs_IC_Curr_Dset_s.tiBoost_u32, temp_InjDset_s.tiBoost_u32)
                            > Fsc_CmplxGetConfig(INJ_TIBOOST_TOLR))
                    || (SrvB_AbsDiff_U32U32_U32(InjVlvPs_IC_Curr_Dset_s.tiPull_u32, temp_InjDset_s.tiPull_u32)
                            > Fsc_CmplxGetConfig(INJ_TIPULL_TOLR))
                    || (InjVlvPs_IC_Curr_Dset_s.numBoost_u8 != temp_InjDset_s.numBoost_u8))
            {
                /* ...dann liegt  ein Konfigurationsfehler vor */
                temp_return_value_b = TRUE;

                /* Soll-Datensatz an Endstufe uebertragen */
                dummy_b = InjVlvPs_ConCJ_ICSetDset(InjVlvPs_ICGetData_Dset_u8, &temp_InjDset_s);
            }
            /* naechsten State setzen */
            InjVlvPs_ICGetDataState = INJVLVPS_STATE_GETDSETSEL;
            break;


        case INJVLVPS_STATE_GETDSETSEL:

            if( (INJVLVPS_CURRDSETSEL_MSK & (uint32)InjVlvPs_IC_Curr_DSetSel) != ParSentenceAssign_u32 )
            {
                /* ...dann liegt  ein Konfigurationsfehler vor */
                temp_return_value_b = TRUE;

                /* neue Zylinder-Parametersatz-Zuordnung an Endstufe melden */
#if (ECU_GENR_SY == 6)    /* MDGC1 */
                dummy_b = (bool) Fsc_CmplxSetVar(INJ_DSETSEL, (sint32)InjVlvPs_Curr_DSetSel_u32);
#else     /* other ECU generations (Mx17, EDC17, ...) */
                dummy_b = (bool) Fsc_CmplxSetVar(INJ_DSETSEL, InjVlvPs_Curr_DSetSel_u32);
#endif
            }
            /* naechsten State setzen */
            InjVlvPs_ICGetDataState = INJVLVPS_STATE_GETDCDCCHRGCURL;
            break;


        case INJVLVPS_STATE_GETDCDCCHRGCURL:

            /* Get requested Parameter-set */
            temp_Dcdc_DsetPhys_s = InjVlvPs_ConCJ_Dcdc_GetDesDset((uint8)ParSentenceAssign_u32);

            /* If the diff. between current and requested Parameter-set is out of tolerances,... */
            if (SrvB_AbsDiff_S32S32_U32(InjVlvPs_IC_Curr_iDcdcChrgL_s32, temp_Dcdc_DsetPhys_s.iDcdcChrgMin_s32)
                    > Fsc_CmplxGetConfig(DCDC_CHRGCURRL_TOLR))
            {
                /* ...dann liegt  ein Konfigurationsfehler vor, */
                temp_return_value_b = TRUE;

                /* then send the desired upper threshold for DCDC charge current to powerstage again */
                dummy_b = (bool) Fsc_CmplxSetVar(DCDC_CHRGCURRL, temp_Dcdc_DsetPhys_s.iDcdcChrgMin_s32);
            }
            /* naechsten State setzen */
            InjVlvPs_ICGetDataState = INJVLVPS_STATE_GETDCDCCHRGCURH;
            break;


        case INJVLVPS_STATE_GETDCDCCHRGCURH:

            /* Get requested Parameter-set */
            temp_Dcdc_DsetPhys_s = InjVlvPs_ConCJ_Dcdc_GetDesDset((uint8)ParSentenceAssign_u32);

            /* If the diff. between current and requested Parameter-set is out of tolerances,... */
            if (SrvB_AbsDiff_S32S32_U32(InjVlvPs_IC_Curr_iDcdcChrgH_s32, temp_Dcdc_DsetPhys_s.iDcdcChrgMax_s32)
                    > Fsc_CmplxGetConfig(DCDC_CHRGCURRH_TOLR))
            {
                /* ...dann liegt  ein Konfigurationsfehler vor, */
                temp_return_value_b = TRUE;

                /* then send the desired upper threshold for DCDC charge current to powerstage again */
                dummy_b = (bool) Fsc_CmplxSetVar(DCDC_CHRGCURRH, temp_Dcdc_DsetPhys_s.iDcdcChrgMax_s32);
            }
            /* naechsten State setzen */
            InjVlvPs_ICGetDataState = INJVLVPS_STATE_GETDCDCSETPNTVOLT;
            break;


        case INJVLVPS_STATE_GETDCDCSETPNTVOLT:

            /* If the diff. between current and requested Parameter-set is out of tolerances,... */
            if (SrvB_AbsDiff_S32S32_U32(InjVlvPs_IC_Curr_uDcdcSp_s32, (sint32) (InjVlvPs_DCDC_SETPNTVOLT_C * 100))
                    > Fsc_CmplxGetConfig(DCDC_SETPNTVOLT_TOLR))
            {
                /* ...dann liegt  ein Konfigurationsfehler vor, */
                temp_return_value_b = TRUE;

                /* then send desired booster voltage to powerstage again */
                dummy_b = (bool) Fsc_CmplxSetVar(DCDC_SETPNTVOLT, InjVlvPs_DCDC_SETPNTVOLT_C * 100);
            }
            /* naechsten State setzen */
            InjVlvPs_ICGetDataState = INJVLVPS_STATE_GETDSET;
            break;


        default:
            break;
    }

    return(temp_return_value_b);

} /* InjVlvPs_ConCJ_ICCheckData */


/**********************************************************************************************/
/* InjVlvPs_ConCJ_GetOperatingPoint                                                           */
/* Ermittelt aus verschiedenen Informationen den aktuellen Betriebspunkt des uebergebenen     */
/* Zylinders und das dazu erforderliche Stromprofil.                                          */
/* Uebergabeparameter: Zylindernummer                                                         */
/* Rueckgabewert:      Index des entsprechenden Stromprofils                                  */
/**********************************************************************************************/

static uint8 InjVlvPs_ConCJ_GetOperatingPoint(uint8 cyl)
{
    uint8   operatingpoint_u8 = 0u;
    uint8   temp_cyl_u8;
    bool    temp_B_invlvbcd;
    bool    temp_B_invlvvhp = 0u;

    temp_cyl_u8 = cyl;
    temp_B_invlvbcd = BINJVLVBCD;
#if (INJVLV_CRNTPRFLMOD_SY == 1)    /* Mode "very high pressure" */
    temp_B_invlvvhp = BINJVLVVHP;
#endif

    if (    (BSTARTEND)
        && (!BINJVLVHPR)
        && (!temp_B_invlvbcd)
        && (!temp_B_invlvvhp) )
    {
        operatingpoint_u8 = 1u;      /* Default */
    }
    else if ( (temp_B_invlvbcd)
           || (temp_B_invlvvhp) )
    {
        operatingpoint_u8 = 2u;      /* Fehlerfall Vollfoerderung */
    }
    else
    {
        operatingpoint_u8 = 0u;      /* sonst */
    }

    /* Betriebspunkt zurueck geben */
	return (operatingpoint_u8);

} /* InjVlvPs_ConCJ_GetOperatingPoint */


/**********************************************************************************************/
/* InjVlvPs_ConCJ_GetParSentenceAssign                                                        */
/* Ermittelt fuer jeden Zylinder den erforderlichen Parametersatz und gibt diese              */
/* Zylinder-Parametersatz-Zuordnung zurueck.                                                  */
/* Uebergabeparameter: ---                                                                    */
/* Rueckgabewert:      Zylinder-Parametersatz-Zuordnung                                       */
/**********************************************************************************************/

static uint32 InjVlvPs_ConCJ_GetParSentenceAssign(void)
{
    uint8  temp_ctCyl_u8;
    uint32 temp_ParSentence_u32;
    uint32 ParSentenceAssignLok_u32 = 0u;

    for (temp_ctCyl_u8 = 0u; temp_ctCyl_u8 < Epm_numCyl; temp_ctCyl_u8++)
    {
        /* Betriebspunkt des aktuellen Zylinders ermitteln */
        temp_ParSentence_u32   = (uint32)InjVlvPs_ConCJ_GetOperatingPoint(temp_ctCyl_u8);
        /* Zylinder-Parametersatz-Zuordnung um neue Information erweitern */
        ParSentenceAssignLok_u32 |= (temp_ParSentence_u32  << ( 4 * temp_ctCyl_u8 ) );
    }

    /* Zylinder-Parametersatz-Zuordnung zurueck geben */
    return (ParSentenceAssignLok_u32);

} /* InjVlvPs_ConCJ_GetParSentenceAssign */


/**********************************************************************************************/
/* InjVlvPs_ConCJ_Inj_GetDesDset                                                              */
/* Stellt den angeforderten Einspritz-Datensatz zusammen und gibt den Datensatz-Struct zurueck*/
/* Uebergabeparameter: Datensatz-Nummer                                                       */
/* Rueckgabewert:      entsprechende Datensatz-Struktur                                       */
/**********************************************************************************************/

static FscInjS_xDatasetPhys_t InjVlvPs_ConCJ_Inj_GetDesDset(uint8 Inj_DsetSel_u8)
{
    FscInjS_xDatasetPhys_t  temp_Inj_DsetPhys_s;

    switch(Inj_DsetSel_u8)
    {
        case 0:     /* Einspritz-Datensatz 0 zusammenstellen */
            temp_Inj_DsetPhys_s.iBoostMin_s32 = InjVlvPs_Dset0_iBoost_min_C;
            temp_Inj_DsetPhys_s.iBoostMax_s32 = InjVlvPs_Dset0_iBoost_max_C;
            temp_Inj_DsetPhys_s.iPullMin_s32  = InjVlvPs_Dset0_iPull_min_C;
            temp_Inj_DsetPhys_s.iPullMax_s32  = InjVlvPs_Dset0_iPull_max_C;
            temp_Inj_DsetPhys_s.iHoldMin_s32  = InjVlvPs_Dset0_iHold_min_C;
            temp_Inj_DsetPhys_s.iHoldMax_s32  = InjVlvPs_Dset0_iHold_max_C;
            temp_Inj_DsetPhys_s.tiBoost_u32   = InjVlvPs_Dset0_tiBoost_C * 1000; /* us to ns */
            temp_Inj_DsetPhys_s.tiPull_u32    = InjVlvPs_Dset0_tiPull_C  * 1000; /* us to ns */
            temp_Inj_DsetPhys_s.numBoost_u8   = InjVlvPs_Dset0_numBoosts_C;
            break;

#if (INJVLVPS_NUM_DSET > 1)
        case 1:     /* Einspritz-Datensatz 1 zusammenstellen */
            temp_Inj_DsetPhys_s.iBoostMin_s32 = InjVlvPs_Dset1_iBoost_min_C;
            temp_Inj_DsetPhys_s.iBoostMax_s32 = InjVlvPs_Dset1_iBoost_max_C;
            temp_Inj_DsetPhys_s.iPullMin_s32  = InjVlvPs_Dset1_iPull_min_C;
            temp_Inj_DsetPhys_s.iPullMax_s32  = InjVlvPs_Dset1_iPull_max_C;
            temp_Inj_DsetPhys_s.iHoldMin_s32  = InjVlvPs_Dset1_iHold_min_C;
            temp_Inj_DsetPhys_s.iHoldMax_s32  = InjVlvPs_Dset1_iHold_max_C;
            temp_Inj_DsetPhys_s.tiBoost_u32   = InjVlvPs_Dset1_tiBoost_C * 1000; /* us to ns */
            temp_Inj_DsetPhys_s.tiPull_u32    = InjVlvPs_Dset1_tiPull_C  * 1000; /* us to ns */
            temp_Inj_DsetPhys_s.numBoost_u8   = InjVlvPs_Dset1_numBoosts_C;
            break;
#endif
#if (INJVLVPS_NUM_DSET > 2)
        case 2:     /* Einspritz-Datensatz 2 zusammenstellen */
            temp_Inj_DsetPhys_s.iBoostMin_s32 = InjVlvPs_Dset2_iBoost_min_C;
            temp_Inj_DsetPhys_s.iBoostMax_s32 = InjVlvPs_Dset2_iBoost_max_C;
            temp_Inj_DsetPhys_s.iPullMin_s32  = InjVlvPs_Dset2_iPull_min_C;
            temp_Inj_DsetPhys_s.iPullMax_s32  = InjVlvPs_Dset2_iPull_max_C;
            temp_Inj_DsetPhys_s.iHoldMin_s32  = InjVlvPs_Dset2_iHold_min_C;
            temp_Inj_DsetPhys_s.iHoldMax_s32  = InjVlvPs_Dset2_iHold_max_C;
            temp_Inj_DsetPhys_s.tiBoost_u32   = InjVlvPs_Dset2_tiBoost_C * 1000; /* us to ns */
            temp_Inj_DsetPhys_s.tiPull_u32    = InjVlvPs_Dset2_tiPull_C  * 1000; /* us to ns */
            temp_Inj_DsetPhys_s.numBoost_u8   = InjVlvPs_Dset2_numBoosts_C;
            break;
#endif
#if (INJVLVPS_NUM_DSET > 3)
        case 3:     /* Einspritz-Datensatz 3 zusammenstellen */
            temp_Inj_DsetPhys_s.iBoostMin_s32 = InjVlvPs_Dset3_iBoost_min_C;
            temp_Inj_DsetPhys_s.iBoostMax_s32 = InjVlvPs_Dset3_iBoost_max_C;
            temp_Inj_DsetPhys_s.iPullMin_s32  = InjVlvPs_Dset3_iPull_min_C;
            temp_Inj_DsetPhys_s.iPullMax_s32  = InjVlvPs_Dset3_iPull_max_C;
            temp_Inj_DsetPhys_s.iHoldMin_s32  = InjVlvPs_Dset3_iHold_min_C;
            temp_Inj_DsetPhys_s.iHoldMax_s32  = InjVlvPs_Dset3_iHold_max_C;
            temp_Inj_DsetPhys_s.tiBoost_u32   = InjVlvPs_Dset3_tiBoost_C * 1000; /* us to ns */
            temp_Inj_DsetPhys_s.tiPull_u32    = InjVlvPs_Dset3_tiPull_C  * 1000; /* us to ns */
            temp_Inj_DsetPhys_s.numBoost_u8   = InjVlvPs_Dset3_numBoosts_C;
            break;
#endif

        default:
            temp_Inj_DsetPhys_s.iBoostMin_s32 = 0;
            temp_Inj_DsetPhys_s.iBoostMax_s32 = 0;
            temp_Inj_DsetPhys_s.iPullMin_s32  = 0;
            temp_Inj_DsetPhys_s.iPullMax_s32  = 0;
            temp_Inj_DsetPhys_s.iHoldMin_s32  = 0;
            temp_Inj_DsetPhys_s.iHoldMax_s32  = 0;
            temp_Inj_DsetPhys_s.tiBoost_u32   = 0;
            temp_Inj_DsetPhys_s.tiPull_u32    = 0;
            temp_Inj_DsetPhys_s.numBoost_u8   = 0;
            break;

    } /* switch(Inj_DsetSel_u8) */

    return(temp_Inj_DsetPhys_s);

} /* InjVlvPs_ConCJ_Inj_GetDesDset */


/**********************************************************************************************/
/* InjVlvPs_ConCJ_Dcdc_GetDesDset                                                             */
/* Stellt den angeforderten DCDC-Datensatz zusammen und gibt den Datensatz-Struct zurueck.    */
/* Uebergabeparameter: Datensatz-Nummer                                                       */
/* Rueckgabewert:      entsprechende Datensatz-Struktur                                       */
/**********************************************************************************************/

static InjVlvPs_Dcdc_Dset_t InjVlvPs_ConCJ_Dcdc_GetDesDset(uint8 Dcdc_DsetSel_u8)
{
    InjVlvPs_Dcdc_Dset_t temp_Dcdc_DsetPhys_s;

    switch(Dcdc_DsetSel_u8)
    {
        case 0:     /* DCDC-Datensatz 0 zusammenstellen */
            temp_Dcdc_DsetPhys_s.iDcdcChrgMin_s32 = InjVlvPs_Dset0_iDcdcChrg_min_C;
            temp_Dcdc_DsetPhys_s.iDcdcChrgMax_s32 = InjVlvPs_Dset0_iDcdcChrg_max_C;
            break;

#if (INJVLVPS_NUM_DSET > 1)
        case 1:     /* DCDC-Datensatz 1 zusammenstellen */
            temp_Dcdc_DsetPhys_s.iDcdcChrgMin_s32 = InjVlvPs_Dset1_iDcdcChrg_min_C;
            temp_Dcdc_DsetPhys_s.iDcdcChrgMax_s32 = InjVlvPs_Dset1_iDcdcChrg_max_C;
            break;
#endif
#if (INJVLVPS_NUM_DSET > 2)
        case 2:     /* DCDC-Datensatz 2 zusammenstellen */
            temp_Dcdc_DsetPhys_s.iDcdcChrgMin_s32 = InjVlvPs_Dset2_iDcdcChrg_min_C;
            temp_Dcdc_DsetPhys_s.iDcdcChrgMax_s32 = InjVlvPs_Dset2_iDcdcChrg_max_C;
            break;
#endif
#if (INJVLVPS_NUM_DSET > 3)
        case 3:     /* DCDC-Datensatz 3 zusammenstellen */
            temp_Dcdc_DsetPhys_s.iDcdcChrgMin_s32 = InjVlvPs_Dset3_iDcdcChrg_min_C;
            temp_Dcdc_DsetPhys_s.iDcdcChrgMax_s32 = InjVlvPs_Dset3_iDcdcChrg_max_C;
            break;
#endif

        default:
            temp_Dcdc_DsetPhys_s.iDcdcChrgMin_s32 = 0;
            temp_Dcdc_DsetPhys_s.iDcdcChrgMax_s32 = 0;
            break;

    } /* switch(Dcdc_DsetSel_u8) */

    return (temp_Dcdc_DsetPhys_s);

} /* InjVlvPs_ConCJ_Dcdc_GetDesDset */


#if (SY_DHDEVOE == 1)    /* wenn Funktion DHDEVO aktiviert */
/**********************************************************************************************/
/* InjVlvPs_ConCJ_BnkEnable                                                                   */
/* Dient zum aktivieren und deaktivieren von Einspritzbaenken                .                */
/* Uebergabeparameter: Bitcodiert. Ein gesetztes Bit bedeutet, dass die Bank aktiv sein soll  */
/* Rueckgabewert:      ---                                                                    */
/**********************************************************************************************/

void InjVlvPs_ConCJ_BnkEnable(uint8 bnkact_u8)
{
    uint32 temp_act_state_u32 = 0;
    uint   temp_ctCyl_ui;
    bool   temp_act_val_b;
    bool   dummy_b;

    for(temp_ctCyl_ui=0; temp_ctCyl_ui<Epm_numCyl; temp_ctCyl_ui++)
    {
        /* Abfragen, ob aktueller Zylinder bankabhaengig ein- oder ausgeschalten werden soll,... */
        /* MISRA RULE 10.1 VIOLATION: Argument passed is non enum type when enum expected, and may be out of range --> It's ok here */
        temp_act_val_b = SrvB_GetBitU8_B(bnkact_u8, Fsc_CmplxGetConfigFunc(INJ_BANK_INJ0 + temp_ctCyl_ui) );

        /* Wenn Bank aktiv sein soll */
        if(temp_act_val_b)
        {
            /* Setzen des Aktivitaetsbits des einzelnen Zylinders auf der aktuellen Bank */
            SrvB_SetBitU32(&temp_act_state_u32, temp_ctCyl_ui);
        }

    }
    /* Zylinder-Aktivitaets-Status an Endstufe melden */
    dummy_b = Fsc_CmplxSetVar(INJ_ACT, temp_act_state_u32);

} /* InjVlvPs_ConCJ_BnkEnable */
#endif   /* SY_DHDEVOE == 1 */


/********************************************************************************************/
/* InjVlvPs_ConCJ_CylInfoInin                                                               */
/* Initialisation of all the configuration datas for the powerstage                         */
/* Parameter:       -                                                                       */
/* Return value:    -                                                                       */
/********************************************************************************************/

static void InjVlvPs_ConCJ_CylInfoInin(void)
{
    uint8 ctCyl; /* Index to CYL Number */
    uint8 ctCylCpl;
    uint8 numBnk;

    /* Find out each complementary cylinder */
    for (ctCyl = 0; ctCyl < Epm_numCyl; ctCyl++)
    {
        numBnk = InjVlv_numBnkTDC_CA[ctCyl];
        InjVlvPs_numCplCyl[ctCyl] = -1;

        for (ctCylCpl = 0; ctCylCpl < Epm_numCyl; ctCylCpl++)
        {
            if ((InjVlv_numBnkTDC_CA[ctCylCpl] == numBnk) && (ctCylCpl != ctCyl))
            {
                InjVlvPs_numCplCyl[ctCyl] = (sint8)ctCylCpl;
            }
        }
    }

    /* Initialise the number of banks */
    InjVlvPs_numBnk = 0;

    /* Count the number of assigned banks */
    for (ctCyl = 0; ctCyl < Epm_numCyl; ctCyl++)
    {
        /* A bank is counted if the cylinder has no bank-partner (-1) or if he
         * has a bank-partner with smaller number (to avoid counting twice)  */
        if (InjVlvPs_numCplCyl[ctCyl] < (sint8) ctCyl)
        {
            InjVlvPs_numBnk++;
        }
    }
}

/************************************************************************/
/*                     Module External Definitions                      */
/************************************************************************/

/********************************************************************************************/
/* InjVlvPs_ConCJ_GetINJSNum                                                                */
/* Outputs the Asic internal number corresponding to the given SW-cylinder                  */
/* Parameter:       Cylinder number                                                         */
/* Return value:    Start signal number of the IC                                           */
/********************************************************************************************/
uint8 InjVlvPs_ConCJ_GetINJSNum(uint8 cyl)
{
    uint8 temp_u8;

    temp_u8 = Epm_numFireSeg_C[cyl];
    temp_u8 = InjVlv_numTDCToINJS_T_Get(temp_u8);
    return (temp_u8);
}

/********************************************************************************************/
/* InjVlvPs_ConCJ_GetCplCyl                                                                 */
/* Gives the complementary SW-cylinder                                                      */
/* Parameter:       Cylinder number                                                         */
/* Return value:    Corresponding complementary cylinder                                    */
/********************************************************************************************/
sint8 InjVlvPs_ConCJ_GetCplCyl(uint8 cyl)
{
    if (cyl < Epm_numCyl)
    {
		return (InjVlvPs_numCplCyl[cyl]);
    }
	else
	{
    	return (-1);
	}
}

/********************************************************************************************/
/* InjVlvPs_ConCJ_GetBnk                                                                    */
/* Gives the Bank associated to the SW-cylinder                                             */
/* Parameter:       Cylinder number                                                         */
/* Return value:    Bank                                                                    */
/********************************************************************************************/
uint8 InjVlvPs_ConCJ_GetBnk(uint8 cyl)
{
    return (InjVlv_numBnkTDC_CA[cyl]);
}

/********************************************************************************************/
/* InjVlvPs_ConCJ_GetStLine                                                                 */
/* Gives the stateline for the given SW-cylinder                                            */
/* Parameter:       Cylinder number                                                         */
/* Return value:    Stateline                                                               */
/********************************************************************************************/
uint8 InjVlvPs_ConCJ_GetStLine(uint8 cyl)
{
    return (InjVlv_numStLine_CA[cyl]);
}

/********************************************************************************************/
/* InjVlvPs_ConCJ_GetNrOfBnk                                                                */
/* Gives the number of banks available                                                      */
/* Parameter:       Cylinder number                                                         */
/* Return value:    Number of banks                                                         */
/********************************************************************************************/
uint8 InjVlvPs_ConCJ_GetNrOfBnk(void)
{
    return (InjVlvPs_numBnk);
}

/**********************************************************************************************/
/* IVGdiPs_Ini                                                                                */
/* Function for initialisation of the Powerstage configuration                                */
/**********************************************************************************************/

void IVGdiPs_Ini(void)
{
    FscInjS_xDatasetPhys_t temp_InjDset_s;
    uint8 temp_cnt_dset_u8;
    bool dummy_b;

    /* Schleife ueber die Parametersatzanzahl */
    for (temp_cnt_dset_u8 = 0; temp_cnt_dset_u8 < INJVLVPS_NUM_DSET; temp_cnt_dset_u8++)
    {
        /* Parametersatz zusammenstellen */
        temp_InjDset_s = InjVlvPs_ConCJ_Inj_GetDesDset(temp_cnt_dset_u8);
        /* Parametersatz an HWE uebergeben */
        dummy_b = InjVlvPs_ConCJ_ICInitDSet(temp_cnt_dset_u8, &temp_InjDset_s);
    }

    /* Ermittlung der Zylinder-Parametersatz-Zuordnung */
    InjVlvPs_Curr_DSetSel_u32 = InjVlvPs_ConCJ_GetParSentenceAssign();

    /* Zylinder-Parametersatz-Zuordnung zwischenspeichern */
    ParSentenceAssign_u32 = (INJVLVPS_CURRDSETSEL_MSK & InjVlvPs_Curr_DSetSel_u32);

    /* Nummer des auszulesenden Datensatzes aus IC */
    InjVlvPs_ICGetData_Dset_u8 = (uint8) ParSentenceAssign_u32;

    /* aktuelle Zylinder-Parametersatz-Zuordnung an Endstufe melden */
#if (ECU_GENR_SY == 6)    /* MDGC1 */
    dummy_b = (bool) Fsc_CmplxInitVar(INJ_DSETSEL, (sint32)InjVlvPs_Curr_DSetSel_u32);
#else     /* other ECU generations (Mx17, EDC17, ...) */
    dummy_b = (bool) Fsc_CmplxInitVar(INJ_DSETSEL, InjVlvPs_Curr_DSetSel_u32);
#endif

    /* Soll-Boosterspnnung an Endstufe melden */
    dummy_b = (bool) Fsc_CmplxInitVar(DCDC_SETPNTVOLT, InjVlvPs_DCDC_SETPNTVOLT_C * 100);

    /* DCDC-Ladestrom anpassen: untere Schwelle */
    dummy_b = (bool) Fsc_CmplxInitVar(DCDC_CHRGCURRL, InjVlvPs_ConCJ_Dcdc_GetDesDset((uint8) ParSentenceAssign_u32).iDcdcChrgMin_s32);

    /* DCDC-Ladestrom anpassen: obere Schwelle */
    dummy_b = (bool) Fsc_CmplxInitVar(DCDC_CHRGCURRH, InjVlvPs_ConCJ_Dcdc_GetDesDset((uint8) ParSentenceAssign_u32).iDcdcChrgMax_s32);

#if (INJVLV_ENDC_SY == 1)
    /* DC-DC-Konverter der Endstufe in Abhaengigkeit des Konfigurationswertes INJVLVPS_CONCJ_ENDC_INI setzten */
    dummy_b = Fsc_CmplxInitVar(DCDC_ACT, INJVLVPS_CONCJ_ENDC_INI);
#endif

} /* IVGdiPs_Ini */


/************************************************************************/
/*                         Process Definitions                          */
/************************************************************************/

/**********************************************************************************************/
/* InjVlvPs_ConCJ_Proc_Ini                                                                         */
/* Initialisierungs-Prozess des Endstufen-Konfigurations-Moduls                               */
/**********************************************************************************************/

void InjVlvPs_ConCJ_Proc_Ini(void)
{
#if (ECU_GENR_SY != 6)
    /* Initialise the parameter-sets of the powerstage */
    IVGdiPs_Ini();
#endif

    /* Initialise cylinder configuration informations */
    InjVlvPs_ConCJ_CylInfoInin();

    /* State ueber auszulesende Daten aus IC */
    InjVlvPs_ICGetDataState = INJVLVPS_STATE_GETDSET;

    /* Zeitrasterzaehler fuer Auslesen von IC-Daten zuruecksetzen */
    InjVlvPs_ICGetDataCntTask_u8 = 0;

    /* Rueckmeldestatus ueber Auslesen von IC-Daten */
    InjVlvPs_ICGetDataFbk_b = 0;
} /* InjVlvPs_ConCJ_Proc_Ini */


/**********************************************************************************************/
/* void InjVlvPs_ConCJ_Proc_10ms(void)                                                             */
/* 10ms-Prozess des Endstufen-Konfigurations-Moduls                                           */
/**********************************************************************************************/

void InjVlvPs_ConCJ_Proc_10ms(void)
{
    bool   dummy_b;             /* Dummy-Rueckgabewert */
    bool   temp_IcCheckData_b;  /* Rueckgabewert der Funktion InjVlvPs_ConCJ_ICCheckData */

    /* Wenn Datensatz aus IC gelsesen wurde, d.h. feedback-Signal vorhanden, ...*/
    if(InjVlvPs_ICGetDataFbk_b)
    {
        /* Feedback bzw. Ruecklesestatus zuruecksetzen */
        InjVlvPs_ICGetDataFbk_b = 0;

        /* ueberpruefe zurueckgelsenen Datensatz auf Korrektheit */
        temp_IcCheckData_b = InjVlvPs_ConCJ_ICCheckData();

        /* Wenn der zurueckgelesene Datensatz fehlerhaft ist,... */
        if(temp_IcCheckData_b == 1)
        {
            /* ...dann inkrementiere Fehlerzaehler */
            injvlvps_cntErr_Conf_u8++;
        }

    } /* if(InjVlvPs_ICGetDataFbk_b) */


    /* Ermittlung der Zylinder-Parametersatz-Zuordnung */
    InjVlvPs_Curr_DSetSel_u32 = InjVlvPs_ConCJ_GetParSentenceAssign();

    /* Wenn aktuelle Zylinder-Parametersatz-Zuordnung ungleich der alten zwischengespeicherten, dann */
    if((INJVLVPS_CURRDSETSEL_MSK & InjVlvPs_Curr_DSetSel_u32) != ParSentenceAssign_u32)
    {
        /* neue Zylinder-Parametersatz-Zuordnung zwischenspeichern */
        ParSentenceAssign_u32 = (INJVLVPS_CURRDSETSEL_MSK & InjVlvPs_Curr_DSetSel_u32);

        /* neue Zylinder-Parametersatz-Zuordnung an Endstufe melden */
#if (ECU_GENR_SY == 6)    /* MDGC1 */
        dummy_b = (bool) Fsc_CmplxSetVar(INJ_DSETSEL, (sint32)InjVlvPs_Curr_DSetSel_u32);
#else     /* other ECU generations (Mx17, EDC17, ...) */
        dummy_b = (bool) Fsc_CmplxSetVar(INJ_DSETSEL, InjVlvPs_Curr_DSetSel_u32);
#endif

        /* DCDC-Ladestrom anpassen: untere Schwelle */
        dummy_b = (bool) Fsc_CmplxSetVar(DCDC_CHRGCURRH, InjVlvPs_ConCJ_Dcdc_GetDesDset((uint8)ParSentenceAssign_u32).iDcdcChrgMax_s32);

        /* DCDC-Ladestrom anpassen: obere Schwelle */
        dummy_b = (bool) Fsc_CmplxSetVar(DCDC_CHRGCURRL, InjVlvPs_ConCJ_Dcdc_GetDesDset((uint8)ParSentenceAssign_u32).iDcdcChrgMin_s32);

    }
    /* ansonsten alle 10*10ms = 100ms neue Daten aus IC auslesen, und zur sicherheit Soll-Boosterspannung wieder melden */
    else if(InjVlvPs_ICGetDataCntTask_u8 >= 10)
    {
        /* Nummer des auszulesenden Datensatz aktualisieren. Aktuell aktiver Datensatz soll ausgelesen werden */
        InjVlvPs_ICGetData_Dset_u8 = (uint8)ParSentenceAssign_u32;

        /* Aus IC Datenauslesen antriggern */
        InjVlvPs_ConCJ_ICGetData();

        /* Zeitrasterzaehler fuer Auslesen von IC-Daten zuruecksetzen */
        InjVlvPs_ICGetDataCntTask_u8 = 0u;
    }
    else
    {
#if (INJVLV_ENDC_SY == 1)
        /* DC-DC-Konverter der Endstufe in Abhaengigkeit von B_injron setzten */
        if (BINJRELAYON)
        {
            dummy_b = Fsc_CmplxSetVar(DCDC_ACT, INJVLVPS_DCDC_ON);
        }
        else
        {
            dummy_b = Fsc_CmplxSetVar(DCDC_ACT, INJVLVPS_DCDC_OFF);
        }
#endif
    }

    /* Zeitrasterzaehler fuer Auslesen von IC-Daten inkrementieren */
    InjVlvPs_ICGetDataCntTask_u8++;

} /* InjVlvPs_ConCJ_Proc_10ms */

