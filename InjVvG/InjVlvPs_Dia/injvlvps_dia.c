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


#include "common.h"
#include "injvlvps_dia_inf.h"

/* DAMOS definitions and declarations:       */
/*  - definitions of local RAMs, exported    */
/*    RAMs and Application Parameters        */
/*  - declarations of imported RAMs and      */
/*    Application Parameters                 */

/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

#ifndef INJVLV_ADDRLY_SY
    #error >>>> 'INJVLV_ADDRLY_SY' not defined!
#endif

#ifndef INJVLV_PSNR_SC
    #error >>>> 'INJVLV_PSNR_SC' not defined!
#endif

#ifndef INJVLV_STOREFLTONVEHSTOP_SC
    #error >>>> 'INJVLV_STOREFLTONVEHSTOP_SC' not defined!
#endif

#ifndef SY_CNG
    #error >>>> 'SY_CNG' not defined!
#endif

#ifndef SY_GDIPFI
    #error >>>> 'SY_GDIPFI' not defined!
#endif

#ifndef SY_DHDEVOE
    #error >>>> 'SY_DHDEVOE' not defined!
#endif

#ifndef ECU_GENR_SY
#error >>>> 'ECU_GENR_SY' not defined!
#endif

#if (CMBTYP_SY == CMBTYP_DS)
/************************************************************************/
/*                 Macros for Variables access in DS environment        */
/************************************************************************/
    #define InjVlvPs_Dia_MoCSOP_stRdy   MoCSOP_stRdyMsg
    #define INJVLVPS_DIA_ABMCEN         InjVlvPs_Dia_mskCylNotActv
    /* Umrechnung von VOLT_BATT_RES Aufloesung (20mV/Bit) in spg_q0p1 Aufloesung (0.1V/Bit):  */
    /* VOLT_BATT_RES (20mV/Bit) ist mit der Umrechnung Volt (Aulösung 0.2 mV/Bit) angelegt, deshalb: */
    /* Umrechnung: (VOLT_BATT_RES) * (2 / 1000) = ( (20mV/Bit)/(0.2mV/Bit) )  * (0.2 mV / 0.1 V) */
    #define INJVLVPS_DIA_UBSQ           SrvB_MulDiv_S32S32S32_U16(BattU_u,(VOLT_BATT_RES * 2), 1000)
    #define ABMHDEV                     abmhdev
    #define BSTARTEND                   GET_B_stend
    #define BIDLE                       GET_B_ll
    #define BEHDEV                      B_ehdev
#if ( (SY_CNG == 0) && (SY_GDIPFI == 0) )
    #define BEEV                        B_eev
#endif
#if (INJVLV_ENDC_SY == 1)
    #define BINJRELAYON                 B_injron
#endif
#if (INJVLV_ADDRLY_SY == 1)
    #define DIAGCNTADCDIFF              injvlvps_dia_ctADCdiff
#endif
#else
/************************************************************************/
/*                 Macros for Variables access in GS environment        */
/************************************************************************/
    #define InjVlvPs_Dia_MoCSOP_stRdy   1u              /* GS verwendet die Message nicht -> 1 */
#if (MDG1MSGCNCPT_SC > 0)
/****************************************************/
/*       Macros for messages access for MDG1        */
/****************************************************/
    #define INJVLVPS_DIA_ABMCEN         (evz_austot_msg | InjVlvPs_Dia_mskCylNotActv)
    #define BSTARTEND                   GET_EngStrt_bStrtEnd
    /* Umrechnung von VOLT_BATT_RES Aufloesung (20mV/Bit) in spg_q0p1 Aufloesung (0.1V/Bit):  */
    /* VOLT_BATT_RES (20mV/Bit) ist mit der Umrechnung Volt (Aulösung 0.2 mV/Bit) angelegt, deshalb: */
    /* Umrechnung: (VOLT_BATT_RES) * (2 / 1000) = ( (20mV/Bit)/(0.2mV/Bit) )  * (0.2 mV / 0.1 V) */
    #define INJVLVPS_DIA_UBSQ           SrvB_MulDiv_S32S32S32_U16(BattU_u,(VOLT_BATT_RES * 2), 1000)
    #define ABMHDEV                     abmhdev_msg
    #define BIDLE                       GET_B_ll_msg
    #define BEHDEV                      B_ehdev_msg
#if ( (SY_CNG == 0) && (SY_GDIPFI == 0) )
    #define BEEV                        B_eev_msg
#endif
#if (INJVLV_ENDC_SY == 1)
    #define BINJRELAYON                 B_injron_msg
#endif
#if (INJVLV_ADDRLY_SY == 1)
    #define DIAGCNTADCDIFF              injvlvps_dia_ctADCdiff_msg
#endif
#else
/****************************************************/
/*       Macros for variables access for Mx17       */
/****************************************************/
    #define INJVLVPS_DIA_ABMCEN         (evz_austot | InjVlvPs_Dia_mskCylNotActv)
    #define BSTARTEND                   GET_B_stend
    #define INJVLVPS_DIA_UBSQ           ubsq
    #define ABMHDEV                     abmhdev
    #define BIDLE                       GET_B_ll
    #define BEHDEV                      B_ehdev
#if ( (SY_CNG == 0) && (SY_GDIPFI == 0) )
    #define BEEV                        B_eev
#endif
#if (INJVLV_ENDC_SY == 1)
    #define BINJRELAYON                 B_injron
#endif
#if (INJVLV_ADDRLY_SY == 1)
    #define DIAGCNTADCDIFF              injvlvps_dia_ctADCdiff
#endif
#endif
#endif

/************************************************************************/
/*                              Prototypen                              */
/************************************************************************/
#if (ECU_GENR_SY == 6)    /* MDGC1 */
static bool  InjVlvPs_Dia_GetDrvEn(uint8 InjVlvPs_ChipNr_u8, sint32 *temp_return);
#else     /* other ECU generations (Mx17, EDC17, ...) */
static bool  InjVlvPs_Dia_GetDrvEn(uint8 InjVlvPs_ChipNr_u8, uint32 *temp_return);
#endif
static void  InjVlvPs_Dia_SignalQuality_CylOK(uint8 temp_stCylOk);
static bool  InjVlvPs_Dia_GetDiagPrms(void);
static bool  InjVlvPs_Dia_GetHealPrms(uint injvlvps_cyl_ui);
static InjVlvPs_Dia_Hdev_t  InjVlvPs_Dia_Hdevn(uint injvlvps_cyl_ui);
static void  InjVlvPs_Dia_Cyl(void);
static void  InjVlvPs_Dia_IC(void);

#if (SY_DHDEVOE == 1)
CODE_NORM( uint8  InjVlvPs_Dia_GetBankErr(void) );
#endif

/************************************************************************/
/*                 Modulinterne Definitionen und Konstanten             */
/************************************************************************/

/* Bausteinindividuelle Fehler - z.B. Kommunikationsfehler */
CONST_FAST(static const InjVlvPs_FaultPathIC_Const_t InjVlvPs_FaultPath_IC[INJVLVPS_CNTFAULTPATH_IC])=
    {
         { &(InjVlvPs_Dia_cntErr_SpiInit_u8[0]), INJVLVPS_DIA_CESPIINIT_BMSK}
        ,{ &(InjVlvPs_Dia_cntErr_SpiReq_u8[0] ), INJVLVPS_DIA_CESPIREQ_BMSK }
        ,{ &(InjVlvPs_Dia_cntErr_SpiTx_u8[0]  ), INJVLVPS_DIA_CESPITX_BMSK  }
        ,{ &(InjVlvPs_Dia_cntErr_ValDiff_u8[0]), INJVLVPS_DIA_CEVALDIFF_BMSK}
    };


CONST_FAST(static const InjVlvPs_ICInfo_Const_t InjVlvPs_ICInfo[INJVLV_PSNR_SC])=
    {
         {INJ_0_CERR, C_0_DRVEN}
    #if (INJVLV_PSNR_SC > 1)
        ,{INJ_1_CERR, C_1_DRVEN}
    #endif
    };


#if (SY_DHDEVOE == 1)    /* wenn Funktion DHDEVO aktiviert */
CONST_FAST(static const InjVlvPs_Bnk_FId_Const_t InjVlvPs_Bnk_FId[])=
    {
         {&(FId_InjVlvPs_Bank1OnlyErr), &(FId_InjVlvPs_Bank1Tested)}
        ,{&(FId_InjVlvPs_Bank2OnlyErr), &(FId_InjVlvPs_Bank2Tested)}
        #if (INJVLV_PSNR_SC == 2)
        ,{&(FId_InjVlvPs_Bank3OnlyErr), &(FId_InjVlvPs_Bank3Tested)}
        ,{&(FId_InjVlvPs_Bank4OnlyErr), &(FId_InjVlvPs_Bank4Tested)}
        #endif
    };
#endif


/************************************************************************/
/*                 Prozessdefinitionen                                  */
/************************************************************************/
#if (CMBTYP_SY == CMBTYP_GS)
/**********************************************************************************************/
/* void InjVlvPs_Dia_SetLokAbmMask(uint8 temp_abm_mask_u8);                                   */
/* Dienst zum zylinderindividuellen deaktivieren der Diagnose                                 */

void InjVlvPs_Dia_SetLokAbmMask(uint8 temp_abm_mask_u8)
{
    InjVlvPs_Dia_mskCylNotActv = temp_abm_mask_u8;
}
#endif

/**********************************************************************************************/
/* Function InjVlvPs_Dia_GetDrvEn                                                             */
/* Ermittelt zum uebergebenen IC den Drive-Enable-Status                                      */
/* implementation of C_x_DRVEN updated for MDGC1 in FSC modules                               */
/* Possible values for temp_return: 0 or 1                                                    */
#if (ECU_GENR_SY == 6)    /* MDGC1 */
static bool InjVlvPs_Dia_GetDrvEn(uint8 InjVlvPs_ChipNr_u8, sint32 *temp_return)
{
    bool return_b;

    if (InjVlvPs_ChipNr_u8 == 0)
    {
        return_b = Fsc_CmplxGetVar(C_0_DRVEN, temp_return);
    }
#if (INJVLV_PSNR_SC == 2)
    else if(InjVlvPs_ChipNr_u8 == 1)
    {
        return_b = Fsc_CmplxGetVar(C_1_DRVEN, temp_return);
    }
#endif
    else
    {
        return_b = 0;
    }

    return (return_b);
}
#else     /* other ECU generations (Mx17, EDC17, ...) */
static bool InjVlvPs_Dia_GetDrvEn(uint8 InjVlvPs_ChipNr_u8, uint32 *temp_return)
{
    bool return_b;

    if (InjVlvPs_ChipNr_u8 == 0)
    {
        return_b = Fsc_CmplxGetVar(C_0_DRVEN, temp_return);
    }
#if (INJVLV_PSNR_SC == 2)
    else if(InjVlvPs_ChipNr_u8 == 1)
    {
        return_b = Fsc_CmplxGetVar(C_1_DRVEN, temp_return);
    }
#endif
    else
    {
        return_b = 0;
    }

    return (return_b);
}
#endif

/**********************************************************************************************/
/* bool InjVlvPs_Dia_RequestWDA (uint8 InjVlvPS_ChipNr_u8)                                    */
/* Wird z.B. von ueberwachungsfunktionen aufgerufen. Es wird eine Anfrage an den Fsc-Core     */
/* gestellt, zum Auslesen des Enable-Pin-Status der DGDI-S-Endstufe.                          */

bool InjVlvPs_Dia_RequestWDA(uint8 InjVlvPs_ChipNr_ui8)
{
    bool return_b;

    /* Ergebnis zunaechst auf Default setzen. Wird spaeter von Core mit korrektem Wert befuellt. */
#if (ECU_GENR_SY == 6)    /* MDGC1 */
    InjVlvPs_Dia_drven[InjVlvPs_ChipNr_ui8] = MAXSINT32;
#else     /* other ECU generations (Mx17, EDC17, ...) */
    InjVlvPs_Dia_drven[InjVlvPs_ChipNr_ui8] = (uint32)MAXSINT32;
#endif

    return_b = InjVlvPs_Dia_GetDrvEn(InjVlvPs_ChipNr_ui8, &InjVlvPs_Dia_drven[InjVlvPs_ChipNr_ui8]);

    InjVlvPs_Dia_WDA_ReqCnt++;
    InjVlvPs_Dia_WDA_ReqRet = return_b;

    return (return_b);
}


/**********************************************************************************************/
/* uint8 InjVlvPs_Dia_ReadWDA (uint8 InjVlvPS_ChipNr_u8)                                      */
/* Wird z.B. von Ueberwachungsfunktionen aufgerufen. Der Status des Enable-Pin der            */
/* DGDI-S-Endstufe wird zurueck gegeben.                                                      */

uint8 InjVlvPs_Dia_ReadWDA(uint8 InjVlvPs_ChipNr_ui8)
{
    uint32 temp_drven_u32;
    uint8  temp_return_u8;

    temp_drven_u32 = (uint32)InjVlvPs_Dia_drven[InjVlvPs_ChipNr_ui8];

    /* Wenn Status immer noch auf Default-Wert ist... */
    if(temp_drven_u32 == (uint32)MAXSINT32 )
    {
        temp_return_u8 = MAXUINT8;   /* keine Antwort vom DGDI-S */
    }
    else
    {
        /* Return-Wert gibt Pin-Pegel an */
        temp_return_u8 = (uint8)temp_drven_u32;
    }

    InjVlvPs_Dia_WDA_ReadCnt++;
    InjVlvPs_Dia_WDA_ReadRet = temp_return_u8;

    return(temp_return_u8);
}


/**********************************************************************************************/
/* InjVlvPs_Dia_SignalQuality_CylOK(temp_stCylOk)                                             */
/* Setzt abhaengig von der uebergebenen Zylinder-OK-Maske die DSM-Signalqualitaet bzgl CylOK  */
static void InjVlvPs_Dia_SignalQuality_CylOK(uint8 temp_stCylOk)
{
    uint   ctCyl_ui;        /* Index to CYL Number */
    uint8  ctCylOk_u8;      /* Anzahl der Zylinder, die OK sind */

    /* Noch sind alle Zylinder OK */
    ctCylOk_u8 = Epm_numCyl;

    /* Durchlaufe alle Zylinder */
    for (ctCyl_ui = 0 ; ctCyl_ui < Epm_numCyl; ctCyl_ui++)
    {
        /* Wenn aktueller Zylinder nicht als OK markiert ist,... */
        if (SrvB_GetBitU8_B(temp_stCylOk, ctCyl_ui) == FALSE)
        {
            /* ...dann dekrementiere die Anzahl der Zylinder, die OK sind */
            ctCylOk_u8--;
        }
    }

    /* Wenn noch alle Zylinder OK sind,... */
    if (ctCylOk_u8 == Epm_numCyl)
    {
        /* ...dann setze die Signalqualitaet auf OK */
        DSM_RepSignalQuality (DSQ_InjVlv_DI_CylOk, DSM_QUAL_ALL_OK);
    }
    /* ansonten, wenn noch mehr als minimal zulaessig OK sind,... */
    else if(ctCylOk_u8 >= InjVlvPs_numMinCylOk_C)
    {
        /* ... dann auf FROZEN */
        DSM_RepSignalQuality (DSQ_InjVlv_DI_CylOk, DSM_QUAL_FROZEN);
    }
    /* ansonsten... */
    else
    {
        /* ...auf INVALID */
        DSM_RepSignalQuality (DSQ_InjVlv_DI_CylOk, DSM_QUAL_INVALID);
    }

}


#if (SY_DHDEVOE == 1)    /* wenn Funktion DHDEVO aktiviert */
/**********************************************************************************************/
/* uint8 InjVlvPs_Dia_GetBankErr(uint8 bankerr_u8)                                            */
/* Ueberprueft, ob auf einer Endstufenbank ein elektrischer Fehler vorliegt. Wenn ja, dann    */
/* eird als Rueckgabewert die Ausblendmaske fuer die von dem Fehler betroffenen Zylinder      */
/* uebergeben.                                                                                */

uint8 InjVlvPs_Dia_GetBankErr(void)
{
    uint  ctNumBank_ui;         /* Index der Banknummer */
    uint8 temp_abm_bankerr_u8 = 0;   /* Ausblendmuster fuer DHDEVOE Fehler */
    uint8 temp_NumBank;
    bool  temp_value_b;

    temp_NumBank = InjVlvPs_ConCJ_GetNrOfBnk();

    /* Schleife ueber die Anzahl der Endstufenbaenke */
    for (ctNumBank_ui = 0 ; ctNumBank_ui < temp_NumBank; ctNumBank_ui++)
    {
        temp_value_b = ( !DSM_GetDscPermission(*InjVlvPs_Bnk_FId[ctNumBank_ui].BankOnlyErr)) &&
                       (( DSM_GetDscPermission(*InjVlvPs_Bnk_FId[ctNumBank_ui].BankTested)) || (!BSTARTEND) );

        if (temp_value_b == TRUE)
        {
            SrvB_SetBitU8(&temp_abm_bankerr_u8, ctNumBank_ui);
        }

    } /* for (ctNumBank_ui = 0 ; ctNumBank_ui < temp_NumBank; ctNumBank_ui++)  */

    /* Endstufen ein-/ausschalten */
    InjVlvPs_ConCJ_BnkEnable(~temp_abm_bankerr_u8);

    return (temp_abm_bankerr_u8);
}

#endif   /*  SY_DHDEVOE == 1  */


/**********************************************************************************************/
/* bool  InjVlvPs_Dia_GetDiagPrms(void)                                                       */
/* Ueberprueft verschiedene Randbedingungen, ob eine elektrische Diagnose zum aktuellen       */
/* Zeitpunkt durchgefuehrt werden darf. Wenn ja, so wird TRUE(1) zurueckgegeben.              */

static bool  InjVlvPs_Dia_GetDiagPrms(void)
{
    uint16  temp_ubsq_u16 = 0;          /* Lokale Kopie von INJVLVPS_DIA_UBSQ */
#if (INJVLV_ADDRLY_SY == 1)
    uint8   temp_ctADCdiff;
#endif
    bool    temp_ubsqInsdTolRng_b = 0;  /* Ergebnis der Pruefung, ob INJVLVPS_DIA_UBSQ ok */
    bool    temp_injron_b = 1;          /* Schaltzustand des Injektor-Relais */
    bool    temp_ADCdiff_b = 1;         /* Versorgungsspannung der Endstufe ausserhalb Toleranz */
    bool    temp_ret_b;                 /* Rueckgabewert */

    /* Lokale Kopie von INJVLVPS_DIA_UBSQ anlegen */
    temp_ubsq_u16 = INJVLVPS_DIA_UBSQ;

    /* Wenn ubsq innerhalb definierter Spannungsschwellen,... */
    if( (temp_ubsq_u16 >= INJVLVPS_UDMIN_C) && (temp_ubsq_u16 <= INJVLVPS_UDMAX_C) )
    {
        /* ...dann setze Status der Pruefung auf OK  */
        temp_ubsqInsdTolRng_b = 1;
    }

#if (INJVLV_ENDC_SY == 1)
    /* Diagnoseerlaubnis ist abhaengig von der Aktivitaet des DC-DC-Konverter */
    /* der Endstufe, d.h. ist abhaengig von B_injron */
    temp_injron_b = BINJRELAYON;
#endif

#if (INJVLV_ADDRLY_SY == 1)
    /* HDEV Powerstage supply path via seperate ECU pin */
    temp_ctADCdiff = DIAGCNTADCDIFF;

    /* Wenn der Zaehlerstand sich veraendert hat, d.h. die Versorgungsspannung der Endstufe */
    /* ist erneut ausserhalb einer applizierbaren Schwelle */
    if(injvlvps_dia_ctADCdiffOld != temp_ctADCdiff )
    {
        /* dann ist Diagnosebedingung nicht erfuellt */
        CLR_injvlvps_dia_bstADCok;
    }
    else
    {
        /* ansonsten ist die Diagnosebedingung erfuellt */
        SET_injvlvps_dia_bstADCok;
    }

    /* Ergebnis der Erfuellung der Diagnosebedingung in lokale Variable kopieren */
    temp_ADCdiff_b = injvlvps_dia_bstADCok;

    /* Neuen Zaehlerstand als alten abspeichern */
    injvlvps_dia_ctADCdiffOld = temp_ctADCdiff;
#endif


    /* Rueckgabewert aus Ver-UND-ung der einzelnen Pruefungen berechnen */
    temp_ret_b = temp_ubsqInsdTolRng_b && temp_injron_b && temp_ADCdiff_b && InjVlvPs_Dia_MoCSOP_stRdy;

    /* Freigabebedingung global messbar machen */
    injvlvps_dhdevee_b = temp_ret_b;

    /* Spannung global messbar machen */
    InjVlvPs_Dia_uBatt_u16 = temp_ubsq_u16;

    return(temp_ret_b);
}


/**********************************************************************************************/
/* bool  InjVlvPs_Dia_GetHealPrms(void)                                                       */
/* Ueberprueft verschiedene Randbedingungen, ob die Heilung eines elektrischen Fehlers zum    */
/* aktuellen Zeitpunkt durchgefuehrt werden darf. Wenn ja, so wird TRUE(1) zurueckgegeben.    */

static bool  InjVlvPs_Dia_GetHealPrms(uint injvlvps_cyl_ui)
{
    bool    temp_ret_b = 0;             /* Rueckgabewert */

    /* Wenn eine Heilung grundsaetzlich erlaubt ist und Leerlauf vorliegt */
    if( (THEALING_C > 0) && (BIDLE))
    {
        /* Dann ueberpruefe, ob der Pausenzaehler bereits am Anschlag ist */
        if(InjVlvPs_Dia_tHealing_Cyl_u16[injvlvps_cyl_ui] >= THEALING_C)
        {
            /* Heilungsfreigabe */
            temp_ret_b = 1;

            /* Pausenzaehler InjVlvPs_Dia_tHealing_Cyl_u16 wird erst zurueckgesetzt, und von*/
            /* vorne laufen gelassen, wenn neue Diagnosedaten vorliegen und auch nur dann,  */
            /* wenn das Ergebnis immer noch negativ ist, d.h. der Fehler noch existent ist. */
        }

    }

    /* Freigabebedingung global messbar machen */
    InjVlvPs_Dia_HealPrms = temp_ret_b;

    return (temp_ret_b);
}


/**********************************************************************************************/
/* InjVlvPs_Dia_Hdev_t InjVlvPs_Dia_Hdevn(uint injvlvps_zyl_ui)                               */
/* Ueberprueft ob ein HDEV-Fehler vorliegt, d.h. ein elektrischer zylinderindividueller       */
/* Fehler. Dazu wird von den moeglichen Fehlern aus dem DSM das Error Level ausgelesen und    */
/* auf Fehler getestet und das Z-Flag ausgelesen und auf gesetzt getestet. Sind beide         */
/* Bedingungen erfuellt, so liegt ein elektrischer Fehler auf dem ueberprueften Zylinder vor  */
/* und der Rueckgabewert der Funktion enthaelt die Information, ob ein Fehler vorliegt, und   */
/* die zu dem Fehler gehoerige Ausblendmaske.                                                 */

static InjVlvPs_Dia_Hdev_t  InjVlvPs_Dia_Hdevn(uint injvlvps_cyl_ui)
{
    uint   temp_FaultPath_ui;     /* Index of FaultPath*/
    uint   temp_retvalue_ui;      /* Rueckgabewert von DSM_GetDebStatus */
    uint8  temp_dfc_arr_idx_u8;   /* berechnetet Array-Index fuer DFC */
    InjVlvPs_Dia_Hdev_t InjVlvPs_Dia_Hdev_s;  /* Rueckgabewert */

    /* Rueckgabewert initialisieren */
    InjVlvPs_Dia_Hdev_s.abm_u8 = 0;
    InjVlvPs_Dia_Hdev_s.err_b = 0;

    /* Moegliche Fehler ueberpruefen */
    for(temp_FaultPath_ui=0; temp_FaultPath_ui < INJVLVPS_CNTFAULTPATH_CYL; temp_FaultPath_ui++)
    {
        /* Wenn der Fehler zylinderindividuell ist... */
        if(InjVlvPs_FaultPath_Cyl[temp_FaultPath_ui].individuality == INJVLVPS_DIA_CYLIND)
        {
            /* Array-Index ermitteln, der abhaengig von zylinder oder bankindividuellen DFC's ist */
            temp_dfc_arr_idx_u8 = (uint8)injvlvps_cyl_ui;
        }
        /* Ansonsten ist es bankindividuell */
        else
        {
            /* Array-Index ermitteln, der abhaengig von zylinder oder bankindividuellen DFC's ist */
            /* MISRA RULE 10.1 VIOLATION: Argument passed is non enum type when enum expected, and may be out of range --> It's ok here */
            temp_dfc_arr_idx_u8 = (uint8)Fsc_CmplxGetConfigFunc(INJ_BANK_INJ0 + InjVlvPs_Dia_nrVlvToStrt[injvlvps_cyl_ui]);
        }

        /* DSM-Entprell-Status auslesen */
        temp_retvalue_ui = DSM_GetDebStatus(DSM_DFCArray(*InjVlvPs_FaultPath_Cyl[temp_FaultPath_ui].faultname_ptr, temp_dfc_arr_idx_u8));

        /* Wenn ein entprellter Fehler vorliegt,... */
        if( (temp_retvalue_ui & INJVLVPS_DEBOUNCED_ERROR) == INJVLVPS_DEBOUNCED_ERROR)
        {
            /* ...dann setze Ausblendmaske */
            InjVlvPs_Dia_Hdev_s.abm_u8 |= (uint8)(InjVlvPs_FaultPath_Cyl[temp_FaultPath_ui].abmmask_ptr[temp_dfc_arr_idx_u8]);

            /* Und markiere, dass Zylinder fehlerhaft ist */
            InjVlvPs_Dia_Hdev_s.err_b = 1;
        }

    } /* for(temp_FaultPath_ui=0; temp_FaultPath_ui < INJVLVPS_CNTFAULTPATH; temp_FaultPath_ui++) */

    return (InjVlvPs_Dia_Hdev_s);

}


/**********************************************************************************************/
/* void InjVlvPs_Dia_Cyl(void)                                                                */
/* Ueberprueft die zylinderindividuellen elektrischen Diagnoseinformation des DGDI-S,         */
/* berichtet an den DSM und setzt die Ausblendmaske abmhdev.                                  */

static void InjVlvPs_Dia_Cyl(void)
{
    uint   ctCyl_ui;                    /* Index to CYL Number */
    uint   ctFaultPath_ui;              /* Index of FaultPath*/
    uint32 temp_req_tested_bitmsk_u32;  /* Bitposition of required Testedflag of the Fault */
    uint32 temp_req_status_bitmsk_u32;  /* Bitposition of required Statusflag of the Fault */
    uint32 temp_opt_tested_bitmsk_u32;  /* Bitposition of optional Testedflag of the Fault */
    uint32 temp_opt_status_bitmsk_u32;  /* Bitposition of optional Statusflag of the Fault */
    uint8  temp_state_cyl_u8 = 0;       /* State of the local cylinderspecificstate machine */
    uint8  temp_dfc_arr_idx_u8;         /* berechnetet Array-Index fuer DFC */
    uint   temp_dsm_return_ui;          /* Rueckgabewert von DebRepCheck */
    uint   temp_errorstate_ui;          /* FaultState */
    uint8  temp_abm_bankerr_u8 = 0;     /* Ausblendmuster fuer DHDEVOE Fehler */
    uint8  temp_abm_zyl_u8 = 0;         /* altes Ausblendmuster */
    uint8  temp_abm_u8 = 0;             /* temporaeres Ausblendmuster */
    bool   temp_getheal_b;              /* Rueckgabewert der Funktion InjVlvPs_Dia_GetHealPrms */
    uint8  temp_heal_cyl_u8 = 0;        /* Maske mit Zylindern, die gerade geheilt werden */
    bool   temp_ehdev_b = 0;            /* Temporaere Information auf HDEV-Error */
    bool   temp_cyl_err_b = 0;          /* Temporaere Information, ob aktueller Zylinder fehlerhaft ist */
    uint8  temp_stCylOK_u8 = 0;         /* Temporaere Zylinder OK Maske */
    uint8  temp_abm_DiagAct_u8 = 0;     /* Temporaerers Gesamtausblendmuster */
    bool   dummy_b = 0;

    /* Diagnosestatus: Bit setzen, dass Diagnose aufgerufen wurde  */
    for (ctCyl_ui = 0 ; ctCyl_ui < Epm_numCyl; ctCyl_ui++)
    {
        SrvB_SetBitU8(&InjVlvPs_Dia_State_Cyl_u8[ctCyl_ui], INJVLVPS_DIA_WAIT);

        /* Zylinder erst mal als OK markieren */
        SrvB_SetBitU8(&temp_stCylOK_u8, ctCyl_ui);
    }

    /* Wenn Diagnosefreigabe vorliegt,... */
    if(InjVlvPs_Dia_GetDiagPrms())
    {

        /* Zylinderindividuell auf Fehler ueberpruefen */
        for (ctCyl_ui = 0 ; ctCyl_ui < Epm_numCyl; ctCyl_ui++)
        {

            /* Diagnosestatus: Bit setzen, dass Diagnose erlaubt ist */
            temp_state_cyl_u8= 0;
            SrvB_SetBitU8(&temp_state_cyl_u8, INJVLVPS_DIA_ALLOWED);

            /* aktuelle Zylinderausblendung ermitteln */
            temp_abm_zyl_u8 |= InjVlvPs_Dia_Hdevn(ctCyl_ui).abm_u8;

            /* Ueberpruefen, ob eine Fehlerheilung fuer aktuellen Zylinder durchgefuehrt werden kann */
            temp_getheal_b = InjVlvPs_Dia_GetHealPrms(ctCyl_ui);

            /* Maske mit Zylindern, die gerade geheilt werden aktualisieren */
            /* MISRA RULE 10.1 VIOLATION: Implicit conversion innerhalb von SrvB_PutBit*/
            SrvB_PutBitU8(&temp_heal_cyl_u8, (uint32)ctCyl_ui, (uint32)temp_getheal_b);

            /* Fsc-Diagnoseregister von aktuellem Zylinder auslesen */
            /* MISRA RULE 10.1 VIOLATION: Argument passed is non enum type when enum expected, and may be out of range --> It's ok here */
            InjVlvPs_Dia_DiagInfo_Cyl_u32[ctCyl_ui] = Fsc_CmplxGetDiagFunc(INJ_DIAG_0 + InjVlvPs_Dia_nrVlvToStrt[ctCyl_ui]);

            /* Nur weiter machen, wenn aktueller Zylinder nicht ausgeblendet ist */
            /* oder eine Heilung durchgefuehrt werden kann */
            if( ( !SrvB_GetBitU8_B(temp_abm_zyl_u8, ctCyl_ui) ) ||
                ( temp_getheal_b )                          )
            {
                /* Diagnosestatus aktualisieren */
                SrvB_SetBitU8(&temp_state_cyl_u8, INJVLVPS_DIA_READY);

                /* Die einzelnen moeglichen Fehler ueberpruefen  */
                for(ctFaultPath_ui = 0; ctFaultPath_ui < INJVLVPS_CNTFAULTPATH_CYL; ctFaultPath_ui++)
                {
                    /* Wenn der Fehler zylinderindividuell ist... */
                    if(InjVlvPs_FaultPath_Cyl[ctFaultPath_ui].individuality == INJVLVPS_DIA_CYLIND)
                    {
                        /* Array-Index ermitteln, der abhaengig von zylinder oder bankindividuellen DFC's ist */
                        temp_dfc_arr_idx_u8 = (uint8)ctCyl_ui;
                    }
                    /* Ansonsten ist es bankindividuell */
                    else
                    {
                        /* Array-Index ermitteln, der abhaengig von zylinder oder bankindividuellen DFC's ist */
                        /* MISRA RULE 10.1 VIOLATION: Argument passed is non enum type when enum expected, and may be out of range --> It's ok here */
                        temp_dfc_arr_idx_u8 = (uint8)Fsc_CmplxGetConfigFunc(INJ_BANK_INJ0 + InjVlvPs_Dia_nrVlvToStrt[ctCyl_ui]);
                    }

                    /* Bestimmung der Bitmaske fuer die erforderlichen Tested-Flags fuer aktuellen Fehler */
                    temp_req_tested_bitmsk_u32 = InjVlvPs_FaultPath_Cyl[ctFaultPath_ui].bitmsk_reqfaulttested;

                    /* Bestimmung der Bitmaske fuer die optionalen Tested-Flags fuer aktuellen Fehler */
                    temp_opt_tested_bitmsk_u32 = InjVlvPs_FaultPath_Cyl[ctFaultPath_ui].bitmsk_optfaulttested;

                    /* Nur weiter machen, wenn Testes-Flag(s) entsprechend gesetzt ist(sind) */
                    if ( (  (InjVlvPs_Dia_DiagInfo_Cyl_u32[ctCyl_ui] & temp_req_tested_bitmsk_u32) == temp_req_tested_bitmsk_u32)           &&
                         ( ((InjVlvPs_Dia_DiagInfo_Cyl_u32[ctCyl_ui] & temp_opt_tested_bitmsk_u32) > 0) || (temp_opt_tested_bitmsk_u32==0) ) )
                    {
                        /* Diagnosestatus aktualisieren */
                        SrvB_SetBitU8(&temp_state_cyl_u8, INJVLVPS_DIA_FAULT_TESTED);

                        /* Bestimmung der Bitmaske fuer die erforderlichen Error-Flags fuer aktuellen Fehler */
                        temp_req_status_bitmsk_u32 = InjVlvPs_FaultPath_Cyl[ctFaultPath_ui].bitmsk_reqfaultstatus;

                        /* Bestimmung der Bitmaske fuer die optionalen Error-Flags fuer aktuellen Fehler */
                        temp_opt_status_bitmsk_u32 = InjVlvPs_FaultPath_Cyl[ctFaultPath_ui].bitmsk_optfaultstatus;

                        /* Wenn Fehler vorhanden ist, dann "Set Error" sonst "OK event" */
                        if( (  (InjVlvPs_Dia_DiagInfo_Cyl_u32[ctCyl_ui] & temp_req_status_bitmsk_u32) == temp_req_status_bitmsk_u32)           &&
                            ( ((InjVlvPs_Dia_DiagInfo_Cyl_u32[ctCyl_ui] & temp_opt_status_bitmsk_u32) > 0) || (temp_opt_status_bitmsk_u32==0) ) )
                        {
                            /* Set Error */
                            SrvB_SetBitU8(&temp_state_cyl_u8, INJVLVPS_DIA_FAULT_HANDLING);
                            temp_errorstate_ui = DSM_FAULT_PERCENT_100;

                            /* Wenn man in einer Heilung ist, dann setze Pausenzaehler zurueck */
                            InjVlvPs_Dia_tHealing_Cyl_u16[ctCyl_ui] = 0;
                        }
                        else
                        {
                            /* OK event bzw. Heilung */
                            SrvB_SetBitU8(&temp_state_cyl_u8, INJVLVPS_DIA_FAULT_HEALING);
                            temp_errorstate_ui = DSM_FAULT_PERCENT_00;
                        }

                        /* DSM den soeben ermittelten Fehlerstatus mitteilen */
                        temp_dsm_return_ui = DSM_DebRepCheck(DSM_DFCArray(*InjVlvPs_FaultPath_Cyl[ctFaultPath_ui].faultname_ptr, temp_dfc_arr_idx_u8), temp_errorstate_ui, DSM_TST_NOT_READY,0);

                    } /* if ( ((InjVlvPs_Dia_DiagInfo_Cyl_u32[ctCyl_ui] & temp_req_tested_bitmsk_u32) == temp_req_tested_bitmsk_u32) && */

#if (INJVLV_STOREFLTONVEHSTOP_SC == 1)

                    else
                    {
                        /* ansonsten pruefe, ob Vehicle Stop Fall vorliegt. Wenn ja,... */
                        if( (Epm_nEng == EPM_N_ZERO) && (VehV_v == VEL_ZERO) )
                        {
                            /* ...dann setze den DFC auf 100%, wenn eine Entprellung begonnen hatte */
                            if ((DSM_GetDebStatus(DSM_DFCArray(*InjVlvPs_FaultPath_Cyl[ctFaultPath_ui].faultname_ptr, ctCyl_ui) ) & DSM_ST_DEB_PRELIM_DEF_MSK) != 0u)
                            {
                                /* Status auf Defekt setzen */
                                DSM_RepCheck (DSM_DFCArray(*InjVlvPs_FaultPath_Cyl[ctFaultPath_ui].faultname_ptr, ctCyl_ui), DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);

                                /* Entprellzaehler zuruecksetzen */
                                DSM_ResetDebounce (DSM_DFCArray(*InjVlvPs_FaultPath_Cyl[ctFaultPath_ui].faultname_ptr, ctCyl_ui));
                            }

                        } /* if( (Epm_nEng == EPM_N_ZERO) && (VehV_v == VEL_ZERO) ) */

                    } /* else */

#endif

                } /* for(ctFaultPath_ui = 0u; ctFaultPath_ui < INJVLVPS_CNTFAULTPATH_CYL; ctFaultPath_ui++) */

                /* Diagnosestatus aktualisieren */
                SrvB_SetBitU8(&temp_state_cyl_u8, INJVLVPS_DIA_FINISHED);

            } /* if( !SrvB_GetBit(temp_abm_zyl_u8, ctCyl_ui) ) */

            InjVlvPs_Dia_State_Cyl_u8[ctCyl_ui] = temp_state_cyl_u8;

            /* Temporaere Ausblendmaske aktualisieren */
            InjVlvPs_Dia_Abm_Cyl_u8[ctCyl_ui] = InjVlvPs_Dia_Hdevn(ctCyl_ui).abm_u8;
            temp_abm_u8  |= InjVlvPs_Dia_Abm_Cyl_u8[ctCyl_ui];


            /* Ermitteln, ob aktueller Zylinder fehlerhaft ist */
            temp_cyl_err_b = InjVlvPs_Dia_Hdevn(ctCyl_ui).err_b;

            /* Temporaere Information auf HDEV-Error aktualisieren */
            temp_ehdev_b |= temp_cyl_err_b;

            /* Zylinder OK Maske aktualisieren */
            /* MISRA RULE 10.1 VIOLATION: Implicit conversion innerhalb von SrvB_PutBit*/
            SrvB_PutBitU8(&temp_stCylOK_u8, ctCyl_ui, (uint32)(!temp_cyl_err_b));

            /* Zylinder OK Maske mit Ausblendmaske aktualisieren */
            temp_stCylOK_u8 &= (uint8)(~temp_abm_u8);


        } /* for (ctCyl_ui = 0u ; ctCyl_ui < Epm_numCyl; ctCyl_ui++) */

        /* Bitinformation auf HDEV-Fehler aktualisieren */
        BEHDEV = temp_ehdev_b;
#if ( (SY_CNG == 0) && (SY_GDIPFI == 0) )
        BEEV   = temp_ehdev_b;
#endif
    } /* if(InjVlvPs_Dia_GetDiagPrms == 1) */


#if (SY_DHDEVOE == 1)       /* wenn Funktion DHDEVO aktiviert */
    temp_abm_bankerr_u8 = InjVlvPs_Dia_GetBankErr();
#endif   /* SY_DHDEVOE == 1 */


    /* Ausblendmaske generieren durch verodern der einzelnen Ausblendmasken. */
    /* Hinterher werden die Zylinder, die gerade geheilt werden, wieder aktiviert.  */
    temp_abm_u8 = (uint8)( (temp_abm_u8|temp_abm_bankerr_u8) & (~temp_heal_cyl_u8) );

    /* Diagnosestatus: Bit zuruecksetzen, wenn Ausblendmaske aktiv ist */
    for (ctCyl_ui = 0 ; ctCyl_ui < Epm_numCyl; ctCyl_ui++)
    {
        /* Endstufe des Zylinders zuerst einschalten */
        SrvB_SetBitU8(&temp_abm_DiagAct_u8, (uint32)InjVlvPs_Dia_nrVlvToStrt[ctCyl_ui]);
        /* Wenn SW-Zylinder ausgeblendet ist,... */
        if( SrvB_GetBitU8_B( (uint8)(temp_abm_u8 | INJVLVPS_DIA_ABMCEN), ctCyl_ui) )
        {
            /* ...dann entsprechende Endstufe bzgl. Diagnose abschalten */
            SrvB_ClrBitU8(&temp_abm_DiagAct_u8, (uint32)InjVlvPs_Dia_nrVlvToStrt[ctCyl_ui]);
        }
    }

    /* Fsc Diagnosestatus der Zylinder aktualisieren */
    dummy_b = Fsc_CmplxSetVar(INJ_DIAG_ACT, temp_abm_DiagAct_u8);
    InjVlvPs_Dia_stFscDiagAct_u8 = temp_abm_DiagAct_u8;

    /* Update of the cut-off pattern */
    ABMHDEV = temp_abm_u8;

    /* Zylinder OK Maske aktualisieren */
    InjVlvPs_Dia_stCylOk_u8 = temp_stCylOK_u8;

    /* Signalqualitaet setzen */
    InjVlvPs_Dia_SignalQuality_CylOK(InjVlvPs_Dia_stCylOk_u8);
}


/**********************************************************************************************/
/* void InjVlvPs_Dia_IC(void)                                                                 */
/* Ueberprueft die Baustein-Diagnoseinformation des DGDI-S und berichtet an den DSM           */

static void InjVlvPs_Dia_IC(void)
{
    uint   ctNumChips_ui;           /* Index to IC Number */
    uint   ctFaultPath_ui;          /* Index of FaultPath*/
    uint32 temp_status_bitmsk_u32;  /* Bitposition of Statusflag of the Fault */

    for (ctNumChips_ui=0 ; ctNumChips_ui < INJVLV_PSNR_SC; ctNumChips_ui++)
    {

        /* Fsc-Diagnoseregister von aktuellem IC auslesen */
        /* MISRA RULE 10.1 VIOLATION: Argument passed is non enum type when enum expected, and may be out of range --> It's ok here */
        InjVlvPs_Dia_DiagInfo_IC_u32[ctNumChips_ui] = Fsc_CmplxGetDiagFunc(InjVlvPs_ICInfo[ctNumChips_ui].inj_diag_ic);

        for(ctFaultPath_ui = 0; ctFaultPath_ui < INJVLVPS_CNTFAULTPATH_IC; ctFaultPath_ui++)
        {
            /* Bestimmung der Error-Flag-Bitmaske fuer aktuellen Fehler */
            temp_status_bitmsk_u32 = InjVlvPs_FaultPath_IC[ctFaultPath_ui].bitmsk_faultstatus;

            /* Wenn Fehler vorhanden ist,... */
            if((InjVlvPs_Dia_DiagInfo_IC_u32[ctNumChips_ui] & temp_status_bitmsk_u32) == temp_status_bitmsk_u32)
            {
                /* ...dann inkrementiere Fehlerzaehler */
                (*(InjVlvPs_FaultPath_IC[ctFaultPath_ui].fault_ctr_pu8 + ctNumChips_ui))++;
            }

        } /* for(ctFaultPath_ui = 0; ctFaultPath_ui < INJVLVPS_CNTFAULTPATH_IC; ctFaultPath_ui++) */

    } /* for (ctNumChips_ui=0 ; ctNumChips_ui < INJVLV_PSNR_SC; ctNumChips_ui++) */

}


/**********************************************************************************************/
/* void InjVlvPs_Dia_Proc_Ini(void)                                                              */

void InjVlvPs_Dia_Proc_Ini(void)
{
    int    i;
    bool   dummy_b;
    uint   ctCyl_ui;                    /* Index to CYL Number */
    uint8  temp_abm_DiagAct_u8 = 0;     /* Temporaerers Gesamtausblendmuster */

#if (SY_DHDEVOE == 1)       /* wenn Funktion DHDEVO aktiviert */
    uint8 dummy_u8;

    dummy_u8 = InjVlvPs_Dia_GetBankErr();
#endif   /* SY_DHDEVOE == 1 */


    /* Durchlaufe alle moeglichen Zylinder zur Variableninitialisierung */
    for(i=0;i<Epm_numCyl;i++)
    {
        InjVlvPs_Dia_DiagInfo_Cyl_u32[i] = 0;
        InjVlvPs_Dia_tHealing_Cyl_u16[i]  = 0;

        /* Ausblendmasken kopieren */
        InjVlvPs_Dia_AbmScCyl_u8[i]  = InjVlvPs_Dia_AbmScCyl[i];
        InjVlvPs_Dia_AbmScHsLs_u8[i] = InjVlvPs_Dia_AbmScHsLs[i];
        InjVlvPs_Dia_AbmNoLd_u8[i]   = InjVlvPs_Dia_AbmNoLd[i];

#if (CMBTYP_SY == CMBTYP_DS)
		/* Zuordnung von SW-Zylinder und Powerstage Nummer kopieren */
		InjVlvPs_Dia_nrVlvToStrt[i] = InjVlv_nrPsicCylOfSWCyl[i];
#else
	    /* Zuordnung von SW-Zylinder und Powerstage Nummer kopieren */
        InjVlvPs_Dia_nrVlvToStrt[i] = InjVlvPs_ConCJ_GetINJSNum((uint8)i);
#endif   /* CMBTYP_SY == CMBTYP_DS */
    }

    /* Durchlaufe alle moeglichen Baenke zur Variableninitialisierung */
    for(i=0;i<InjVlvPs_Dia_NumBnkErr;i++)
    {
        /* Ausblendmasken kopieren */
        InjVlvPs_Dia_AbmScBnk_u8[i]  = InjVlvPs_Dia_AbmScBnk[i];
    }

    for(i=0; i<INJVLV_PSNR_SC; i++)
    {
        InjVlvPs_Dia_drven[i]      = 0;
        InjVlvPs_Dia_DiagInfo_IC_u32[i] = 0;
        InjVlvPs_Dia_Ver_HW[i]     = 0;

        /* Chip-IDs auslesen, d.h. HW-Version */
        if(i == 0)
        {
            dummy_b = Fsc_CmplxGetVar(C_0_VER_HW, &InjVlvPs_Dia_Ver_HW[i]);
        }
        if(i == 1)
        {
        #if (INJVLV_PSNR_SC > 1)       /* wenn Funktion DHDEVO aktiviert */

            dummy_b = Fsc_CmplxGetVar(C_1_VER_HW, &InjVlvPs_Dia_Ver_HW[i]);
        #endif   /* INJVLV_PSNR_SC > 1 */
        }

    }

    InjVlvPs_Dia_WDA_ReqCnt  = 0;
    InjVlvPs_Dia_WDA_ReqRet  = 0;
    InjVlvPs_Dia_WDA_ReadCnt = 0;
    InjVlvPs_Dia_WDA_ReadRet = 0;

    injvlvps_dhdevee_b = 0;
    InjVlvPs_Dia_HealPrms = 0;
    ABMHDEV = 0;

    /* Bitinformation auf HDEV-Fehler initialisieren */
    BEHDEV = 0;
#if ( (SY_CNG == 0) && (SY_GDIPFI == 0) )
    BEEV   = 0;
#endif
    /* Alle Zylinder erst mal auf OK setzen */
    /* Bsp. 4 Zylinder: (1<<4)-1 = 10000b -1 = 1111b */
    InjVlvPs_Dia_stCylOk_u8 = (uint8)((1<<Epm_numCyl)-1);

    DSM_RepSignalQuality (DSQ_InjVlv_DI_CylOk, DSM_QUAL_ALL_OK);

    /* Diagnosestatus fuer alle Zylinder setzen */
    for (ctCyl_ui = 0 ; ctCyl_ui < Epm_numCyl; ctCyl_ui++)
    {
        SrvB_SetBitU8(&temp_abm_DiagAct_u8, (uint32)InjVlvPs_Dia_nrVlvToStrt[ctCyl_ui]);
    }

    /* Fsc Diagnosestatus der Zylinder aktualisieren */
    dummy_b = Fsc_CmplxSetVar(INJ_DIAG_ACT, temp_abm_DiagAct_u8);
    InjVlvPs_Dia_stFscDiagAct_u8 = temp_abm_DiagAct_u8;

    /* Mask zum zylinderindividuellen deaktivieren der Diagnose initialisieren */
    InjVlvPs_Dia_mskCylNotActv = 0u;

} /* InjVlvPs_Dia_Proc_Ini */



/**********************************************************************************************/
/* void InjVlvPs_Dia_Proc_10ms(void)                                                               */

void InjVlvPs_Dia_Proc_10ms(void)
{
    uint ctCyl_ui;

    /* Durchlaufe alle Zylinder */
    for(ctCyl_ui=0; ctCyl_ui< Epm_numCyl; ctCyl_ui++)
    {
        /* Wenn eine Ausblendung aktiv ist und eine Heilung erlaubt ist */
        if( (InjVlvPs_Dia_Abm_Cyl_u8[ctCyl_ui] != 0) && (THEALING_C > 0) )
        {
            /* Wenn Pausenzaehler noch nicht am Anschlag ist */
            if(InjVlvPs_Dia_tHealing_Cyl_u16[ctCyl_ui] < THEALING_C)
            {
                /* dann zaehle die Pause bis zum Heilungsversuch weiter */
                /* Ruecksetzen erfolgt in Funktion InjVlvPs_Dia_HDEV */
                InjVlvPs_Dia_tHealing_Cyl_u16[ctCyl_ui] += 1;
            }

        } /* if( ((bool)SrvB_GetBit(abmhdev, ctCyl_ui)) && (THEALING_C > 0) ) */

        if( THEALING_C == 0 )
        {
            /* Pausenzaehler loeschen */
            InjVlvPs_Dia_tHealing_Cyl_u16[ctCyl_ui] = 0;
        }

    } /* for(ctCyl_ui=0; ctCyl_ui< Epm_numCyl; ctCyl_ui++) */


    /* Call the function for the diagnosis of HDEV and IC */
    InjVlvPs_Dia_Cyl();
    InjVlvPs_Dia_IC();

} /* InjVlvPs_Dia_Proc_10ms */
