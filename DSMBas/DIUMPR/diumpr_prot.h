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

#ifndef _DIUMPR_PROT_H                                 /* protect multiple includes              */
#define _DIUMPR_PROT_H

/**
 ***************************************************************************************************
 * \moduledescription
 * Diagnostic In Use Monitor Performance Ratio
 *
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */

#define DIUMPR_EMPTY            0x00u    /* init value for status array                            */
#define DIUMPR_NOTUSED          0xFFu
#define DIUMPR_RAT_MAX_VAL      0xFFFFu
#define DIUMPR_CNT_16_FUL       0xFFFFu /* 16 bit counter is full                                 */
#define DIUMPR_CNT_8_FUL        0xFFu   /* 8 bit counter is full                                  */

#define DIUMPR_SIG_UNUSED       0u       /* application value for unused signal                    */
#define DIUMPR_DFC_UNUSED       0u       /* DFC_Unused in application array                        */
#define DIUMPR_FID_UNUSED       0u       /* FId_Unused in application array                        */

#define DIUMPR_SHFT             0x01u    /* shift factor for division                              */
#define DIUMPR_SHFT_GROUP       0x01u    /* shift factor for division                              */

#define DIUMPR_FACT_RES_REV     8192u    /* resolution of ratio                                    */

#define DIUMPR_BYTE             0x08u    /* shift one Byte                                         */


/*
DIUMPR_tiContActv
+-----------+-----------+---------+----------+----------+-------+------+--------+
|           |           |         |          |          |       |      |        |
|Bit 7      |Bit6       |Bit5     |Bit4      |Bit3      |Bit2   |bit1  |bit0    |
|           |           |         |                                             |
|First Actv |Reserved   |Reserved |           Counter                           |
|Condition  |           |         |                                             |
+-----------+-----------+---------+----------+----------+-------+------+--------+
*/
#define DIUMPR_TICONT_FIRSTACTV 0x80u    /* Set the First activation condition is completed in
                                           internal array. This condition is used to use the
                                           counter for the second activation condition            */

#define DIUMPR_CNT_5_FUL        0x1Fu    /* all 5 bits of the 8 bit counter is full remaining bits
                                           are used for special purpose                           */


/*
DIUMPR_state =
+-----------+---------+-----------+---------+----------+----------+-----------+----------+
|           |         |           |         |          |          |           |          |
|Denominator|Numerator|Denominator|Numerator|first     |activation|Denominator|Numerator |
|counted    |counted  |locked     |Released |activation|condition |increasing |increasing|
|           |         |           |         |          |fulfilled |locked     |locked    |
|           |         | Srv7Visib |Z-flag   |          |          |           |          |
|           |         |/API       |/API     |          |          |           |          |
+-----------+---------+-----------+---------+----------+----------+-----------+----------+
      |          |          |           |         |          |           |         |
      |          |          |           |         |          |           |          \ _DIUMPR_NUMERATOR_INC_LCK_MSK
      |          |          |           |         |          |           |
      |          |          |           |         |          |            \ ___________DIUMPR_DENOM_INC_LCK_MSK
      |          |          |           |         |          |
      |          |          |           |         |           \ _______________________DIUMPR_ACTV_CON_MSK
      |          |          |           |         |
      |          |          |           |          \ __________________________________DIUMPR_FIRST_ACTV_MSK
      |          |          |           |
      |          |          |            \_____________________________________________DIUMPR_RLS_NUM_MSK
      |          |          |
      |          |           \_________________________________________________________DIUMPR_LCK_DENOM_MSK
      |          |
      |           \____________________________________________________________________DIUMPR_NUM_COUNTED_MSK
      |
      \________________________________________________________________________________DIUMPR_DENOM_COUNTED_MSK
*/

#define DIUMPR_NUMERATOR_INC_LCK_MSK            0x01u
#define DIUMPR_DENOM_INC_LCK_MSK                0x02u
#define DIUMPR_ACTV_CON_MSK                     0x04u
#define DIUMPR_FIRST_ACTV_MSK                   0x08u
#define DIUMPR_RLS_NUM_MSK                      0x10u
#define DIUMPR_LCK_DENOM_MSK                    0x20u
#define DIUMPR_NUM_COUNTED_MSK                  0x40u
#define DIUMPR_DENOM_COUNTED_MSK                0x80u

/*
DIUMPR_Ctl.DFC_..._C =
7 6 5 4 3 2 1 0
x x x x x x x x
| | | | | | | |
| | | | | | | \__ Numerator release by API required
| | | | | | |     DIUMPR_RLS_NUM_BY_API_MSK
| | | | | | |
| | | | | | \____ 500 Miles Denominator activated for this record
| | | | | |       DIUMPR_CFG_ENABLE_500MD_MSK
| | | | | |
| | | | | \______ physical release by API required
| | | | |         DIUMPR_RLS_PHY_BY_API_MSK
| | | | |
| | | | \________ Evap Denominator activated for this record
| | | |           DIUMPR_CFG_ENABLE_EVAPDEN_MSK
| | | |
| | | \__________ ColdStart Denominator activated for this record
| | |             DIUMPR_CFG_ENABLE_CLDSTRTDEN_MSK
| | |
|  \_\____________ unused
|
\_________________ physical exclusive release by API (without General Denominator)
                   DIUMPR_RLS_PHY_EXCL_MSK

*/

#define DIUMPR_RLS_NUM_BY_API_MSK            0x01u
#define DIUMPR_CFG_ENABLE_500MD_MSK          0x02u
#define DIUMPR_RLS_PHY_BY_API_MSK            0x04u
#define DIUMPR_CFG_ENABLE_EVAPDEN_MSK        0x08u
#define DIUMPR_CFG_ENABLE_CLDSTRTDEN_MSK     0x10u
#define DIUMPR_RLS_PHY_EXCL_MSK              0x80u


/* convert difference time to timer resolution  (/100000 = int resolution equal to 100 ms */
/* MISRA RULE 4.9 VIOLATION:   Macro is used to enhance readability and to avoid
                                explicit function call  */
#define DIUMPR_CnvUS2Res(tiUs)                  ((tiUs) /100000uL)




/*
DIUMPR_stSigActv_CA =

7 6 5 4 3 2 1 0
x x x x x x x x
| | | | | | | |
| | | | | | | \__ physical activity at first detection
| | | | | | |     DIUMPR_PHY_ACTV_TYP_ONCE_MSK
| | | | | | |
| | | | | | \____ enable specific 500 miles denominator
| | | | | |       DIUMPR_ENABLE_500D_MSK
| | | | | |
| | | | | \______ ignore continuous activation
| | | | |         DIUMPR_PHY_ACTV_TYP_NO_CONT_TI_MSK
| | | | |
| | | | \________ enable specific Evap denominator
| | | |           DIUMPR_ENABLE_EVAPDEN_MSK
| | | |
| | | \__________ enable specific ColdStart denominator
| | |             DIUMPR_ENABLE_CLDSTRTDEN_MSK
| | |
\_\_\____________ not used

*/
#define DIUMPR_PHY_ACTV_TYP_ONCE_MSK         0x01u
#define DIUMPR_ENABLE_500D_MSK               0x02u

/* If bit 2 is set, continuous activation condition is ignored and
   only cumulative time is considered for activation */
#define DIUMPR_PHY_ACTV_TYP_NO_CONT_TI_MSK   0x04u

#define DIUMPR_ENABLE_EVAPDEN_MSK            0x08u
#define DIUMPR_ENABLE_CLDSTRTDEN_MSK         0x10u


/*
DIUMPR_st500MD / DIUMPR_state500MD =
+--------------+---+---+---+---+---+---+---+
| general      |                           |
| denominator  |    500 miles counter      |
| incremented  |                           |
| since last   |     7-bit counter         |
| increment of |     (1 bit = 10km)        |
| denominator  |                           |
+--------------+---+---+---+---+---+---+---+
      |                      |
      |                       \ ___________________  DIUMPR_500MD_CTR_MSK
      |
       \ __________________________________________  DIUMPR_500MD_GDINC_MSK

*/
#define DIUMPR_500MD_GDINC_MSK         0x80u
#define DIUMPR_500MD_CTR_MSK           0x7Fu

/*
DIUMPR_stEvapMon =

7 6 5 4 3 2 1 0
x x x x x x x x
| | | | | | | |
| | | | | | | \__ Cumulative time condition fulfilled
| | | | | | |     DIUMPR_TI_CUM_COND_MSK
| | | | | | |
| | | | | | \____ Cold start condition fulfilled
| | | | | |       DIUMPR_CLDSTRT_COND_MSK
| | | | | |
| | | | | \______ Monitoring inhibited for the driving cycle
| | | | |         DIUMPR_LCK_EVAPMON_MSK
| | | | |
| | | | \________ Evap conditions met
| | | |           DIUMPR_EVAP_COND_MSK
| | | |
| | | \__________ Engine start met
| | |             DIUMPR_VLD_ENGSTRT_MSK
| | |
| | \____________ Cold start evaluation passed
| |               DIUMPR_CLDSTRT_EVAL_PASSED_MSK
| |
| \______________ Propulsion system inactive time condition fulfilled
|                 DIUMPR_TIPRPSYSOFF_COND_MSK
|
\________________ Propulsion system inactive evaluation passed
                  DIUMPR_TIPRPSYSOFF_EVAL_PASSED_MSK
*/

#define DIUMPR_TI_CUM_COND_MSK              0x01u
#define DIUMPR_CLDSTRT_COND_MSK             0x02u
#define DIUMPR_LCK_EVAPMON_MSK              0x04u
#define DIUMPR_EVAP_COND_MSK                0x08u
#define DIUMPR_VLD_ENGSTRT_MSK              0x10u
#define DIUMPR_CLDSTRT_EVAL_PASSED_MSK      0x20u
#define DIUMPR_TIPRPSYSOFF_COND_MSK         0x40u
#define DIUMPR_TIPRPSYSOFF_EVAL_PASSED_MSK  0x80u


/*
DIUMPR_stCldStrtMon =

7 6 5 4 3 2 1 0
x x x x x x x x
| | | | | | | |
| | | | | | | \__ ColdStart Denominator released
| | | | | | |     DIUMPR_CLDSTRTDEN_COND_MSK
| | | | | | |
| | | | | | \____ Cold start evaluation done
| | | | | |       DIUMPR_CLDSTRTDEN_CLDSTRT_EVAL_PASSED_MSK
| | | | | |
| | | | | \______ Monitoring inhibited for the driving cycle
| | | | |         DIUMPR_CLDSTRTDEN_LCK_CLDSTRTMON_MSK
| | | | |
| | | | \________ Engine start met
| | | |           DIUMPR_CLDSTRTDEN_VLD_ENGSTRT_MSK
| | | |
\_\_\_\__________ unused

*/

#define DIUMPR_CLDSTRTDEN_COND_MSK                 0x01u
#define DIUMPR_CLDSTRTDEN_CLDSTRT_EVAL_PASSED_MSK  0x02u
#define DIUMPR_CLDSTRTDEN_LCK_CLDSTRTMON_MSK       0x04u
#define DIUMPR_CLDSTRTDEN_VLD_ENGSTRT_MSK          0x08u


/* encoding of DIUMPR_xSelDCYCond must match to verbal conversion in diumpr_pavast.xml */
/*  currently empty */

/*
 DIUMPR_CldStrtDenCldStrtTyp_C

  Physical Values               Coded Values                internal defines
  ==============================================================================================
  EOBD (ColdStart Denom)             0                      DIUMPR_CLDSTRTDEN_TYP_EOBD
  CARB (Evap Denom)                  1                      DIUMPR_CLDSTRTDEN_TYP_CARB

*/

#define DIUMPR_CLDSTRTDEN_TYP_EOBD    0x00u
#define DIUMPR_CLDSTRTDEN_TYP_CARB    0x01u


/* Only if DIUMPR_DATAFROMCAN_SC is enabled
DIUMPR_stEvapMonCmpl =

7 6 5 4 3 2 1 0
x x x x x x x x
| | | | | | | |
| | | | | | | \__ Evap conditions met
| | | | | | |     DIUMPR_EVAP_COND_CAN_MSK
| | | | | | |
| | | | | | \____ Monitoring inhibited for the driving cycle
| | | | | |       DIUMPR_LCK_EVAPMON_CAN_MSK
| | | | | |
| | | | | |
| | | | | |
| | | | | |
| | | | | |
| | | | | |
\_\_\_\_\_\________ Unused
*/

#define DIUMPR_EVAP_COND_CAN_MSK         0x01u
#define DIUMPR_LCK_EVAPMON_CAN_MSK       0x02u


/* Only if DIUMPR_DATAFROMCAN_SC is enabled
DIUMPR_stCldStrtMonCmpl =

7 6 5 4 3 2 1 0
x x x x x x x x
| | | | | | | |
| | | | | | | \__ ColdStart Denominator released
| | | | | | |     DIUMPR_CLDSTRTDEN_COND_CAN_MSK
| | | | | | |
| | | | | | \____ Monitoring inhibited for the driving cycle
| | | | | |       DIUMPR_CLDSTRTDEN_LCK_CLDSTRTMON_CAN_MSK
| | | | | |
| | | | | |
| | | | | |
| | | | | |
| | | | | |
| | | | | |
| | | | | |
\_\_\_\_\_\________ Unused

*/

#define DIUMPR_CLDSTRTDEN_COND_CAN_MSK                 0x01u
#define DIUMPR_CLDSTRTDEN_LCK_CLDSTRTMON_CAN_MSK       0x02u


/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
extern uint8 DIUMPR_stEnaPDTC; /* allow read access outside of diumpr */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
/* LIST_START: Functions must run in context of central cooperative DSM actor! */
void DIUMPR_Init(void);
void DIUMPR_Proc(void);
void DIUMPR_Clear_Proc(void);
void DIUMPR_FcmClear(void);
void DIUMPR_EvapDen_Proc(void);
void DIUMPR_CldStrtDen_Proc(void);
void DIUMPR_SaveStatus(void);
/* LIST_END: Functions must run in context of central cooperative DSM actor! */


uint DIUMPR_BinSearch(const uint16* adBuf, uint sizeBuf, uint numLookFor, uint* idx);
uint DIUMPR_GetScanState(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/* _DIUMPR_PROT_H                                                                                */
#endif
