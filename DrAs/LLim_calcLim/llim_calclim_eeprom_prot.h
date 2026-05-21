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

#ifndef _LLIM_CALCLIM_EEPROM_PROT_H                       /* protect multiple includes            */
#define _LLIM_CALCLIM_EEPROM_PROT_H                       /* obsolete when consolidation is ready */

#define DIAG_UDS 0


/*
***************************************************************************************
* Public Includes
***************************************************************************************
*/
#include "eep.h"
#include "srvb.h"


/*
***************************************************************************************
* Includes of generated files (DAMOS and MCOP)
***************************************************************************************
*/
#include "avs_std_dat.h"    // unfortunately needed for RP_BasSvrAppl_EepLLimGes_C in function LLim_CpDs_cbf


/*
 **************************************************************************************
 * defines, type defs, enums, inlines, macros ...
 **************************************************************************************
 */



/*
 **************************************************************************************
 * [pa82wi, 11.08.2009]
 *
 * Vorsicht Falle
 * ==============
 *
 * Aufgrund eines Bugs in den UDS-Containern, der dort nicht behoben werden kann,
 * musste in diesem File ein Bugfix erstellt werden.
 *
 * Problemstellung:
 *   Der Faktor zwischen internem und physikalischem Wert ist für UDS 10 anstelle 100.
 *   Dies betrifft die Schnittstelle zwischen Tester und Limiter, d.h. die Set
 *   und Get-Funktionen für gesetzliche und kundenspezifische HGB.
 * "Lösung":
 *   Die Set und Get-Funktionen werden um diesen Faktor 10 für UDS angepasst. KWP bleibt
 *   davon unberührt. Im EEPROM wird ebenfalls der korrekte Wert (Umrechnung 1:100)
 *   abgelegt.
 *
 * Anmerkungen:
 *   Die Makros AVS_LLIM_MAXGES_S16 und AVS_LLIM_MAXCUST_S16 werden nur LLim-intern
 *   benötigt und stellen den RAM-Spiegel dar. Daher werden diese mit den korrekten
 *   Werten (1:100) betrieben. Damit sind auch die im EEPROM gespeicherten Werte korrekt.
 *
 * Dieser Hack ist nicht sauber, da hier eindeutig an der falschen Stelle korregiert.
 * Leider lässt sich das Problem sonst nicht lösen, daher diese softwaretechnisch grob
 * fahrlässige "Lösung".
 **************************************************************************************
 */


#if (LLIM_SPDLIM_SY && LLIM_SPDLIMEEP_SY)


static uint16        LLim_valOld[2];         // old entered values for deactivation


/***************
* Customer-HGB *
***************/

/* send Customer-HGB from ECU to Tester */
uint8 LLim_GetValueCust (uint8* AdjVal)
{
    sint16 val_s16;

    /* limit value from EEP */
    val_s16 = (sint16) SrvB_Limit(AVS_LLIM_MAXCUST_S16, LLim_vLimCustMin_C, LLim_vSpdLimMax_C);

    #if (DIAG_SVRPTCOL_SY == DIAG_UDS)
        val_s16 /= 10;          // correct Bug within UDS Testersoftware
    #endif

    /* shift value to buffer */
    AdjVal[0] = (uint8)val_s16;
    AdjVal[1] = (uint8)(val_s16 >> 8);

    return 0;
}

/* receiving Customer-HGB from Tester */
uint8 LLim_SetValueCust (uint8* AdjVal)
{
    /* help variable for adjustable value */
    sint16  val_s16 = 0;
    uint    retVal = 0;

    val_s16 = (sint16) AdjVal[0];
    val_s16 += (sint16) (AdjVal[1] << 8);

    #if (DIAG_SVRPTCOL_SY == DIAG_UDS)
        val_s16 *= 10;          // correct Bug within UDS Testersoftware
    #endif

    /* check ranges of the external value */
    if ( (val_s16 >= LLim_vLimCustMin_C) && (val_s16 <= LLim_vSpdLimMax_C) )
    {
        /* assign external value to local variable */
        AVS_LLIM_MAXCUST_S16 = val_s16;
        retVal = AVS_SET_I_SUCCEEDED_E;  /* external value within limits  */
    }
    else
    {
        if (val_s16 < 0)
        {
            val_s16 = MAXSINT16;
        }
        AVS_LLIM_MAXCUST_S16 = (sint16)SrvB_Limit(val_s16, LLim_vLimCustMin_C, LLim_vSpdLimMax_C);
        /* external value not within specified window */
        retVal = AVS_SET_E_OUTOFRANGE_E;
    }

    return retVal;
}

/* write Customer-HGB to EEPROM */
uint LLim_StoreValueCust (uint8* stOrder_u8)
{
    /* help variable for adjustable value */
    uint16  stVal_u16;
    uint    retVal;

    /* write value to eep */
    stVal_u16 = Eep_Write(EEP_AVSNOPOSTDRIVE_LLIM_MAXCUST_S16,(void*)&AVS_LLIM_MAXCUST_S16,(uint8*)stOrder_u8);

    /* check if writing to eep was accepted */
    if (stVal_u16 == EEP_WRITE_I_ACCEPTED)
    {
        /* positive response */
        retVal = AVS_STORE_I_ACCEPTED_E;
    }
    else
    {
        /* negative response no writing to eep possible */
        retVal = AVS_STORE_E_ERROR_E;
    }
    return retVal;
}

/* replace function if EEP Error */
void LLim_EEPMaxCust_Init (uint idx)
{
    PARAM_UNUSED(idx);
    AVS_LLIM_MAXCUST_S16 = LLim_vSpdLimMax_C;
}


/************
* Legal HGB *
************/

/* send Customer-HGB from ECU to Tester */
uint8 LLim_GetValueGes (uint8* AdjVal)
{
    sint16 val_s16;

    /* limit value from EEP */
    val_s16 = (sint16) SrvB_Limit(AVS_LLIM_MAXGES_S16, LLim_vLimGesMin_C, LLim_vLimGesMax_C);

    #if (DIAG_SVRPTCOL_SY == DIAG_UDS)
        val_s16 /= 10;          // correct Bug within UDS Testersoftware
    #endif

    /* shift value to buffer */
    AdjVal[0] = (uint8)val_s16;
    AdjVal[1] = (uint8)(val_s16 >> 8);

    return 0;
}

/* receiving Customer-HGB from Tester */
uint8 LLim_SetValueGes (uint8* AdjVal)
{
    /* help variable for adjustable value */
    sint16  val_s16 = 0;
    uint    retVal = 0;

    /* get value from buffer */
    val_s16 = (sint16) AdjVal[0];
    val_s16 += (sint16) (AdjVal[1] << 8);

    #if (DIAG_SVRPTCOL_SY == DIAG_UDS)
        val_s16 *= 10;          // correct Bug within UDS Testersoftware
    #endif

    /* adaption only allowed when legal high speed limitation is deactivated */
    if (AVS_LLIM_GESHGBACT_U8 == 0)
    {
        /* check ranges of the external value */
        if ( (val_s16 >= LLim_vLimGesMin_C) && (val_s16 <= LLim_vLimGesMax_C) )
        {
            /* assign external value to local variable */
            AVS_LLIM_MAXGES_S16 = val_s16;
            retVal = AVS_SET_I_SUCCEEDED_E;  /* external value within limits  */
        }
        else
        {
            /* limit external value */
            if (val_s16 < 0)
            {
                val_s16 = MAXSINT16;
            }
            AVS_LLIM_MAXGES_S16 = (sint16)SrvB_Limit(val_s16, LLim_vLimGesMin_C, LLim_vLimGesMax_C);
            /* external value not within specified window */
            retVal = AVS_SET_E_OUTOFRANGE_E;
        }

    }
    else
    {
        /* high speed limitation already activ */
        retVal = AVS_SET_E_INVALIDDATA_E;
    }
    return retVal;
}

/* write Legal-HGB to EEPROM */
uint LLim_StoreValueGes (uint8* stOrder_u8)
{
    /* help variable for adjustable value */
    uint16  stVal_u16;
    uint    retVal;

    /* write value to eep */
    stVal_u16 = Eep_Write(EEP_LLIM_LLIM_MAXGES_S16,(void*)&AVS_LLIM_MAXGES_S16,(uint8*)stOrder_u8);

    /* check if writing to eep was accepted */
    if (stVal_u16 == EEP_WRITE_I_ACCEPTED)
    {
        /* positive response */
        retVal = AVS_STORE_I_ACCEPTED_E;
    }
    else
    {
        /* negative response no writing to eep possible */
        retVal = AVS_STORE_E_ERROR_E;
    }
    return retVal;
}

/* Legal-HGB activated by Tester? */
uint8 LLim_GetGesHGBAct (uint8* AdjVal)
{
    AdjVal[0] = (uint8)AVS_LLIM_GESHGBACT_U8;

    return 0;
}

/* activate Legal-HGB by Tester */
uint8 LLim_SetGesHGBAct (uint8* AdjVal)
{
    /* help variable for adjustable value */
    uint8   val_u8 = 0;
    uint    retVal = 0;

    /* get value from buffer */
    val_u8 = (uint8) AdjVal[0];

    /* adaption only allowed if deactivated */
    if (AVS_LLIM_GESHGBACT_U8 == 0)
    {
        /* check if external value greater than zero */
        if (val_u8 > 0)
        {
            /* assign external value to local variable */
            AVS_LLIM_GESHGBACT_U8 = 1;
            retVal = AVS_SET_I_SUCCEEDED_E;  /* external value within limits  */
        }
        else
        {
            /* set value to zero */
            AVS_LLIM_GESHGBACT_U8 = 0;
            /* external value not within specified window */
            retVal = AVS_SET_E_OUTOFRANGE_E;
        }

    }
    else
    {
        /* send positive response to avoid problems with storing */
        retVal = AVS_SET_E_INVALIDDATA_E;
    }
    return retVal;
}

/* write activation-flag of Legal-HGB to EEPROM */
uint LLim_StoreGesHGBAct (uint8* stOrder_u8)
{
    /* help variable for adjustable value */
    uint16  stVal_u16;
    uint    retVal;

    /* write value to eep */
    stVal_u16 = Eep_Write(EEP_LLIM_LLIM_STMAXGES_U8,(void*)&AVS_LLIM_GESHGBACT_U8,(uint8*)stOrder_u8);

    /* check if writing to eep was accepted */
    if (stVal_u16 == EEP_WRITE_I_ACCEPTED)
    {
        /* positive response */
        retVal = AVS_STORE_I_ACCEPTED_E;
    }
    else
    {
        /* negative response no writing to eep possible */
        retVal = AVS_STORE_E_ERROR_E;
    }
    return retVal;
}

/* Legal-HGB activated by Tester? */
uint8 LLim_GetGesHGBDeAct (uint8* AdjVal)
{
    /* shift value to buffer */
    AdjVal[0] = (uint8)AVS_LLIM_GESHGBDEACT_U16;
    AdjVal[1] = (uint8)(AVS_LLIM_GESHGBDEACT_U16 >> 8);
    return 0;
}

/* deactivate Legal-HGB by Tester */
uint8 LLim_SetGesHGBDeAct (uint8* AdjVal)
{
    /* help variable for adjustable  value */
    uint16  val_u16 = 0;
    uint    retVal = 0;

    /* get value from buffer */
    val_u16 = (uint16) AdjVal[0];
    val_u16 += (uint16) (AdjVal[1] << 8);

    /* deactivation only possible if high speed limitation is activ */
    if (AVS_LLIM_GESHGBACT_U8 == 1)
    {
        /* check if value is greater than zero */
        if (val_u16 > 0)
        {
            /* assign value -> check if value is valid, happens during storing */
            AVS_LLIM_GESHGBDEACT_U16 = val_u16;
            /* CALL the TRIGGER to calculate the PIN */
            retVal = AVS_SET_I_SUCCEEDED_E;  /* external value within limits  */
        }
        else
        {
            /* external value not within specified window */
            retVal = AVS_SET_E_OUTOFRANGE_E;
        }
    }
    else
    {
        /* high speed limitation already deactivated */
        retVal = AVS_SET_E_INVALIDDATA_E;
    }

    return retVal;
}

/* write deactivation-flag of Legal-HGB to EEPROM */
uint LLim_StoreGesHGBDeAct (uint8* stOrder_u8)
{
    /* help variable for adjustable value */
    uint16  stVal_u16;
    uint16  code_u16;
    uint8   stMode_u8 = 0;
    uint    retVal = 0;
    uint8   stAtHelp_u8;

    if (LLim_stTrigger == 0)
    {
        /* check if lock time has expired and given value is correct */
        if (LLim_cntLckCnt_u16 == 0)
        {
            code_u16 = BasSvrAppl_Alg_GetCode(&stMode_u8,0);

            if (stMode_u8 == 1)
            {
                /* hard return, reason alg not finished */
                retVal = AVS_STORE_I_AGAIN_E;
                return retVal;
            }
            else
            {
                if (code_u16 == 0x0000)
                {
                    /* error at calculation of data */
                    retVal = AVS_STORE_E_ERROR_E;
                    return retVal;
                }
            }


            if (AVS_LLIM_GESHGBDEACT_U16 == code_u16)
            {
                LLim_cntAtCnt_u8 = 0;
                stVal_u16 = Eep_Write(EEP_LLIM_LLIM_CNTATTEMPT_U8, (void*) &LLim_cntAtCnt_u8, (uint8*) &LLim_Eep_OrdStat);
                if (stVal_u16 == EEP_WRITE_I_ACCEPTED)
                {
                    /* positive response */
                    retVal = AVS_STORE_I_AGAIN_E;
                    LLim_stTrigger = 6;
                }
                else
                {
                    /* negative response no writing to eep possible */
                    retVal = AVS_STORE_E_ERROR_E;
                }
            }
            else
            {
                /* check if same pin has been entered */
                stAtHelp_u8 = LLim_cntAtCnt_u8 % 3;

                switch(stAtHelp_u8)
                {
                    case 0:
                    {
                        /* pin entered the first time */
                        LLim_valOld[0] = AVS_LLIM_GESHGBDEACT_U16;
                        LLim_cntAtCnt_u8++;
                        stVal_u16 = Eep_Write(EEP_LLIM_LLIM_CNTATTEMPT_U8, (void*) &LLim_cntAtCnt_u8, (uint8*) &LLim_Eep_OrdStat);
                        if (stVal_u16 == EEP_WRITE_I_ACCEPTED)
                        {
                            /* positive response */
                            retVal = AVS_STORE_I_AGAIN_E;
                            LLim_stTrigger = 7;
                        }
                        else
                        {
                            /* negative response no writing to eep possible */
                            /* importent: counter should be decrease if no writing is accepted */
                            LLim_cntAtCnt_u8--;
                            retVal = AVS_STORE_E_ERROR_E;
                        }
                        break;
                    }
                    case 1:
                    {
                        /* check if second entry is same to first one */
                        if (AVS_LLIM_GESHGBDEACT_U16 != LLim_valOld[0])
                        {
                            LLim_valOld[1] = AVS_LLIM_GESHGBDEACT_U16;
                            LLim_cntAtCnt_u8++;
                            stVal_u16 = Eep_Write(EEP_LLIM_LLIM_CNTATTEMPT_U8, (void*) &LLim_cntAtCnt_u8, (uint8*) &LLim_Eep_OrdStat);
                            if (stVal_u16 == EEP_WRITE_I_ACCEPTED)
                            {
                                /* positive response */
                                retVal = AVS_STORE_I_AGAIN_E;
                                LLim_stTrigger = 7;
                            }
                            else
                            {
                                /* negative response no writing to eep possible */
                                /* importent: counter should be decrease if no writing is accepted */
                                LLim_cntAtCnt_u8--;
                                retVal = AVS_STORE_E_ERROR_E;
                            }
                        }
                        break;
                    }
                    case 2:
                    {
                        /* check if third entry is same to second or first */
                        if ((AVS_LLIM_GESHGBDEACT_U16 != LLim_valOld[0])
                           &&(AVS_LLIM_GESHGBDEACT_U16 != LLim_valOld[1]))
                        {
                            LLim_cntAtCnt_u8++;
                            LLim_valOld[0] = 0;
                            LLim_valOld[1] = 0;
                            switch (LLim_cntAtCnt_u8)
                            {
                                case 0:
                                {
                                    LLim_cntLckCnt_u16 = 0;
                                    break;
                                }
                                case 3:
                                {
                                    LLim_cntLckCnt_u16 = 600;
                                    break;
                                }
                                case 6:
                                {
                                    LLim_cntLckCnt_u16 = 1200;
                                    break;
                                }
                                case 9:
                                {
                                    LLim_cntLckCnt_u16 = 2400;
                                    break;
                                }
                                case 12:
                                {
                                    LLim_cntLckCnt_u16 = 4800;
                                    break;
                                }
                                case 15:
                                {
                                    LLim_cntLckCnt_u16 = 9600;
                                    break;
                                }
                                default:
                                {
                                    LLim_cntLckCnt_u16 = 15300;
                                    break;
                                }
                            }
                            stVal_u16 = Eep_Write(EEP_LLIM_LLIM_CNTATTEMPT_U8, (void*) &LLim_cntAtCnt_u8, (uint8*) &LLim_Eep_OrdStat);
                            if (stVal_u16 == EEP_WRITE_I_ACCEPTED)
                            {
                                /* positive response */
                                retVal = AVS_STORE_I_AGAIN_E;
                                LLim_stTrigger = 8;
                            }
                            else
                            {
                                /* negative response no writing to eep possible */
                                /* importent: counter should be decrease if no writing is accepted */
                                LLim_cntAtCnt_u8--;
                                retVal = AVS_STORE_E_ERROR_E;
                            }
                        }
                        break;
                    }
                    default:
                    {
                        /* reset value */
                        AVS_LLIM_GESHGBDEACT_U16 = 0;
                        /* do nothing */
                        /* wrong value has been entered, negative response */
                        retVal = AVS_STORE_E_WRONGCODE_E;
                        break;
                    }
                }
            }
        }
        else
        {
            /* reset value */
            AVS_LLIM_GESHGBDEACT_U16 = 0;
            /* lock count time still active */
            retVal = AVS_STORE_I_IDLE_E;
        }
    }

    if (LLim_stTrigger >= 6)
    {
        switch (LLim_Eep_OrdStat)
        {
            /* writing pending */
            case EEP_ORDSTAT_I_PENDING:
            {
                /* positive response */
                retVal = AVS_STORE_I_AGAIN_E;
                break;
            }
            /* reset if ok or failure */
            case EEP_ORDSTAT_I_SUCCEEDED:
            {
                if (LLim_stTrigger == 6)
                {
                    LLim_stTrigger = 0;
                    /* write value to eep */
                    AVS_LLIM_GESHGBACT_U8 = 0;
                    stVal_u16 = Eep_Write(EEP_LLIM_LLIM_STMAXGES_U8,(void*)&AVS_LLIM_GESHGBACT_U8,(uint8*)stOrder_u8);
                    /* check if writing to eep was accepted */
                    if (stVal_u16 == EEP_WRITE_I_ACCEPTED)
                    {
                        /* reset value */
                        AVS_LLIM_GESHGBDEACT_U16 = 0;
                        /* positive response */
                        retVal = AVS_STORE_I_ACCEPTED_E;
                    }
                    else
                    {
                        /* negative response no writing to eep possible */
                        retVal = AVS_STORE_E_ERROR_E;
                    }
                }
                else if (LLim_stTrigger == 7)
                {
                    /* wrong value has been entered, negative response */
                    LLim_stTrigger = 0;
                    /* reset value */
                    AVS_LLIM_GESHGBDEACT_U16 = 0;
                    retVal = AVS_STORE_E_WRONGCODE_E;
                }
                else if (LLim_stTrigger == 8)
                {
                    stVal_u16 = Eep_Write(EEP_LLIM_LLIM_CNTLOCK_U16, (void*) &LLim_cntLckCnt_u16, (uint8*) &LLim_Eep_OrdStat);
                    if (stVal_u16 == EEP_WRITE_I_ACCEPTED)
                    {
                        /* positive response */
                        LLim_stTrigger = 9;
                        retVal = AVS_STORE_I_AGAIN_E;
                    }
                    else
                    {
                        /* negative response no writing to eep possible */
                        LLim_stTrigger = 0;
                        retVal = AVS_STORE_E_ERROR_E;
                    }
                }
                else if (LLim_stTrigger == 9)
                {
                    /* wrong value has been entered, negative response */
                    LLim_stTrigger = 0;
                    /* reset value */
                    AVS_LLIM_GESHGBDEACT_U16 = 0;
                    retVal = AVS_STORE_E_WRONGCODE_E;
                }
                break;
            }
            case EEP_ORDSTAT_E_ABORTED:
            default:
            {
                /* negative response no writing to eep possible */
                if ((LLim_stTrigger > 6) && (LLim_stTrigger <= 9))
                {
                    /* importent: counter should be decrease if no writing is accepted */
                    LLim_cntAtCnt_u8--;
                }
                LLim_stTrigger = 0;
                retVal = AVS_STORE_E_ERROR_E;
                break;
            }
        }
    }

    return retVal;
}

/* callback function for first init of LLIM subblock */
uint8 LLim_CpDs_cbf (void)
{
    /* initialize varible with calibratable value */
    sint16 valInit_s16 = (sint16)RP_BasSvrAppl_EepLLimGes_C;
    uint8  order_st  = 0;
    /* write value to eep */
    Eep_Write(EEP_LLIM_LLIM_MAXGES_S16, (void*) &valInit_s16, (uint8*) &order_st);
    return (FALSE);
}


#endif

#endif
