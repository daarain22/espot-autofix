/* EasyCASE V6.5 02/13/2012 15:19:10 */
/* EasyCASE O
If=vertical
LevelNumbers=no
LineNumbers=yes
Colors=16777215,0,12582912,12632256,0,0,0,16711680,8388736,0,33023,32768,0,0,0,0,0,32768,12632256,255,65280,255,255,16711935
ScreenFont=Courier New,Standard,90,4,-12,0,400,0,0,0,0,0,0,3,2,1,49,96,96
PrinterFont=Arial,,110,4,-89,0,400,0,0,0,0,0,0,3,2,1,34,600,600
LastLevelId=526 */
/* EasyCASE ( 1
   Query-/response Communication */
/* EasyCASE ( 399
   MoCCom_Co */
/*
 **********************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 *********************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *
 **********************************************************************
 */

/**
 *********************************************************************
 *
 * Query response communication with Monitoring Module
 *
 *********************************************************************
 */
/* EasyCASE ( 4
   Include */
/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "common.h"
#include "moccom_co_inf.h"
/* EasyCASE ) */
/* EasyCASE ( 6
   Declarations */
/* EasyCASE < */
/*
 *********************************************************************
 * Defines
 *********************************************************************
 */
/* workaround for undefined requirement of query-/response-communication */
#define DVE_ENABLE_PS
#define DVE_DISABLE_PS
/* END OF WORKAROUND */

/*
 * the value is defined as the response time of the MM communication
 * for incrementing the error counter
 * value in us
 */
#define MOCCOM_INIT_RESPTIME      1600UL

/*
 * the value represents a delay-time for the next scheduling of
 * query-response-communication; after that time the response is
 * copied to the SPI and the transfer will be initiated
 */
#define MOCCOM_SCHED_RECEIVE_QUERY 8000UL

/*
 * the value represents a delay-time for the next scheduling of
 * query-response-communication (response TOO_EARLY); after that
 * time response is sent and ideal time stamp is met (value in us)
 */
#define MOCCOM_SCHED_TOO_EARLY 60000UL

/*
 * the value represents a delay-time for the next scheduling of
 * query-response-communication (response IN_TIME); after that
 * time response is sent and ideal time stamp is met (value in us)
 */
#define MOCCOM_SCHED_IN_TIME 80000UL

/*
 * the value represents a delay-time for the next scheduling of
 * query-response-communication (response TOO_LATE); after that
 * time response is sent and ideal time stamp is met (value in us)
 */
#define MOCCOM_SCHED_TOO_LATE 100000UL

/*
 * the value represents the repeat-cycle of the CallBack-function
 */
#define MOCCOM_CYCLE_REPEAT        0UL   /* CallBack-Function is only once per activation */

/*
 * the value represents the timer-id of the ERCOS-kernel which is
 * used for the CallBack-function
 */
#define MOCCOM_CALLBACKTIMERID    0UL

/*
 * the value is defined as the response time of the MM communication
 * during the drive mode; value in us
 */
#define MOCCOM_DRVMOD_RESPTIME 75200UL

/*
 * if any error counter reaches this value, the injection units must
 * turned off.
 */
#define MOCCOM_MM_STATUS_LIMIT_ERRORS 0x5U

/*
 * this is the maximum for any error counter of the MM communication
 */
#define MOCCOM_MAX_ERRORS 0x7U

/*
 * If the error counter of the SPI-communication gets this value, a
 * recovery must be activated.
 */
#define MOCCOM_MM_SPI_LIMIT_ERRORS 0x4U

/*
 * represents the the difference of the monitoring module error counter between
 * the last two monitoring cycles if the last response was set too early
 */
#define MOCCOM_ERR_DIFF_EARLY -1L

/*
 * represents the limit of number of responses which can be set too early and
 * there is no fault reaction triggered by the monitoring module
 */
#define MOCCOM_ERR_LIM_EARLY 0x3U

/*
 * represents the the difference of the monitoring module error counter between
 * the last two monitoring cycles if the last response was set too late */
#define MOCCOM_ERR_DIFF_LATE -2L

/*
 * represents the limit of number of responses which can be set too late and
 * there is no fault reaction triggered by the monitoring module
 */
#define MOCCOM_ERR_LIM_LATE 0x2U

/*
 * represents the the difference of the monitoring module error counter between
 * the last two monitoring cycles if the last response was set correct in time
 * but not correct in value
 */
#define MOCCOM_ERR_DIFF_INCOR -1L

/*
 * represents the limit of number of responses which can be set correct in time
 * but not correct in value and there is no fault reaction triggered by the
 * monitoring module
 */
#define MOCCOM_ERR_LIM_INCOR 0x3U

/*
 * the value represents the defined incorrect response which is sent to the external watchdog.
 */
#define MOCCOM_INCORRECT_RESPONSE 0x0

/*
 * report the status of the query-/response communication
 */
#define MOCCOM_ERRCNT_NPL_MSK 0x01U /* error counter not plausible */
#define MOCCOM_ERRCNT_ERR_MSK 0x08U /* permanent error */

#define MOCCOM_MMRESPCNT_CORRECT  0x03    /* check to counter for receiving the 4 response bytes */

/*
 * report the status of the SPI-communication
 */
#define MOCCOM_SPI_NPL_MSK 0x10U /* error counter not plausible */
#define MOCCOM_SPI_ERR_MSK 0x80U /* permanent error */

/* Offset to ...*/
#define MOCCOM_SOPACTVOFFSET 10U

/* Initialisation values for ctDiffErr */
#define MOCCOM_CTDIFFERRONE 1    /* Ini value for ctDiffErr                                      */
#define MOCCOM_CTERRMMINI   2    /* Ini value for MoCCom_ctErrMMOld                              */
/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

__PRAGMA_USE__moc__10ms__RAM__x8__START

static MoCCom_ComState_t MoCCom_stComState; /*current state of communication to monitoring module*/

static MoCCom_CheckState_t MoCCom_stCheckState; /* Implementation of state machine which checks
                                            the Monitoring module */
__PRAGMA_USE__moc__10ms__RAM__x8__END
/* EasyCASE > */
/* EasyCASE ) */
/* EasyCASE ( 382
   Level 3 */
/* EasyCASE ( 2
   MoCCom_Co_Proc_Ini */
/* EasyCASE F */
/**
 *********************************************************************
 * MoCCom_Co_Proc_Ini - Initialize the watchdog communication.
 *
 * This function initializes the error counters, state machine,
 * timestamps and all used global variables of the watchdog
 * communication
 *
 *********************************************************************
 */
void MoCCom_Co_Proc_Ini(void)
   {
   /* initialize complement of status of query-/response communication */

   MoCCom_stCpl        = ~MO_ZERO;

   /* initialize complement of error counter for checking the external watchdog*/

   MoCCom_ctErrFCCpl   = ~MO_ZERO;

   /* initialize the copy of the error counter out of the monitoring module for
    * the previous monitoring cycle
    */
   MoCCom_ctErrMMOld   = MOCCOM_CTERRMMINI;

   /* initialize state machine for query-/response-communication */
   MoCCom_stComState   = MOCCOM_RECEIVING_QUERY;

   /* initialize state machine for checking the monitoring module */
   MoCCom_stCheckState = MOCCOM_COR_IN_TIME_AND_VALUE_1;

   /* initialize query and response */
   MoCCom_Response     = MOCCOM_INCORRECT_RESPONSE;
   }
/* EasyCASE ) */
/* EasyCASE ( 3
   MoCCom_Co_Proc */
/* EasyCASE F */
/**
 *********************************************************************
 * MoCCom_Co_Proc - Process for the watchdog communication.
 *
 * The process contains a state machine (variable MoCCom_stComState)
 * which controls the communication with the monitoring module.
 * It calculates the response using the query of the external
 * monitoring module.
 *
 *
 * ATTENTION: The whole check cycle is about 80ms. It is not allowed
 *            to change this value, because the source-code has
 *            to be changed according to timeslot-changes.
 *
 *********************************************************************
 */
void MoCCom_Co_Proc(void)
   {
   /* EasyCASE ( 47
      Variables */
   sint32   ctDiffErr;     /* Difference between expected and received error counter
                              from monitoring module */
   bool   stNextState;     /* Indicator if next state in query/response-communication is required*/
   uint8  stQueryErr;      /* state of communication via SPI-subsystem to the monitoring module  */
   uint32 tiNextSchedTime; /* delay-time to activate query-/response-communication next time     */

   /* Initialization of the variables */
   ctDiffErr       = MO_ZERO;
   stNextState     = FALSE;
   stQueryErr      = MO_ZERO;
   /* tiNextSchedTime: will be overwritten, must be initialized due to MISRA */
   tiNextSchedTime = MO_ZERO;
   /* EasyCASE ) */
   /* EasyCASE ( 61
      Check of double storage */
   /*
    * Consistency check of double storage
    */
   if ((MoCCom_stCpl         == (uint8)~MoCCom_st)          &&
       (MoCCom_ctErrFCCpl    == (uint8)~MoCCom_ctErrFC)    &&
       (MoCSOP_stRdyCpl      == (uint8)~MoCSOP_stRdy)     &&
       (MoCSOP_stActCpl      == (uint8)~MoCSOP_stAct))
      {
      /* variables are consistent ==> continue with program */
      }
   else
      {
      /* EasyCASE ( 121
         request error reaction */
      /* Resets are currently disabled for this prototype version */
      /*----------------------------------------------------------*/

      /* Irreversible error -> perform reset */

      /* Reset_SWResetRequest((uint8) RESET_SWRESET_MOC,
                              (uint16) RESET_SWRESET_CPLCHK_FAILED,
                              (uint32) MoCCom_stComState);   */

      /* EasyCASE ) */
      }
   /* EasyCASE ) */
   if (MoCSOP_stAct != FALSE)
      {
      /* shut off path test is active */
      /* increment counter  */
      MoCCom_ctSOPTstActv++;
      if (MoCCom_ctSOPTstActv > ( MoCSOP_ctDebSOPTst_C + MOCCOM_SOPACTVOFFSET ))
         {
         /* Resets are currently disabled for this prototype version */
         /*----------------------------------------------------------*/

         /* Shut-off-path test did not finish in time -> Reset */

         /* Reset_SWResetRequest(RESET_SWRESET_MOC,
                                 RESET_SWRESET_MOCCOM_CTSOPTST,
                                 MoCCom_ctSOPTstActv); */
         }
      }
   else
      {
      /* shut off path test not active */
      /* do normal query-response-communication */
      /* EasyCASE ( 190
         perform query-/response-communication */
      /* toggle between SPI-activation and
       * evaluation of the new query
       */
      if (MoCCom_stComState == MOCCOM_RECEIVING_QUERY)
         {
         /* EasyCASE ( 352
            get new query and expand it */
         /* receive query from SPI and expand it to 32-Bit */

         stQueryErr = MoCCom_ReceiveQuery(MOCCOM_DRVMOD_RESPTIME);
         /* EasyCASE ) */
         /* EasyCASE ( 474
            last transmission correct ? */
         if ((stQueryErr == VALID)
             &&
             (MoCCom_stMmRespCnt != MOCCOM_MMRESPCNT_CORRECT))
            {
            /*
            Counter for counting the number of corrections of the response counter.
            It's necessary, if the response data to the monitoring module arrives
            at the edge of the time window.
            */
            MoCCom_ctCorRespCnt++;
            /* EasyCASE - */
            /* activate task relative after MOCCOM_SCHED_RECEIVE_QUERY */
            tiNextSchedTime = MOCCOM_SCHED_RECEIVE_QUERY;
            /* EasyCASE ( 509
               Set Response Time new */
            /* set the response-time */
            stQueryErr = (WdgIf_Rb_SetResponseTime(MOCCOM_DRVMOD_RESPTIME) == E_NOT_OK) ? FALSE : TRUE;
            if (stQueryErr == FALSE)
               {
               /* error occured; Try to synchronize during
                * next activation of MoCCom_Proc
                */
               MoCCom_ctErrSPI++;
               }
            else
               {
               /* Response-time is set; Check synchronizing during
                * next activation of MoCCom_Proc if necessary
                */
               if (MoCCom_ctErrSPI > 0)
                  {
                  /*decrement SPI-errorcounter */
                  MoCCom_ctErrSPI--;
                  }
               else
                  {
                  /* do nothing */
                  }
               }
            /* EasyCASE ) */
            }
         else
            {
            /* EasyCASE ( 498
               check last transmission */
            /*
            during next activation the new
            response has to be send
            */
            MoCCom_stComState = MOCCOM_SENDING;
            /* EasyCASE - */
            /* the state-machine is healing the error counter in the MM
             * to zero and then starts checking the MM by using different
             * error-features. The reaction of the MM is checked by
             * comparing the error counter of the MM and a calculated
             * value in the controller
             *
             * error counter
             * monitoring module
             *
             *   ^
             *   |
             *   |
             * 2 |                         _____
             *   |                        |     |
             * 1 |            _____       |     |_____        _____
             *   |           |     |      |           |      |     |
             *   |___________|_____|______|___________|______|_____|___________
             *   TT    TT    TE    TT    TL    TT    TT     FT     TT          t
             *
             *   <---------------------- period ------------------->
             *
             *   tt: response True,  on  Time
             *   te: response True,  too Early
             *   tl: response True,  too Late
             *   ft: response False, on  Time
             *
             */
            if (stQueryErr == VALID)
               {
               /* reception of query was successful
                * check error-counter
                */
               /* EasyCASE ( 499
                  checking MM by state machine */
               switch (MoCCom_stCheckState)
                  {
                  case MOCCOM_COR_IN_TIME_AND_VALUE_1:
                     /* EasyCASE ( 500
                        MOCCOM_COR_IN_TIME_AND_VALUE_1 */
                     ctDiffErr = (sint32)MOCCOM_CTDIFFERRONE;
                     if (MoCCom_ctErrMM == MO_ZERO)
                        {
                        /* error counter is correct -> next state */
                        stNextState = TRUE;
                        }
                     break;
                     /* EasyCASE ) */
                  case MOCCOM_COR_IN_TIME_AND_VALUE_2:
                     /* EasyCASE ( 501
                        MOCCOM_COR_IN_TIME_AND_VALUE_2 */
                     /* there is no difference for the error counter */
                     ctDiffErr = MO_ZERO;
                     if (MoCCom_ctErrMM == MO_ZERO)
                        {
                        /* error counter is correct -> next state */
                        stNextState = TRUE;
                        }
                     else
                        {
                        /* special case MOCCOM_COR_IN_TIME_AND_VALUE_2:
                         * in this case the error counter shall be equal to the previous value.
                         * if the response is incorrect (time or value) the state is set to
                         * the initial value, because the error counter is now different to
                         * the previous value
                         * required in case of healing the error counter during initialization
                         */
                        /* EasyCASE - */
                        MoCCom_stCheckState = MOCCOM_COR_IN_TIME_AND_VALUE_1;
                        }
                     break;
                     /* EasyCASE ) */
                  case MOCCOM_COR_IN_TIME_AND_VALUE_3:
                     /* EasyCASE ( 502
                        MOCCOM_COR_IN_TIME_AND_VALUE_3 */
                     ctDiffErr = (sint32)MOCCOM_CTDIFFERRONE;
                     if (MoCCom_ctErrMM == MO_ZERO)
                        {
                        /* error counter is correct -> next state */
                        stNextState = TRUE;
                        }
                     break;
                     /* EasyCASE ) */
                  case MOCCOM_COR_IN_TIME_AND_VALUE_4:
                     /* EasyCASE ( 503
                        MOCCOM_COR_IN_TIME_AND_VALUE_4 */
                     ctDiffErr = (sint32)MOCCOM_CTDIFFERRONE;

                     /* in this states the error counter MoCCom_ctErrFC must be decremented by 1 */
                     if (MoCCom_ctErrMM == MO_ZERO)
                        {
                        /* error counter is correct -> next state */
                        stNextState = TRUE;
                        }
                     break;
                     /* EasyCASE ) */
                  case MOCCOM_TOO_EARLY:
                     /* EasyCASE ( 504
                        MOCCOM_TOO_EARLY */
                     /* check the change of the monitoring module error counter
                      * due to the calculation of the correct error counter by
                      * (MoCCom_ctErrMMOld - MoCCom_ctErrMM) == ctDiffErr
                      * the result is negativ in case of wrong answers.
                      * reason: MoCCom_ctErrMM is incremented in case of error
                      *         MoCCom_ctErrMMOld keeps the error counter of previous state
                      */
                     /* EasyCASE - */
                     ctDiffErr = MOCCOM_ERR_DIFF_EARLY;
                     /* EasyCASE - */
                     /* go to the next state, if another irregular response
                      * would make the monitoring module turn off the
                      * injection units
                      */
                     if (((MoCCom_ctErrMMOld - MoCCom_ctErrMM) == ctDiffErr) ||
                         (MoCCom_ctErrMM > MOCCOM_ERR_LIM_EARLY))
                        {
                        /* transition must be executed */
                        stNextState = TRUE;
                        }
                     else
                        {
                        /* do nothing */
                        }
                     break;
                     /* EasyCASE ) */
                  case MOCCOM_TOO_LATE:
                     /* EasyCASE ( 505
                        MOCCOM_TOO_LATE */
                     /* check the change of the monitoring module error counter
                      * due to the calculation of the correct error counter by
                      * (MoCCom_ctErrMMOld - MoCCom_ctErrMM) == ctDiffErr
                      * the result is negativ in case of wrong answers.
                      * reason: MoCCom_ctErrMM is incremented in case of error
                      *         MoCCom_ctErrMMOld keeps the error counter of previous state
                      */
                     /* EasyCASE - */
                     ctDiffErr = MOCCOM_ERR_DIFF_LATE;
                     /* EasyCASE - */
                     /* go to the next state, if another irregular response
                      * would make the monitoring module turn off the
                      * injection units
                      */
                     if (  ((MoCCom_ctErrMMOld - MoCCom_ctErrMM) == ctDiffErr)
                         ||
                           (MoCCom_ctErrMM > MOCCOM_ERR_LIM_LATE))
                        {
                        /* transition must be executed */
                        stNextState = TRUE;
                        }
                     else
                        {
                        /* do nothing */
                        }
                     break;
                     /* EasyCASE ) */
                  case MOCCOM_COR_IN_TIME_INC_IN_VALUE:
                     /* EasyCASE ( 506
                        MOCCOM_COR_IN_TIME_INC_IN_VALUE */
                     /* check the change of the monitoring module error counter
                      * due to the calculation of the correct error counter by
                      * (MoCCom_ctErrMMOld - MoCCom_ctErrMM) == ctDiffErr
                      * the result is negativ in case of wrong answers.
                      * reason: MoCCom_ctErrMM is incremented in case of error
                      *         MoCCom_ctErrMMOld keeps the error counter of previous state
                      */
                     /* EasyCASE - */
                     ctDiffErr = MOCCOM_ERR_DIFF_INCOR;
                     /* EasyCASE - */
                     /* go to the next state, if another irregular response
                      * would make the monitoring module turn off the
                      * injection units
                      */
                     if (  ((MoCCom_ctErrMMOld - MoCCom_ctErrMM) == ctDiffErr)
                         ||
                           (MoCCom_ctErrMM > MOCCOM_ERR_LIM_INCOR))
                        {
                        /* transition must be executed */
                        stNextState = TRUE;
                        }
                     else
                        {
                        /* do nothing */
                        }
                     break;
                     /* EasyCASE ) */
                  default:
                     /* Resets are currently disabled for this prototype version */
                     /*----------------------------------------------------------*/

                     /* this state is impossible concerning the state machine */

                     /* Reset_SWResetRequest((uint8) RESET_SWRESET_MOC,
                                             (uint16) RESET_SWRESET_ILLEGAL_SW_PATH,
                                             (uint32) MoCCom_stCheckState); */
                     break;
                  }
               /* EasyCASE ) */
               }
            else
               {
               /* reception of query was not successful
                * -> try to synchronize again
                */
               /* EasyCASE ( 507
                  synchronizing required */
               /* last transmission of response or
                * reception of the query or
                * setting response time
                * was not successful
                * -> try to set response-time again
                */
               MoCCom_stComState = MOCCOM_SYNCHRONIZING;
               /* EasyCASE ) */
               }
            /* EasyCASE ) */
            /* EasyCASE ( 357
               set next state for transmission */
            if (stNextState != FALSE)
               {
               if (MoCCom_stCheckState == MOCCOM_COR_IN_TIME_INC_IN_VALUE)
                  {
                  MoCCom_stCheckState = MOCCOM_COR_IN_TIME_AND_VALUE_1;
                  }
               else
                  {
                  MoCCom_stCheckState++;
                  }
               }
            else
               {
               /* do nothing; keep current state */
               }
            /* EasyCASE ) */
            /* EasyCASE ( 358
               handle error counter for controller */
            if ((MoCCom_ctErrMMOld - MoCCom_ctErrMM) == ctDiffErr)
               {
               /* EasyCASE ( 359
                  error counter matching */
               if (MoCCom_ctErrFC > 0)
                  {
                  /* decrement error counter */
                  MoCCom_ctErrFC--;
                  /* EasyCASE - */
                  /* storage of error-counter complement */
                  MoCCom_ctErrFCCpl = (uint8)~MoCCom_ctErrFC;
                  }
               else
                  {
                  /* do nothing */
                  }
               /* EasyCASE ) */
               }
            else
               {
               /* EasyCASE ( 360
                  error counter not matching */
               if (MoCCom_ctErrFC < MOCCOM_MAX_ERRORS)
                  {
                  /* increment error counter */
                  MoCCom_ctErrFC++;
                  /* EasyCASE - */
                  /* storage of error-counter complement */
                  MoCCom_ctErrFCCpl = (uint8)~MoCCom_ctErrFC;
                  }
               else
                  {
                  /* maximum reached; do nothing */
                  }
               /* EasyCASE ) */
               }
            /* EasyCASE ) */
            /* EasyCASE ( 361
               keep current error counter */
            /* keep current error counter of monitoring module */
            MoCCom_ctErrMMOld = MoCCom_ctErrMM;
            /* EasyCASE ) */
            /* EasyCASE ( 362
               set next schedule time */
            switch (MoCCom_stCheckState)
               {
               case MOCCOM_COR_IN_TIME_AND_VALUE_1:
               case MOCCOM_COR_IN_TIME_AND_VALUE_2:
               case MOCCOM_COR_IN_TIME_AND_VALUE_3:
               case MOCCOM_COR_IN_TIME_AND_VALUE_4:
                  /* set relative time for next scheduling of query-/response-communication */
                  tiNextSchedTime = MOCCOM_SCHED_IN_TIME - MOCCOM_SCHED_RECEIVE_QUERY;
                  break;
               case MOCCOM_TOO_EARLY:
                  /* set relative time for next scheduling of query-/response-communication */
                  tiNextSchedTime = MOCCOM_SCHED_TOO_EARLY - MOCCOM_SCHED_RECEIVE_QUERY;
                  break;
               case MOCCOM_TOO_LATE:
                  /* set relative time for next scheduling of query-/response-communication */
                  tiNextSchedTime = MOCCOM_SCHED_TOO_LATE - MOCCOM_SCHED_RECEIVE_QUERY;
                  break;
               case MOCCOM_COR_IN_TIME_INC_IN_VALUE:
                  /* set wrong response */
                  MoCCom_Response = MOCCOM_INCORRECT_RESPONSE;
                  /* EasyCASE - */
                  /* set relative time for next scheduling of query-/response-communication */
                  tiNextSchedTime = MOCCOM_SCHED_IN_TIME - MOCCOM_SCHED_RECEIVE_QUERY;
                  break;
               default:
                  /*
                   * this state is impossible concerning the state machine
                   */

                  /* Resets are currently disabled for this prototype version */
                  /*----------------------------------------------------------*/

                  /* Reset_SWResetRequest((uint8) RESET_SWRESET_MOC,
                                       (uint16) RESET_SWRESET_ILLEGAL_SW_PATH,
                                       (uint32) MoCCom_stCheckState); */
                  break;
               }
            /* EasyCASE ) */
            /* EasyCASE ( 363
               error handling */
            /* checking error counter for function controller
             * and monitoring module
             */
            if ((MoCCom_ctErrMM < MOCCOM_MM_STATUS_LIMIT_ERRORS) &&
                (MoCCom_ctErrFC < MOCCOM_MM_STATUS_LIMIT_ERRORS))
               {
               /* EasyCASE ( 364
                  switch on power stages */
               /* error counter lower than threshold
                * -> the injection units can be switched on
                * engine coordinator is triggered to switch
                * on the power stages if necessary
                */
               /* plausible-flag can be cleared */

               MoCCom_st    &= (uint8)~MOCCOM_ERRCNT_NPL_MSK;
               /* Double storage */
               MoCCom_stCpl = (uint8)~MoCCom_st;

               /* error-flag can be cleared */


               MoCCom_st    &= (uint8)~MOCCOM_ERRCNT_ERR_MSK;
               /* Double storage */
               MoCCom_stCpl = (uint8)~MoCCom_st;


               MoCSOP_stActvMsg = FALSE;
               /* EasyCASE ) */
               }
            else
               {
               /* EasyCASE ( 365
                  switch off power stages */
               /* EasyCASE < */
               /* one of the error counters greater than threshold
                * -> the injection units have to be switched off
                * engine coordinator is triggered to switch off
                * the power stages
                */
               /* plausible-flag and error flag  has to be set */
               MoCCom_st    |= (uint8)(MOCCOM_ERRCNT_NPL_MSK | MOCCOM_ERRCNT_ERR_MSK);
               /* Double storage */
               MoCCom_stCpl = (uint8)~MoCCom_st;

               MoCSOP_stActvMsg = TRUE;

               /* disable power stage reversible */

               DVE_DISABLE_PS
               /* EasyCASE > */
               /* EasyCASE ) */
               }
            /* checking if SPI-communication failed */
            if (MoCCom_stComState == MOCCOM_SYNCHRONIZING)
               {
               /* The response-time has to be set. If the error-counter for the SPI-
                * communication is greater than the limit, a reset of the controller
                * has to be executed.
                */
               if (MoCCom_ctErrSPI >= MOCCOM_MM_SPI_LIMIT_ERRORS)
                  {
                  /* EasyCASE ( 366
                     SPI-error-handling */
                  /* error-counter greater limit; SPI-communication
                   * does not work correctly
                   */
                  /* Set error- and not plausible-flags */
                  MoCCom_st    |=        MOCCOM_SPI_NPL_MSK | MOCCOM_SPI_ERR_MSK;
                  MoCCom_stCpl = (uint8)~MoCCom_st;


                  /* execute the fault reaction */

                  /* Resets are currently disabled for this prototype version */
                  /*----------------------------------------------------------*/

                  /* Reset_SWResetRequest(RESET_SWRESET_MOC,
                                       RESET_SWRESET_MOCCOM_SPI_ERROR,
                                       MoCCom_ctErrSPI); */
                  /* EasyCASE ) */
                  }
               else
                  {
                  /* EasyCASE ( 367
                     SPI-synchronizing */
                  /* error-counter less than the limit; Try to establish
                   * SPI-comminication again
                   */
                  /* reset error- and not plausible-flags */
                  /* error counter not plausible */

                  MoCCom_st    &= (uint8)~(MOCCOM_SPI_NPL_MSK | MOCCOM_SPI_ERR_MSK);
                  /* Double storage */
                  MoCCom_stCpl  = (uint8)~MoCCom_st;
                  /* EasyCASE - */
                  /* set the response-time */
                  stQueryErr = (WdgIf_Rb_SetResponseTime(MOCCOM_DRVMOD_RESPTIME) == E_NOT_OK) ? FALSE : TRUE;
                  if (stQueryErr == FALSE)
                     {
                     /* error occured; Try to synchronize during
                      * next activation of MoCCom_Proc
                      */
                     MoCCom_ctErrSPI++;
                     }
                  else
                     {
                     /* Response-time is set; Check sychronizing during
                      * next activation of MoCCom_Proc if necessary
                      */
                     if (MoCCom_ctErrSPI > 0)
                        {
                        /*decrement SPI-errorcounter */
                        MoCCom_ctErrSPI--;
                        }
                     else
                        {
                        /* do nothing */
                        }
                     }
                  /* EasyCASE ) */
                  }
               /* during next activation the new query has to be checked */
               MoCCom_stComState = MOCCOM_RECEIVING_QUERY;
               /* EasyCASE - */
               /* activate task relative after MOCCOM_SCHED_RECEIVE_QUERY */
               tiNextSchedTime = MOCCOM_SCHED_RECEIVE_QUERY;
               }
            else
               {
               if (MoCCom_ctErrSPI > MO_ZERO)
                  {
                  /* Healing: decrement SPI-errorcounter */
                  MoCCom_ctErrSPI--;
                  }
               else
                  {
                  /* do nothing */
                  }
               }
            /* EasyCASE ) */
            }
         /* EasyCASE ) */
         }
      else
         {
         /* during next activation the new query has to be checked */
         MoCCom_stComState = MOCCOM_RECEIVING_QUERY;
         /* EasyCASE - */
         /* activate task relative after MOCCOM_SCHED_RECEIVE_QUERY */
         tiNextSchedTime = MOCCOM_SCHED_RECEIVE_QUERY;
         /* EasyCASE ( 371
            perform new response and transmit via SPI */
         /* The correct response is transferred to SPI-buffer */
         WdgIf_Rb_SetResponse(MoCCom_Response);
         /* EasyCASE - */
         /* initiate SPI-Tranmission */
         stQueryErr = (WdgIf_Rb_Transmit() == E_NOT_OK) ? FALSE : TRUE;
         /* EasyCASE ) */
         }
      /* EasyCASE ) */
      /* EasyCASE ( 188
         activate call-back-function */
      /* start cyclic MM-check by activating Timer-Task;
       * delay-time tiNextSchedTime is determined
       * in state-machine for query-/response-communication
       */
       /* MISRA RULE 86 VIOLATION: No meaningful returnvalue available  */
      SetRelAlarm(OS_Mo_Alarm, CPU_US_TO_TICKS(tiNextSchedTime), MOCCOM_CYCLE_REPEAT);
      /* EasyCASE ) */
      }
   }
/* EasyCASE ) */
/* EasyCASE ( 8
   MoCCom_ReceiveQuery */
/* EasyCASE F */
/**
 *********************************************************************
 * MoCCom_ReceiveQuery - Function receives the query of the CY320.
 *
 * The function receives the query-structure of the CY320 and
 * checks certain elements of it (e.g. response-time) concerning
 * correctness.
 * Function also expands the query of the CY320 from 4-bit to a
 * 32-bit coded value.
 *
 * \param  1  expected response-time
 * \return    If a fault occurrs during access to the SPI-handler the
 *            return value is NOT_VALID, otherwise VALID
 *********************************************************************
 */
bool MoCCom_ReceiveQuery(uint32 tiRespTime)
   {
   /* EasyCASE ( 9
      Variables */
   /* EasyCASE < */
   /*
    *********************************************************************************************
    * Variables
    *********************************************************************************************
    */
   WdgIf_RequestType_t   MoCCom_Query_t;
   uint32                HelpQuery;
   uint32                NegQuery;
   uint32                ctIdx;
   uint8                 stErr;
   uint8                 stReqErr;           /* Error in Request of Query from Monitoring Module */

   /* the following array contains the correction-values for different responses to the monitoring
      module for the 16 different queries. */
   static const uint32 MoCCom_RespCorrVal[MOCCOM_NUM_ANSW] =
   {
      MOCCOM_CORR_RESP_00,
      MOCCOM_CORR_RESP_01,
      MOCCOM_CORR_RESP_02,
      MOCCOM_CORR_RESP_03,
      MOCCOM_CORR_RESP_04,
      MOCCOM_CORR_RESP_05,
      MOCCOM_CORR_RESP_06,
      MOCCOM_CORR_RESP_07,
      MOCCOM_CORR_RESP_08,
      MOCCOM_CORR_RESP_09,
      MOCCOM_CORR_RESP_10,
      MOCCOM_CORR_RESP_11,
      MOCCOM_CORR_RESP_12,
      MOCCOM_CORR_RESP_13,
      MOCCOM_CORR_RESP_14,
      MOCCOM_CORR_RESP_15
   };

   MoCCom_Query_t.rb_timeStampLastTrans = MO_ZERO;
   MoCCom_Query_t.rb_errorCounter       = MO_ZERO;
   MoCCom_Query_t.rb_currentRequestMm   = MO_ZERO;
   MoCCom_Query_t.rb_responseTime       = MO_ZERO;
   MoCCom_Query_t.rb_statusBitsMm       = MO_ZERO;

   stErr = VALID;
   /* stReqErr: No initialisation neccessary */
   /* EasyCASE > */
   /* EasyCASE ) */
   /*
    * query is going to be received by the subsystem MoCCom from Mm
    */
   stReqErr = (WdgIf_Rb_GetRequest(&MoCCom_Query_t) == E_NOT_OK) ? FALSE : TRUE;

   /* EasyCASE - */
   /* the query-structure has been received and a fault reaction
    * would be executed, if the structure was not correct
    */
   if (stReqErr == FALSE)
      {
      /* EasyCASE ( 27
         SPI-error occurred;
         Increment error-counter */
      /*
       * one of the last SPI operations failed -> the error counter
       * of the communication must be incremented
       */
      MoCCom_ctErrSPI++;
      stErr = NOT_VALID;
      /* EasyCASE ) */
      }
   else
      {
      /* EasyCASE ( 22
         Get values out of query-structure */
        /* error counter from monitoring module */
        MoCCom_ctErrMM        =         MoCCom_Query_t.rb_errorCounter;

        /* update information of error error for level 1/2 modules */
        MoCCom_ctErrMMMsg        =  MoCCom_ctErrMM;

        /* current query; four bit */
        MoCCom_Query          = (uint32)MoCCom_Query_t.rb_currentRequestMm;

      /* status bits of the monitoring module (bit coded)                    */
      /* BIT6..7 : Counter for receiving the 4 response bytes                */
      MoCCom_stMmRespCnt    = (uint8)MoCCom_Query_t.rb_statusBitsMm >> MO_SHIFT06;
      /* EasyCASE ) */
      /* EasyCASE ( 185
         reset response according to query */
      /* a new query is recieved; reset the reponse to
       * a default value corresponding to the query
       */
      MoCCom_Response = MoCCom_RespCorrVal[MoCCom_Query];
      /* EasyCASE ) */
      /* EasyCASE ( 23
         Expand query to 32-bit */
      /*
       * the code of CY320's query is going to be expanded to the 32bit code
       * the following code is expanded
       *
       *   query (4bit)    query (32bit)
       *   0x0              0xF0F0F0F0
       *   0x1              0xE1E1E1E1
       *   0x2              0xD2D2D2D2
       *   0x3              0xC3C3C3C3
       *   0x4              0xB4B4B4B4
       *   0x5              0xA5A5A5A5
       *   0x6              0x96969696
       *   0x7              0x87878787
       *   0x8              0x78787878
       *   0x9              0x69696969
       *   0xA              0x5A5A5A5A
       *   0xB              0x4B4B4B4B
       *   0xC              0x3C3C3C3C
       *   0xD              0x2D2D2D2D
       *   0xE              0x1E1E1E1E
       *   0xF              0x0F0F0F0F
       */

      /* get complement of query */
      NegQuery = (~MoCCom_Query) & 0x0000000FUL;

      /* shift complement of query 4 bits to higher nibble */
      HelpQuery = NegQuery << 4;

      /* uinte complement and original query */
      HelpQuery = HelpQuery | MoCCom_Query;

      /* reset original query */
      MoCCom_Query = 0x0;
      /* EasyCASE - */
      /*
       * change the code of the query MoCCom_Query
       */
      for (ctIdx = 0; ctIdx < 4U; ctIdx++)
         {
         /*
          * take the next byte
          */
         MoCCom_Query = HelpQuery | MoCCom_Query;
         HelpQuery = HelpQuery << 0x8;
         }
      /*
       * now MoCCom_Query contains the 32bit coded query
       */
      /* EasyCASE ) */
      /* EasyCASE ( 24
         Check response-time */
      /*
       * compare the set response-time with the actual one.
       */
      if (MoCCom_Query_t.rb_responseTime != tiRespTime)
         {
         /*
          * the response-time of the CY320 is not correct -> increment the error counter
          * of the Watchdog if the maximal value of it is not reached
          */
         /* EasyCASE ( 26
            Check error counter */
         if (MoCCom_ctErrFC < MOCCOM_MAX_ERRORS)
            {
            /*
             * the error counter is less than the maximum
             * -> increment error counter
             */
            MoCCom_ctErrFC++;
            /* EasyCASE - */
            /* complement storage of the error counter */
            MoCCom_ctErrFCCpl = (uint8)~MoCCom_ctErrFC;
            }
         else
            {
            /* error counter has reached maximum; do nothing */
            }
         /* EasyCASE ) */
         /*
          * the fault reaction is executed, if the response-time is not correct
          */
         stErr = NOT_VALID;
         }
      else
         {
         /* Response-time has correct value; do nothing */
         }
      /* EasyCASE ) */
      }
   return stErr;
   }
/* EasyCASE ) */
/* EasyCASE ( 519
   MoCCom_IncErrCnt */
/* EasyCASE F */
/**
 *********************************************************************
 * MoCCom_IncErrCnt  - Increment error counter in monitoring module
 *
 * The function performs a increment of the error counter in the
 * monitoring module by setting the responsetime in the CY320
 * to the minimum value (1,6ms). Required for system control
 * to shut down engine in case of error.
 *
 * \param
 *
 *********************************************************************
 */
void MoCCom_IncErrCnt(void)
   {
   /* set response-time to minimum */
   /* MISRA RULE 86 VIOLATION: No meaningful returnvalue available  */
   WdgIf_Rb_SetResponseTime(MOCCOM_INIT_RESPTIME);
   }
/* EasyCASE ) */
/* EasyCASE ) */
/* EasyCASE ) */
/* EasyCASE ( 401
   MoCCom_Diag_Proc */
/* EasyCASE F */
/*
 ***************************************************************************************************
                     * Process to interact with the DSM to report the error *
 ***************************************************************************************************
*/

__PRAGMA_USE__CODE__moc__HighSpeed__START

void MoCCom_Diag_Proc(void)
   {
   if (MoCSOP_stRdy != FALSE)
      {
      /* Query-/response-communication is running -> do diagnosis */
      /* EasyCASE - */
      /*
       ***************************************************************************************************
                                       * Report the SPI error *
       ***************************************************************************************************
      */

          /* has the irreversible error been set ? if so report to the DSM */
      if (MoCCom_ctErrSPI >= MOCCOM_MM_SPI_LIMIT_ERRORS)
         {
         /* Fault level and debounce level are set to 100% and the tested flag is set to 1 */
         DSM_RepCheck(DFC_MoCComSPI,
                      DSM_FAULT_PERCENT_100,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_100,
                      MO_ZERO);
         }
      else
         {
         if (MoCCom_ctDiagErrSPI >= MoCCom_ctDebErrSPI_C)
            {
            /* Set the tested flag of the DFC to 1 */
            DSM_RepCheck(DFC_MoCComSPI,
                         DSM_FAULT_PERCENT_00,
                         DSM_TST_READY,
                         DSM_DEBOUNCE_PERCENT_00,
                         MO_ZERO);
            }
         else
            {
            /* Counter is less than the threshold */
            /* EasyCASE - */
            /* Increment the counter */
            MoCCom_ctDiagErrSPI += 1;
            }
         }
      /*
       ***************************************************************************************************
                                * Report the query-/response-communication error *
       ***************************************************************************************************
      */

          /* has the irreversible error been set ? if so report to the DSM */
      if ((MoCCom_st & ((uint8)(MOCCOM_ERRCNT_NPL_MSK | MOCCOM_ERRCNT_ERR_MSK))) != MO_ZERO)
         {
         /* Fault level and debounce level are set to 100% and the tested flag is set to 1 */
         DSM_RepCheck(DFC_MoCComErrCnt,
                      DSM_FAULT_PERCENT_100,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_100,
                      MO_ZERO);
         }
      else
         {
         if (MoCCom_ctDiagErrCnt >= MoCCom_ctDebErrCnt_C)
            {
            /* Set the tested flag of the DFC to 1 */
            DSM_RepCheck(DFC_MoCComErrCnt,
                         DSM_FAULT_PERCENT_00,
                         DSM_TST_READY,
                         DSM_DEBOUNCE_PERCENT_00,
                         MO_ZERO);
            }
         else
            {
            /* Counter is less than the threshold */
            /* EasyCASE - */
            /* Increment the counter */
            MoCCom_ctDiagErrCnt += 1;
            }
         }
      }
   else
      {
      /* Query-/response-communication is NOT running */
      }
   }
/* EasyCASE < */
__PRAGMA_USE__CODE__moc__HighSpeed__END
/* EasyCASE > */
/* EasyCASE ) */
/* EasyCASE ) */
