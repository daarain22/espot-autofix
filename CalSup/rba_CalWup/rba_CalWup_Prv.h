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
</RBHead>*/

#ifndef RBA_CALWUP_PRIV_H
#define RBA_CALWUP_PRIV_H

/*!
 * \rba_comp rba_CalWup
 *  @{
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
//could be configureable
#define RBA_CALWUP_TIMER_START  6000


/* This define is in us (micro seconds), it defines a relative time, used to program a timer to
   start the process "CalWup_Wd_Proc" after programming the alarm. After that 72ms the answer
   is programmed to the TX Ram of the SPI sequence. The sequence is not transmitted!!             */
#define RBA_CALWUP_GET_REQUEST_SCHEDULE_TIME                                         72000UL
/* This define is in us (micro seconds), it defines a relative time, used to program a timer to
   start the process "CalWup_Wd_Proc" after programming the alarm. After that 8ms the answer
   programmed before to the TX Ram is transmitted via SPI.
   All in all an answer is transmitted and a new one received after 72ms + 8ms = 80ms             */
#define RBA_CALWUP_ANSWER_SCHEDULE_TIME                                               4000UL

/* This define is in us (micro seconds), it defines a relative time, from the answer (n) and
   query (n+1) till the answer (n+1) and query (n+2). That means that a correct answer have to be
   given after 73,6 ms to 87,6 ms (answering window is 14ms) after receiving the last query.
   This software will give the answer exactly in the middle of that window after 80ms             */
#define RBA_CALWUP_WD_RESPONSE_TIME                                                  80000UL

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/
typedef enum
{
    RBA_CALWUP_GET_QUESTION_E,
    RBA_CALWUP_TRANSMIT_ANSWER_E
}rba_CalWup_ExtWdtComSt_ten;

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */
#define  RBA_CALWUP_START_SEC_VAR_CLEARED_8
#include RBA_CALWUP_MEMMAP_H
extern uint8 rba_CalWup_stWDA_u8;
#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_8
#include RBA_CALWUP_MEMMAP_H

#define  RBA_CALWUP_START_SEC_VAR_CLEARED_16
#include RBA_CALWUP_MEMMAP_H
#if (RBA_CALWUP_DEBUGENABLE == STD_ON)
extern uint16 rba_CalWup_DisableResetDebug_u16;
#endif
#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_16
#include RBA_CALWUP_MEMMAP_H

#define  RBA_CALWUP_START_SEC_VAR_CLEARED_32
#include RBA_CALWUP_MEMMAP_H
extern uint32               rba_CalWup_Timer10ms_u32;
extern uint32               rba_CalWup_tiRespTime_u32;
extern uint32               rba_CalWup_stStartCore_u32;
#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_32
#include RBA_CALWUP_MEMMAP_H

#define  RBA_CALWUP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_CALWUP_MEMMAP_H
extern rba_CalWup_ExtWdtComSt_ten rba_CalWup_stExtWdtCom_en;
extern WdgIf_RequestType_t  rba_CalWup_QueryResult_st;
# define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
# include RBA_CALWUP_MEMMAP_H

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
#define  RBA_CALWUP_START_SEC_CODE
#include RBA_CALWUP_MEMMAP_H
/* rba_CalWup Timer functions */
extern void   rba_CalWup_Timer10ms(void);
extern void   rba_CalWup_WaitTimeout(void);
extern uint32 rba_CalWup_GetTimer(void);

/* rba_CalWup Watchdog functions */
extern void   rba_CalWup_ExtWdtCom_Init(void);
extern void   rba_CalWup_ExtWdtCom2ms_Proc(void);
extern uint32 rba_CalWup_PerformCorrAnsw(uint32 numQuery_u32);

/* rba_CalWup Statemachine functions */
extern uint32 rba_CalWup_Finish (void);
extern void rba_CalWup_Statemachine_Init (void);
extern void rba_CalWup_Statemachine (void);
extern void rba_CalWup_PowerSupplyShutOff(void);

/* rba_CalWup Os functions */
extern void rba_CalWup_Last10msTask_Proc(void);
extern void rba_CalWup_Last_Proc_IniEnd(void);
extern void rba_CalWup_Last_Proc_Ini(void);
#if ( RBA_CALWUP_USERSHUTDOWN_ENABLE == STD_ON)
extern void rba_CalWup_Reset_Proc(void);
extern void rba_CalWup_Shutdown_Proc(void);
#endif
#define  RBA_CALWUP_STOP_SEC_CODE
#include RBA_CALWUP_MEMMAP_H

/* RBA_CALWUP_PRIV_H */
#endif
/*! @} */
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
