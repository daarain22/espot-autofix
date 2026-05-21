

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "ats_inf.h"
#include "ats_priv.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/* IDs for configured ATS tests */
__PRAGMA_USE__ats__10ms__constant__x8__START
const uint8 ATS_ID_NOTUSED = 0;

const uint8 ACTR_TST_INJ1_ATS = 1;
const uint8 ACTR_TST_INJ2_ATS = 2;
const uint8 ACTR_TST_INJ3_ATS = 3;
const uint8 ACTR_TST_INJ4_ATS = 4;
const uint8 ATS_Com_stSoundActr = 5;
const uint8 AirCCmprRedTrq_O_D_ATS = 6;
const uint8 AirCCmpr_O_D_ATS = 7;
const uint8 AltIO_O_D_ATS = 8;
const uint8 CByVlvB1_Test = 9;
const uint8 CByVlvB2_Test = 10;
const uint8 COM_AFCTL_FLTFULL_O_D_ATS = 11;
const uint8 EMDmpDig0_O_D_ATS = 12;
const uint8 EMDmpDig1_O_D_ATS = 13;
const uint8 EMDmpDig2_O_D_ATS = 14;
const uint8 EMDmpDig3_O_D_ATS = 15;
const uint8 FanPWM0_O_P_ATS = 16;
const uint8 Oil_O_D_ATS = 17;
const uint8 PHAOCVINTKB1_CTL_ATS = 18;
const uint8 PSP_O_P_ATS = 19;
const uint8 SCtPmp2_DTYCYC_O_S_ATS = 20;
const uint8 SCtPmp2_O_S_ATS = 21;
const uint8 SVSLmp_ATS_ID = 22;
const uint8 VST_FRK_ATS = 23;

__PRAGMA_USE__ats__10ms__constant__x8__END

__PRAGMA_USE__ats__10ms__constant__arr8__START

/* -----  Array that stores information on whether to stop an intervention on a communication break b/w tester and ECU  ----- */
const uint8 ATS_TstComBrkn_a [] = 
{ 
    255,
    255,
    127
};
__PRAGMA_USE__ats__10ms__constant__arr8__END
/* ----- ACTR_TST_INJ1_ATS_ATS ----- */
const ATS_CfgData_s ACTR_TST_INJ1_ATS_ATS = 
{
    0,
    0,
    0,
    1,
    1,
    0,
    0,
};

/* ----- ACTR_TST_INJ2_ATS_ATS ----- */
const ATS_CfgData_s ACTR_TST_INJ2_ATS_ATS = 
{
    0,
    0,
    0,
    1,
    1,
    0,
    0,
};

/* ----- ACTR_TST_INJ3_ATS_ATS ----- */
const ATS_CfgData_s ACTR_TST_INJ3_ATS_ATS = 
{
    0,
    0,
    0,
    1,
    1,
    0,
    0,
};

/* ----- ACTR_TST_INJ4_ATS_ATS ----- */
const ATS_CfgData_s ACTR_TST_INJ4_ATS_ATS = 
{
    0,
    0,
    0,
    1,
    1,
    0,
    0,
};

/* ----- SVSLmp_ATS_ID_ATS ----- */
const ATS_CfgData_s SVSLmp_ATS_ID_ATS = 
{
    4,
    0,
    0,
    255,
    1,
    0,
    0,
};



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* number of Actuators */
const uint8 ATS_Max_Tst_Num = ATS_MAX_TST_NUM;
/* ID border where uint16 begins */
const uint8 ATS_borderU16Gen = 24;
/*borders of element groups */
#if ATS_SPCTMR_SUPPORT > 0
/* borders of different groups */
const uint8 ATS_borderSensorNoHeal = 1;
const uint8 ATS_borderS16NoHeal = 1;
const uint8 ATS_borderU16NoHeal = 1;
const uint8 ATS_borderSensorHeal = 1;
const uint8 ATS_borderS16Heal = 1;
const uint8 ATS_borderU16Heal = 1;
const uint8 ATS_borderSensorGen = 1;
const uint8 ATS_borderS16Gen = 1;
const uint8 ATS_numSpcTmr = 0; /* number of elements with specific timer */
uint8 SpcTmrFlag_u8[1]; /* flag to set when there is a tester demand */
#endif
uint8  ATS_EnaCond_u8[24];
uint8  ATS_TstStatus[24];
#if ATS_RCCACT_SC > 0
uint8  ATS_TstStatusRCC[24];
#endif
uint8  ATS_tmpTstStatus[24];
sint16 ATS_IntvVal[24];
sint16 ATS_ActrVal[24];




const ATS_CfgDataSINT16TimerHeal_s  * ATS_GetConfigByID(uint8 numId)
{
    const ATS_CfgDataSINT16TimerHeal_s  *RetPtr = NULL;

    switch (numId)
    {
        case 1:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&ACTR_TST_INJ1_ATS_ATS;
        }
        break;
        case 2:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&ACTR_TST_INJ2_ATS_ATS;
        }
        break;
        case 3:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&ACTR_TST_INJ3_ATS_ATS;
        }
        break;
        case 4:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&ACTR_TST_INJ4_ATS_ATS;
        }
        break;
        case 5:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&ATS_Com_stSoundActr_ATS;
        }
        break;
        case 6:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&AirCCmprRedTrq_ATS;
        }
        break;
        case 7:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&AirCCmpr_ATS;
        }
        break;
        case 8:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&AltIO_ATS;
        }
        break;
        case 9:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&CByVlvB1_Test_ATS;
        }
        break;
        case 10:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&CByVlvB2_Test_ATS;
        }
        break;
        case 11:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&COM_AFCTL_FLTFULL_ATS;
        }
        break;
        case 12:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&EMDmpDig0_ATS;
        }
        break;
        case 13:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&EMDmpDig1_ATS;
        }
        break;
        case 14:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&EMDmpDig2_ATS;
        }
        break;
        case 15:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&EMDmpDig3_ATS;
        }
        break;
        case 16:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&FanPWM0_ATS;
        }
        break;
        case 17:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&Oil_ATS;
        }
        break;
        case 18:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&PHAOCVINTKB1_CTL_ATS_ATS;
        }
        break;
        case 19:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&PSP_ATS;
        }
        break;
        case 20:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&SCtPmp2_DTYCYC_O_S_ATS_ATS;
        }
        break;
        case 21:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&SCtPmp2_O_S_ATS_ATS;
        }
        break;
        case 22:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&SVSLmp_ATS_ID_ATS;
        }
        break;
        case 23:
        {
            RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&VST_FRK_ATS_ATS;
        }
        break;
        default:
        {
            ;
        }
        break;
    }
    return RetPtr;
}



/* Configuration array for all callback functions */
const CbkFunc_pfn  ATS_CfgCbkArray_p[24] =
{
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL
};



#if ATS_RCC_SUPPORT > 0
/**
 ***************************************************************************************************
 * ATS_RCC_Proc - This is the process for the RCC-Functionality
 *
 * This process calls the function ATS_SetIntvValEx
 * with the values from the corresponing calibration labels.
 *
 *  param   void
 *  retval  void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__LowSpeed__START
void ATS_RCC_Proc (void)
{

    uint8  LoopIndex;                       /* index for for loop                            */
    uint8  TstStatus[ATS_MAX_TST_NUM + 1];

    /* check all call back function returns */

    for(LoopIndex = 1; LoopIndex < (ATS_MAX_TST_NUM + 1); LoopIndex++)
    {
        /* note: ATS_CfgDataArray_p[0] is  not used */

        if (ATS_CfgCbkArray_p[LoopIndex] != NULL)
        {
            if (ATS_CfgCbkArray_p[LoopIndex](LoopIndex) != FALSE)
            {
                TstStatus[LoopIndex] = FALSE;
            }
            else
            {
                TstStatus[LoopIndex] = TRUE;
            }
        }
        else
        {
            TstStatus[LoopIndex] = TRUE;
        }
    }

    /* check all actuators and sensors if the RCCEna_C is active */

    if ((ACTR_TST_INJ1_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[ACTR_TST_INJ1_ATS] != FALSE))
    {
        ATS_tmpTstStatus[ACTR_TST_INJ1_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[ACTR_TST_INJ1_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (ACTR_TST_INJ1_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[ACTR_TST_INJ1_ATS], 1, TRUE);
    

    if ((ACTR_TST_INJ2_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[ACTR_TST_INJ2_ATS] != FALSE))
    {
        ATS_tmpTstStatus[ACTR_TST_INJ2_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[ACTR_TST_INJ2_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (ACTR_TST_INJ2_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[ACTR_TST_INJ2_ATS], 2, TRUE);
    

    if ((ACTR_TST_INJ3_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[ACTR_TST_INJ3_ATS] != FALSE))
    {
        ATS_tmpTstStatus[ACTR_TST_INJ3_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[ACTR_TST_INJ3_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (ACTR_TST_INJ3_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[ACTR_TST_INJ3_ATS], 3, TRUE);
    

    if ((ACTR_TST_INJ4_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[ACTR_TST_INJ4_ATS] != FALSE))
    {
        ATS_tmpTstStatus[ACTR_TST_INJ4_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[ACTR_TST_INJ4_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (ACTR_TST_INJ4_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[ACTR_TST_INJ4_ATS], 4, TRUE);
    

    if ((ATS_Com_stSoundActr_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[ATS_Com_stSoundActr] != FALSE))
    {
        ATS_tmpTstStatus[ATS_Com_stSoundActr] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[ATS_Com_stSoundActr] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (ATS_Com_stSoundActr_RCC.RCCVal_C, ATS_tmpTstStatus[ATS_Com_stSoundActr], 5, TRUE);
    

    if ((AirCCmprRedTrq_O_D_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[AirCCmprRedTrq_O_D_ATS] != FALSE))
    {
        ATS_tmpTstStatus[AirCCmprRedTrq_O_D_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[AirCCmprRedTrq_O_D_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (AirCCmprRedTrq_O_D_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[AirCCmprRedTrq_O_D_ATS], 6, TRUE);
    

    if ((AirCCmpr_O_D_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[AirCCmpr_O_D_ATS] != FALSE))
    {
        ATS_tmpTstStatus[AirCCmpr_O_D_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[AirCCmpr_O_D_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (AirCCmpr_O_D_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[AirCCmpr_O_D_ATS], 7, TRUE);
    

    if ((AltIO_O_D_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[AltIO_O_D_ATS] != FALSE))
    {
        ATS_tmpTstStatus[AltIO_O_D_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[AltIO_O_D_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (AltIO_O_D_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[AltIO_O_D_ATS], 8, TRUE);
    

    if ((CByVlvB1_Test_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[CByVlvB1_Test] != FALSE))
    {
        ATS_tmpTstStatus[CByVlvB1_Test] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[CByVlvB1_Test] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (CByVlvB1_Test_RCC.RCCVal_C, ATS_tmpTstStatus[CByVlvB1_Test], 9, TRUE);
    

    if ((CByVlvB2_Test_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[CByVlvB2_Test] != FALSE))
    {
        ATS_tmpTstStatus[CByVlvB2_Test] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[CByVlvB2_Test] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (CByVlvB2_Test_RCC.RCCVal_C, ATS_tmpTstStatus[CByVlvB2_Test], 10, TRUE);
    

    if ((COM_AFCTL_FLTFULL_O_D_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[COM_AFCTL_FLTFULL_O_D_ATS] != FALSE))
    {
        ATS_tmpTstStatus[COM_AFCTL_FLTFULL_O_D_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[COM_AFCTL_FLTFULL_O_D_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (COM_AFCTL_FLTFULL_O_D_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[COM_AFCTL_FLTFULL_O_D_ATS], 11, TRUE);
    

    if ((EMDmpDig0_O_D_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[EMDmpDig0_O_D_ATS] != FALSE))
    {
        ATS_tmpTstStatus[EMDmpDig0_O_D_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[EMDmpDig0_O_D_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (EMDmpDig0_O_D_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[EMDmpDig0_O_D_ATS], 12, TRUE);
    

    if ((EMDmpDig1_O_D_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[EMDmpDig1_O_D_ATS] != FALSE))
    {
        ATS_tmpTstStatus[EMDmpDig1_O_D_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[EMDmpDig1_O_D_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (EMDmpDig1_O_D_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[EMDmpDig1_O_D_ATS], 13, TRUE);
    

    if ((EMDmpDig2_O_D_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[EMDmpDig2_O_D_ATS] != FALSE))
    {
        ATS_tmpTstStatus[EMDmpDig2_O_D_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[EMDmpDig2_O_D_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (EMDmpDig2_O_D_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[EMDmpDig2_O_D_ATS], 14, TRUE);
    

    if ((EMDmpDig3_O_D_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[EMDmpDig3_O_D_ATS] != FALSE))
    {
        ATS_tmpTstStatus[EMDmpDig3_O_D_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[EMDmpDig3_O_D_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (EMDmpDig3_O_D_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[EMDmpDig3_O_D_ATS], 15, TRUE);
    

    if ((FanPWM0_O_P_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[FanPWM0_O_P_ATS] != FALSE))
    {
        ATS_tmpTstStatus[FanPWM0_O_P_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[FanPWM0_O_P_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (FanPWM0_O_P_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[FanPWM0_O_P_ATS], 16, TRUE);
    

    if ((Oil_O_D_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[Oil_O_D_ATS] != FALSE))
    {
        ATS_tmpTstStatus[Oil_O_D_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[Oil_O_D_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (Oil_O_D_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[Oil_O_D_ATS], 17, TRUE);
    

    if ((PHAOCVINTKB1_CTL_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[PHAOCVINTKB1_CTL_ATS] != FALSE))
    {
        ATS_tmpTstStatus[PHAOCVINTKB1_CTL_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[PHAOCVINTKB1_CTL_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (PHAOCVINTKB1_CTL_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[PHAOCVINTKB1_CTL_ATS], 18, TRUE);
    

    if ((PSP_O_P_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[PSP_O_P_ATS] != FALSE))
    {
        ATS_tmpTstStatus[PSP_O_P_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[PSP_O_P_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (PSP_O_P_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[PSP_O_P_ATS], 19, TRUE);
    

    if ((SCtPmp2_DTYCYC_O_S_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[SCtPmp2_DTYCYC_O_S_ATS] != FALSE))
    {
        ATS_tmpTstStatus[SCtPmp2_DTYCYC_O_S_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[SCtPmp2_DTYCYC_O_S_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (SCtPmp2_DTYCYC_O_S_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[SCtPmp2_DTYCYC_O_S_ATS], 20, TRUE);
    

    if ((SCtPmp2_O_S_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[SCtPmp2_O_S_ATS] != FALSE))
    {
        ATS_tmpTstStatus[SCtPmp2_O_S_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[SCtPmp2_O_S_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (SCtPmp2_O_S_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[SCtPmp2_O_S_ATS], 21, TRUE);
    

    if ((SVSLmp_ATS_ID_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[SVSLmp_ATS_ID] != FALSE))
    {
        ATS_tmpTstStatus[SVSLmp_ATS_ID] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[SVSLmp_ATS_ID] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (SVSLmp_ATS_ID_RCC.RCCVal_C, ATS_tmpTstStatus[SVSLmp_ATS_ID], 22, TRUE);
    

    if ((VST_FRK_ATS_RCC.RCCEna_C != FALSE) && (ATS_tmpTstStatus[VST_FRK_ATS] != FALSE))
    {
        ATS_tmpTstStatus[VST_FRK_ATS] = TRUE;
    }
    else
    {
        ATS_tmpTstStatus[VST_FRK_ATS] = FALSE;
    }
    /*  MISRA RULE 86 VIOLATION: */
    ATS_SetIntvValEx (VST_FRK_ATS_RCC.RCCVal_C, ATS_tmpTstStatus[VST_FRK_ATS], 23, TRUE);
    
}
__PRAGMA_USE__CODE__ats__LowSpeed__END
#endif


