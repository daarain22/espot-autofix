/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*--------------------------------------------------------------------------------------------------------------------
 * Content
 *
 * rba_IoExtFscSrv_MilliAmpere2Dac8Val       - convert mA  to DAC
 * rba_IoExtFscSrv_Dac8Val2MilliAmpere       - convert DAC to mA
 *
 * rba_IoExtFscSrv_MilliAmpereBoost2Dac4Val  - convert mA  to DAC
 * rba_IoExtFscSrv_Dac4Val2MilliAmpereBoost  - convert DAC to mA
 *
 * rba_IoExtFscSrv_NanoSeconds2TimerVal      - convert nS to TIM
 * rba_IoExtFscSrv_TimerVal2NanoSeconds      - convert TIM to nS
 *
 * rba_IoExtFscSrv_MilliVoltBoost2Dac8Val    - convert mV to REG
 * rba_IoExtFscSrv_Dac8Val2MilliVoltBoost    - convert REG to mV
 *
 *--------------------------------------------------------------------------------------------------------------------
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscSrv.h"
#ifdef RBA_IOEXTFSCSRV_ACTIVE
#include "rba_IoExtFscSrv_Prv.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

/**
 *********************************************************************************************************************
 * \brief      rba_IoExtFscSrv_MilliAmpere2Dac8Val
 *
 *             Calculate 8bit DAC value out of the fiven current. The dac value can be used fot he following registers
 *             typically used for the dacX_registers
 *
 * \note       given formular by chip specification
 *
 *                      (DAC_Value * 9.77mV - 250mV)                         I * Gain * Shunt + 250mV
 *                 I = -------------------------------    <=>   DAC_Value =  -------------------------
 *                             Gain * Shunt                                          9.77mV
 *
 * \note       Adaption for integer calculation:
 *
 *                              ( milliAmpere_s32 * milliGain_u16 * milliOhm_u16 )/1000 + 250000
 *                Dac8Val_s32 = -----------------------------------------------------------------
 *                                                               9770
 *
 * \note       Adaption for used calculation:
 *
 *                              ( ( milliAmpere_s32 * milliGain_u16) * (milliOhm_u16/10) ) /100 + 250000
 *                Dac8Val_s32 = ------------------------------------------------------------------------
 *                                                               9770
 *
 * \param [in] milliAmpere_s32 - current in mA,            e.g. 12,55A  = 12550
 * \param [in] milliOhm_u16    - Shunt impedance in mOhm,  e.g. 0,01Ohm = 10
 * \param [in] milliGain_u16   - gain in 10^-3,            e.g. 5,79    = 5790
 *
 * \return     DAC value (8-Bit)                           e.g. 0x64  (suported range 0x0A..0xFF)
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
uint8 rba_IoExtFscSrv_MilliAmpere2Dac8Val( sint32 milliAmpere_s32,
                                           uint16 milliOhm_u16,
                                           uint16 milliGain_u16
                                         )
{
    sint32  Dac8Val_s32;
    sint32  interim_s32;
    sint32  remainder_s32;

    /* ------------------------------------------------------------------------------------------------------------ */

    interim_s32    =  milliAmpere_s32 * (sint32)milliOhm_u16;
    interim_s32   *=  (sint32)milliGain_u16 / 10;
    interim_s32   /=  100;
    interim_s32   +=  250000L;
    Dac8Val_s32    =  interim_s32 / 9770L;

    /* Round the decimals up or down */
    remainder_s32  =  interim_s32 - ( Dac8Val_s32 * 9770L );
    remainder_s32 /=  977L;

    /* the value in remainder_s32 is now 0..9  */
    if ( remainder_s32 >= 5 )
    {
        Dac8Val_s32 += 1;
    }

    /* limit register value to maximum value */
    if ( Dac8Val_s32 > 0xFF )
    {
        Dac8Val_s32 = 0xFF;
    }

    /* limit register value to minimum value */
    if ( Dac8Val_s32 < 0x0A )
    {
        Dac8Val_s32 = 0x0A;
    }

    return( (uint8)Dac8Val_s32 );
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief      rba_IoExtFscSrv_Dac8Val2MilliAmpere
 *
 *             Calculate current to 8bit DAC value (formula base don spec 2.2a)
 *             typically used for the dacX_registers
 *
 * \note       given formular by chip specification
 *
 *                      (DAC_Value * 9.77mV - 250mV)                         I * Gain * Shunt + 250mV
 *                 I = -------------------------------    <=>   DAC_Value =  -------------------------
 *                             Gain * Shunt                                          9.77mV
 *
 * \note       Adaption for integer calculation:
 *
 *                           ((DAC_Value * 9770) - 250000V) * 1000
 *                 I(mA) = ----------------------------------------
 *                                   milliGain * milliOhm_u16
 *
 *
 * \note       Range Check
 *
 *               numerator_s32  = ((sint32)dacval_u8 * 9770 ) - 250000 * 100;
 *               MIN  -15230000 =  (( 10 * 9770) - 250000) * 100
 *               MAX  224135000 =  ((255 * 9770) - 250000) * 100
 *
 *               divisor_s32    =  (sint32)(gain_u16 * rShunt_u16 / 10);
 *               MIN      5790  =   5790 * 10 / 10
 *               MAX     19250  =  19250 * 10 / 10
 *
 * \param [in] dacval_u8  = DAC value              ,  e.g. 65
 * \param [in] rShunt_u16 = Shunt impedance in mOhm,  e.g. 0,01Ohm =   10
 * \param [in] gain_u16   = gain in 10^-3,            e.g. 5,8     = 5800
 *
 * \return     current in mA
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
sint32 rba_IoExtFscSrv_Dac8Val2MilliAmpere(uint8  Dac8Val_u8,
                                           uint16 milliOhm_u16,
                                           uint16 milliGain_u16
                                          )
{
    sint32  numerator_s32;
    sint32  divisor_s32;

    /* ------------------------------------------------------------------------------------------------------------ */

    numerator_s32  = (((sint32)Dac8Val_u8 * 9770L) - 250000L) * 100L;
    divisor_s32    =  ((sint32)milliGain_u16  * (sint32)milliOhm_u16) / 10L;

    return( numerator_s32 / divisor_s32 );
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief      rba_IoExtFscSrv_MilliAmpereBoost2Dac4Val
 *
 *             Calculate boost current to 4bit DAC value (formula base don spec 2.2a)
 *
 * \note      given formular by chip specification
 *
 *                      (DAC_Value * 156.25mV - 250mV)                         I * Gain * Shunt + 250mV
 *                 I = --------------------------------    <=>   DAC_Value =  -------------------------
 *                                Gain * Shunt                                          156,25mv
 *
 * \note       Adaption for integer calculation:
 *
 *                              ( milliAmpere_s32 * Gain_u16 * milliOhm_u16 ) + 250000
 *                Dac8Val_s32 = --------------------------------------------------------
 *                                                       156250
 *
 * \param [in] milliAmpere_s32 - current in mA,            e.g. 42,19A  = 42190
 * \param [in] milliOhm_u16    - Shunt impedance in mOhm,  e.g. 0,01Ohm = 10
 *
 * \return     DAC value (4-Bit)                           e.g. 0x07
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
uint8 rba_IoExtFscSrv_MilliAmpereBoost2Dac4Val( sint32 milliAmpere_s32,
                                                uint16 milliOhm_u16
                                              )
{
    sint32  Dac4Val_s32;
    sint32  interim_s32;
    sint32  remainder_s32;

    /* ------------------------------------------------------------------------------------------------------------ */

    interim_s32    = milliAmpere_s32 * (sint32)milliOhm_u16;
    interim_s32   *= 2L ;                                         /* gain always 2 */
    interim_s32   += 250000L;
    Dac4Val_s32    = interim_s32 / 156250L;

    /* Round the decimals up or down */
    remainder_s32  = interim_s32 - ( Dac4Val_s32 * 156250L );
    remainder_s32 /= 15625L;                                      /* get the decimal behind the comma */

    /* the value in remainder_s32 is now 0..9 (1 decimals) */
    if ( remainder_s32 >= 5 )
    {
        Dac4Val_s32 += 1;
    }

    /* limit register content to uint8 range */
    if ( Dac4Val_s32 > 15 )
    {
        Dac4Val_s32 = 15;
    }

    return( (uint8)Dac4Val_s32 );
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief      rba_IoExtFscSrv_Dac4Val2MilliAmpereBoost
 *
 *             Calculate current to 8bit DAC value (formulr base don spec 2.2a)
 *
 *             ----------------------------------------------------------------------------------------------
 *                      (DAC_Value * 156,25mV - 250mV)                       I * Gain * Shunt + 250mV
 *                 I = -------------------------------    <=>   DAC_Value =  -------------------------
 *                             Gain * Shunt                                          156,25mV
 *             ----------------------------------------------------------------------------------------------
 *             Adaption for integer calculation:
 *
 *                           ((DAC_Value * 125250 - 250000V)
 *                 I(mA) = ----------------------------------------
 *                                   2 * milliOhm_u16
 *
 *             ----------------------------------------------------------------------------------------------
 * \param [in] dacval_u8  = DAC value              ,  e.g. 0x0D
 * \param [in] rShunt_u16 = Shunt impedance in mOhm,  e.g. 0,01Ohm =   10
 *
 * \return     current in mA                          e.g. 89063 mA
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
sint32 rba_IoExtFscSrv_Dac4Val2MilliAmpereBoost( uint8  Dac4Val_u8,
                                                 uint16 milliOhm_u16
                                               )
{
    sint32  numerator_s32;
    sint32  divisor_s32;

    /* ------------------------------------------------------------------------------------------------------------ */

    numerator_s32 = ( (sint32)Dac4Val_u8 * 156250L ) - 250000L ;
    divisor_s32   =  2L * (sint32)milliOhm_u16;

    return( numerator_s32 / divisor_s32 );
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief      rba_IoExtFscSrv_TimerVal2NanoSeconds
 *
 * \param [in] timerval_u16       = machine coded Timer value
 * \param [in] prescaler_u8       = prescaler
 *
 * \return     sint32     time in nanoseconds
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
sint32 rba_IoExtFscSrv_TimerVal2NanoSeconds(uint16 timerval_u16,
                                            uint8  prescaler_u8
                                           )
{
    sint32 ns_s32;

    /* ------------------------------------------------------------------------------------------------------------ */

    /* MR12 RULE 10.8 VIOLATION:  casting to signed required because of interface */
    ns_s32  = (sint32)(timerval_u16 * RBA_IOEXTFSCSRV_DEVICE_CLOCK_PRESCALER * 1000u);
    ns_s32 /= (sint32)RBA_IOEXTFSCSRV_DEVICE_CLOCK;
    ns_s32 *= (sint32)prescaler_u8;

    return( ns_s32 );
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief      rba_IoExtFscSrv_NanoSeconds2TimerVal
 *
 * \param [in] ns_s32             = time ins ns
 * \param [in] prescaler_u8       = prescaler
 *
 * \return     uint16 machine coded Timer value
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
uint16 rba_IoExtFscSrv_NanoSeconds2TimerVal(sint32 ns_s32,
                                            uint8  prescaler_u8
                                           )
{
    uint32 timerval_u32;

    /* ------------------------------------------------------------------------------------------------------------ */

    timerval_u32  = (uint32)( ((uint32)ns_s32 + prescaler_u8) / prescaler_u8 );
    timerval_u32 *= RBA_IOEXTFSCSRV_DEVICE_CLOCK;
    timerval_u32 /= RBA_IOEXTFSCSRV_DEVICE_CLOCK_PRESCALER;
    timerval_u32 /= 1000uL;

    return ((uint16)timerval_u32);
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief      rba_IoExtFscSrv_MilliVoltBoost2Dac8Val
 *
 *             The formula is out of the chip manual
 *
 *                                                        VBoost      VBoost       milliVolt_s32     milliVolt_s32*100
 *             VBoost = DAC_Val * 312.5mV ==> DAC_Val = ---------- = ---------- = --------------- = -------------------
 *                                                       312.5mV      0,3125 V     312,5 V                31250
 *             ----------------------------------------------------------------------------------------------
 * \param [in] milliVolt_s32   - voltage in mV,            e.g. 28V     = 28000
 *
 * \return     DAC value (16-Bit)
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
uint16 rba_IoExtFscSrv_MilliVoltBoost2Dac8Val(sint32 milliVolt_s32)
{
    sint32  Dac8Val_s32;
    sint32  interim_s32;
    sint32  remainder_s32;

    /* ------------------------------------------------------------------------------------------------------------ */

    interim_s32   = milliVolt_s32 * 100;

    Dac8Val_s32   = interim_s32 / 31250;
    remainder_s32 = interim_s32 - ( Dac8Val_s32 * 31250);

    /* Round the decimals up or down */
    remainder_s32 = remainder_s32 / 3125;

    /* the value in remainder_s32 is now 0..10 */
    if ( remainder_s32 >= 5 )
    {
        Dac8Val_s32 += 1;
    }

    /* limit register content to maximum Voltage (65V) of the chip */
    if ( Dac8Val_s32 > 208 )
    {
        Dac8Val_s32 = 208;
    }

    /* limit register content to minimum Voltage (2,5V) of the chip */
    if ( Dac8Val_s32 < 0x08 )
    {
        Dac8Val_s32 = 0x08;
    }
    return( (uint16)Dac8Val_s32 );
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief      rba_IoExtFscSrv_Dac8Val2MilliVoltBoost
 *
 *             The formula is out of the chip manual
 *
 *
 *             VBoost = DAC_Val * 312.5mV
 *
 *             ----------------------------------------------------------------------------------------------
 * \param [in] DAC value (8-Bit)
 *
 * \return     milliVolt_s32   - voltage in mV,            e.g. 28V     = 28000
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
sint32 rba_IoExtFscSrv_Dac8Val2MilliVoltBoost(uint8 Dac8Val_u8)
{
    sint32 boostvol;

    /* ------------------------------------------------------------------------------------------------------------ */

    boostvol = (sint32)Dac8Val_u8 * 3125;
    boostvol = boostvol / 10;     /*  adjust the value to mv */

    return(boostvol);
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"


/* RBA_IOEXTFSCSRV_ACTIVE */
#endif
