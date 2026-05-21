/* EasyCASE V6.5 02/13/2012 15:34:50 */
/* EasyCASE O
If=vertical
LevelNumbers=no
LineNumbers=yes
Colors=16777215,0,12582912,12632256,0,0,0,16711680,8388736,0,33023,32768,0,0,0,0,0,32768,12632256,255,65280,255,255,16711935
ScreenFont=Courier New,Standard,90,4,-12,0,400,0,0,0,0,0,0,3,2,1,49,96,96
PrinterFont=Courier New,,90,4,-78,0,400,0,0,0,0,0,0,3,2,1,49,600,600
LastLevelId=2418 */
/* EasyCASE ( 1
   Shut off path test */
/* EasyCASE ( 879
   MoCSOP_Co */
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

/**
 *********************************************************************
 * \moduledescription
 *           sourcefile of the subsystem shut off path test:
 *           file contains the definition of the process
 *           MoCSOP_Proc which is activating the shut off path test
 *
 * \scope    INTERN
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
#include "mocsop_co_inf.h"
/* EasyCASE ) */
/* EasyCASE ( 5
   Declarations and Defines */
/* EasyCASE ( 431
   System constant */
/*
ECU_GENR_SY = 5 (DCU) abfragen
*/

/* EasyCASE ) */
/* EasyCASE ( 203
   Defines */
/*
 *********************************************************************
 * Defines
 *********************************************************************
 */
/* EasyCASE ) */
/* EasyCASE ( 204
   Type definitions */
/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */
/* EasyCASE ) */
/* EasyCASE ( 197
   Variables */
/* EasyCASE < */
/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

MEMLAY_USE_PROTRAM(uint8, MoCSOP_stRdy);
MEMLAY_USE_PROTRAM(uint8, MoCSOP_stRdyCpl);


__PRAGMA_USE__moc__10ms__RAM__x8__START

/*
 * The variable MoCSOP_numQuery contains the current query of the
 * monitoring module
 */
static uint8 MoCSOP_numQuery;


__PRAGMA_USE__moc__10ms__RAM__x8__END
/* EasyCASE > */
/* EasyCASE ) */
/* EasyCASE ( 198
   Response arrays */
/* EasyCASE < */
__PRAGMA_USE__moc__10ms__constant__arr32__START
/* the following array contains part 1 of the correction-values
 * for different responses to the monitoring module for
 * the 16 different queries.
 */
static const uint32 MoCSOP_InitCorrResp1[MOCSOP_NUM_ANSW] =
{
    InitCorrResp1_00,
    InitCorrResp1_01,
    InitCorrResp1_02,
    InitCorrResp1_03,
    InitCorrResp1_04,
    InitCorrResp1_05,
    InitCorrResp1_06,
    InitCorrResp1_07,
    InitCorrResp1_08,
    InitCorrResp1_09,
    InitCorrResp1_10,
    InitCorrResp1_11,
    InitCorrResp1_12,
    InitCorrResp1_13,
    InitCorrResp1_14,
    InitCorrResp1_15
};

/* the following array contains part 2 of the correction-values
 * for different responses to the monitoring module for
 * the 16 different queries.
 */
static const uint32 MoCSOP_InitCorrResp2[MOCSOP_NUM_ANSW] =
{
    InitCorrResp2_00,
    InitCorrResp2_01,
    InitCorrResp2_02,
    InitCorrResp2_03,
    InitCorrResp2_04,
    InitCorrResp2_05,
    InitCorrResp2_06,
    InitCorrResp2_07,
    InitCorrResp2_08,
    InitCorrResp2_09,
    InitCorrResp2_10,
    InitCorrResp2_11,
    InitCorrResp2_12,
    InitCorrResp2_13,
    InitCorrResp2_14,
    InitCorrResp2_15
};

__PRAGMA_USE__moc__10ms__constant__arr32__END

__PRAGMA_USE__moc__10ms__RAM__arr32__START
/* the following array contains the correction-values for different
 * responses to the monitoring module for the 16 different queries.
 * values will be copied during initialization from the correspondig
 * ROM-table and deleted after the initialization is done
 * part 1
 */
static uint32 MoCSOP_RAMInitCorrResp1[MOCSOP_NUM_ANSW];


/* the following array contains the correction-values for different
 * responses to the monitoring module for the 16 different queries.
 * values will be copied during initialization from the correspondig
 * ROM-table and deleted after the initialization is done
 * part 2
 */
static uint32 MoCSOP_RAMInitCorrResp2[MOCSOP_NUM_ANSW];

__PRAGMA_USE__moc__10ms__RAM__arr32__END
/* EasyCASE > */
/* EasyCASE ) */
/* EasyCASE ) */
/* EasyCASE ( 878
   Level 3 Code */
/* EasyCASE ( 2
   MoCSOP_Co_Proc_Ini */
/* EasyCASE F */
/**
 *********************************************************************
 * MoCSOP_Co_Proc_Ini - Initialize the process for Shut Off Path Test
 *
 * This function initializes the error counters, state machine and
 * all used global variables for the shut off path test
 *
 *********************************************************************
 */
void MoCSOP_Co_Proc_Ini(void)
   {
   /* The variable MoCSOP_stRdy is stored in protected RAM  */
    MoCSOP_stRdy = FALSE;
    MoCSOP_stRdyCpl = (uint8)~((unsigned int)MoCSOP_stRdy);

   /* lvl1 message has to be initialised with value from lvl2*/
    MoCSOP_stRdyMsg = MoCSOP_stRdy;

   /* WDA active through A)active SOPTest or B) MoCCOM */
    MoCSOP_stActvMsg   = TRUE;

   /* shut of path test still active */
    MoCSOP_stAct   = TRUE;
    MoCSOP_stActCpl = (uint8)~((unsigned int)MoCSOP_stAct);
    MoCSOP_stActMsg = TRUE; /* copy as a message of MoCSOP_stAct for level 1 modules */
   /* EasyCASE ( 1230
      load response-table */
   MoCSOP_SetInitCorrRAMTables();
   MoCSOP_stLdRespTab = TRUE;
   MoCSOP_stLdRespTabCpl = (uint8)~((unsigned int)MoCSOP_stLdRespTab);
   /* EasyCASE ) */
   /* EasyCASE ( 8
      set response-time to minimum */
   /* the query-/response-communication cycle with the CY320 is set to the
    * minimum-time which is defined in the spec to have a the shut off path
    * test as fast as possible
    */
   /* set response-time to 1,6ms */
    MoCSOP_Mm_SetRespTime(MOCSOP_INIT_RESPTIME);
   /* EasyCASE ) */
   /* EasyCASE ( 16
      Schedule next call */
   /* process MoCSOP_Proc will be called by ERCOS alarm handling
    * after MOCSOP_SCHED_TIME microseconds starting from the
    * current time-stamp
    */
   if ( SetRelAlarm(OS_Mo_Alarm, CPU_US_TO_TICKS(MOCSOP_SCHED_TEST), CPU_US_TO_TICKS(MOCSOP_SCHED_TEST))
       != E_OK)
      {
      /*
        Error return value from ERCOS: The service did not succeed.
        Increment OS timeout error counter.
       */
        MoCSOP_ctErrOSTimeout++;
      }
   /* EasyCASE ) */
   }
/* EasyCASE ) */
/* EasyCASE ( 3
   MoCSOP_Co_Proc */
/* EasyCASE F */
/**
 *********************************************************************
 * MoCSOP_Co_Proc - Process for Shut Off Path Test
 *
 *
 *********************************************************************
 */
void MoCSOP_Co_Proc(void)
   {
   /* EasyCASE ( 18
      check of double storage */
   /*
    * Consistency check of double storage
    */
   if ((MoCSOP_stRdyCpl == (uint8)~((unsigned int)MoCSOP_stRdy)) &&
       (MoCSOP_stActCpl == (uint8)~((unsigned int)MoCSOP_stAct)) &&
       (MoCSOP_stLdRespTabCpl == (uint8)~((unsigned int)MoCSOP_stLdRespTab)))
      {
      /* variables are consistent ==> continue with program */
      }
   else
      {
      /* EasyCASE ( 20
         request error reaction */
      /* Resets are currently disabled for this prototype version */
      /*----------------------------------------------------------*/

      /* Irreversible error -> perform reset */
      /* Reset_SWResetRequest((uint8)RESET_SWRESET_SOP,
                           (uint16)RESET_SWRESET_CPLCHK_FAILED,
                           (uint32)MOCSOP_SWRSTACTV); */
      /* EasyCASE ) */
      }
   /* EasyCASE ) */
   if (MoCSOP_stRdy == FALSE)
      {
      /* EasyCASE ( 2411
         load response-table */
      if (MoCSOP_stLdRespTab == FALSE)
         {
         MoCSOP_SetInitCorrRAMTables();
         MoCSOP_stLdRespTab = TRUE;
         MoCSOP_stLdRespTabCpl = (uint8)~((unsigned int)MoCSOP_stLdRespTab);
         }
      else
         {
         /* do nothing */
         }
      /* EasyCASE ) */
      /* EasyCASE ( 2412
         Decrement MM error counter to 0 */
      /* get the next query */
      MoCSOP_stErr = MoCSOP_ReceiveQuery(MOCSOP_INIT_RESPTIME);
      if (MoCSOP_stErr == VALID)
         {
         /* new query available; required response-time is set */
         if (MoCSOP_ctErrMM > MOCSOP_ERRLEVEL_0)
            {
            /* decrement error counter */
            /* perform correct answer and keep current state */
            MoCSOP_PerformCorrAnsw(MoCSOP_numQuery);

            /* initiate SPI-transmission */
            MoCSOP_Mm_Transmit();
            }
         else
            {
            /* EasyCASE ( 2413
               MM error counter has reached zero, clear SOP test flags
               to start query response communication via MoCCOM. */
            /* shut off test is ready now */
            MoCSOP_stRdy = TRUE;
            MoCSOP_stRdyCpl = (uint8)~((unsigned int)MoCSOP_stRdy);
            MoCSOP_stRdyMsg = TRUE;

            /* shut of path test not active */
            MoCSOP_stActvMsg   = FALSE;
            MoCSOP_stAct   = FALSE;
            MoCSOP_stActCpl = (uint8)~((unsigned int)MoCSOP_stAct);
            MoCSOP_stActMsg = FALSE;
            /* EasyCASE - */
            /* switch to normal query-/reponse communication */
            /* set response-time to 75.2 ms */
            MoCSOP_Mm_SetRespTime(MOCSOP_DRVMOD_RESPTIME);
            /* EasyCASE - */
            /* reset response tables */
            MoCSOP_ResetInitCorrRAMTables();
            /* EasyCASE - */
            /* cancel current ERCOS-Timer-Task */
            if (CancelAlarm(OS_Mo_Alarm) != E_OK)
               {
               /*
               Error return value from ERCOS: The service did not succeed.
               Increment OS timeout error counter.
               */
               MoCSOP_ctErrOSTimeout++;
               }
            /* start cyclic MM-check by activating Timer-Task */
            if (SetRelAlarm(OS_Mo_Alarm, CPU_US_TO_TICKS(MOCSOP_SCHED_EXIT), MOCSOP_CYCLE_REPEAT)
                   != E_OK)
               {
               /*
               Error return value from ERCOS: The service did not succeed.
               Increment OS timeout error counter.
               */
               MoCSOP_ctErrOSTimeout++;
               }
            /* EasyCASE ) */
            }
         }
      else
         {
         /* EasyCASE ( 2414
            no valid MM-transfer */
         /* no valid SPI-transfer or
          * response-time not set correct or
          * Response Counter false
          * -> try to set reponse-time again
          */
         /* EasyCASE - */
         /* set response-time to 1,6ms */

         MoCSOP_Mm_SetRespTime(MOCSOP_INIT_RESPTIME);
         /* EasyCASE ) */
         }
      /* EasyCASE ) */
      }
   else
      {
      /* Do Nothing (Query-Response communication will be handled by MoCCom) */
      }
   }
/* EasyCASE ) */
/* EasyCASE ( 11
   MoCSOP_SetInitCorrRAMTables */
/* EasyCASE F */
/**
 *********************************************************************
 * MoCSOP_SetInitCorrRAMTables - Function copies partial responses
 *                               to the RAM
 *
 * The function copies two arrays for partial reponses from the ROM-
 * to the RAM-memory. These to parts have to be combined to a
 * complete response to the monitoring module.
 *
 * \param
 * \return
 *
 *********************************************************************
 */
void MoCSOP_SetInitCorrRAMTables(void)
   {
   /* EasyCASE ( 12
      Variables */
   uint8 ctidx;
   /* EasyCASE ) */
   for (ctidx=0;ctidx<MOCSOP_NUM_ANSW;ctidx++)
      {
      MoCSOP_RAMInitCorrResp1[ctidx] = MoCSOP_InitCorrResp1[ctidx];
      MoCSOP_RAMInitCorrResp2[ctidx] = MoCSOP_InitCorrResp2[ctidx];
      }
   }
/* EasyCASE ) */
/* EasyCASE ( 14
   MoCSOP_ResetInitCorrRAMTables */
/* EasyCASE F */
/**
 *********************************************************************
 * MoCSOP_ResetInitCorrRAMTables - Function resets the RAM-memory
 *                                 for patial responses
 *
 * The function resets two arrays for partial reponses in the RAM-
 * memory. Responses are necessary during init of the ECU.
 *
 * \param
 * \return
 *
 *********************************************************************
 */
void MoCSOP_ResetInitCorrRAMTables(void)
   {
   /* EasyCASE ( 15
      Variables */
   /* Index for initialization of response-array */
   uint8 ctidx;
   /* EasyCASE ) */
   for (ctidx=0;ctidx<MOCSOP_NUM_ANSW;ctidx++)
      {
      MoCSOP_RAMInitCorrResp1[ctidx] = MOCSOP_RAM_RESET;
      MoCSOP_RAMInitCorrResp2[ctidx] = MOCSOP_RAM_RESET;
      }
   }
/* EasyCASE ) */
/* EasyCASE ( 37
   MoCSOP_ReceiveQuery */
/* EasyCASE F */
/**
 *********************************************************************
 * MoCSOP_ReceiveQuery - Function receives the query of the CY320.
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
bool MoCSOP_ReceiveQuery(uint32 tiRespTime)
   {
   /* EasyCASE ( 38
      Variables */
   /*
   *********************************************************************
   * Variables
   *********************************************************************
   */
   WdgIf_RequestType_t MoCSOP_Query_t;
   bool   stErr;

   MoCSOP_Query_t.rb_timeStampLastTrans = MO_ZERO;
   MoCSOP_Query_t.rb_errorCounter       = MO_ZERO;
   MoCSOP_Query_t.rb_currentRequestMm   = MO_ZERO;
   MoCSOP_Query_t.rb_responseTime       = MO_ZERO;
   MoCSOP_Query_t.rb_statusBitsMm       = MO_ZERO;  /* status bits of the monitoring module (bit coded)       */
                                                    /* BIT0 : if 1 response before time                       */
                                                    /* BIT1 : if 1 no response                                */
                                                    /* BIT2 : if 1 incorrect response value                   */
                                                    /* BIT3 : if 1 controller has changes the response time   */
                                                    /* BIT4 : if 1 response time is set to 0ms                */
                                                    /* BIT5 : if 1 one repines byte is wrong                  */
                                                    /* BIT7|BIT6 : Counter for receiving the 4 response bytes */
   stErr = VALID;
   /* EasyCASE ) */
   /*
   * query is going to be received by the subsystem MoCSOP from Mm
   */
   MoCSOP_stErr = (WdgIf_Rb_GetRequest(&MoCSOP_Query_t) == E_NOT_OK) ? FALSE : TRUE;

   /* EasyCASE - */
   /* the query-structure has been received and a fault reaction
   * would be executed, if the structure was not correct
   */
   /* EasyCASE - */
   /* return value: TRUE  (no error)
                   FALSE (error detected)    */
   if (MoCSOP_stErr == FALSE)
      {
      /*
      * one of the last SPI operations failed -> the error counter
      * of the communication must be incremented
      */
      MoCSOP_ctErrSPI++;
      stErr = NOT_VALID;
      }
   else
      {
      /* EasyCASE ( 41
         Get values out of query-structure */
      /* error counter from monitoring module */
      MoCSOP_ctErrMM  = MoCSOP_Query_t.rb_errorCounter;

      /* current query; four bit */
      MoCSOP_numQuery = MoCSOP_Query_t.rb_currentRequestMm;

      /* status bits of the monitoring module (bit coded)                    */
      MoCSOP_stMm           = (uint8)MoCSOP_Query_t.rb_statusBitsMm;

      /* in MM programmed response time */
      MoCSOP_tiResp = MoCSOP_Query_t.rb_responseTime;

      /* 2 bits counter (0-3) for the 4-bytes MM incoming response from CPU
       located in the bits BIT7 and BIT6 of the MM status byte            */
      MoCSOP_stMmRespCnt    = (uint8)MoCSOP_Query_t.rb_statusBitsMm >> MO_SHIFT06;
      /* EasyCASE ) */
      /* EasyCASE ( 44
         Check response-time */
      /*
      * compare the set response-time with the actual one.
      */
      if (MoCSOP_Query_t.rb_responseTime != tiRespTime)
         {
         /*
          * the response-time of the CY320 is not correct ->
          * counter increment
          */
         MoCSOP_ctErrRespTime++;
         /* EasyCASE - */
         /*
          * the fault reaction is executed, if the response-time is not correct
          */
         stErr = NOT_VALID;
         }
      else
         {
         /* do nothing */
         }
      /* EasyCASE ) */
      /* EasyCASE ( 1849
         Check status bits from monitoring module */
      /* Check Response Counter */
      if (MoCSOP_stMmRespCnt != MOCSOP_MMRESPCNT_CORRECT)
         {
         /*
         The response occurs just at the MM time window border.
         Increment timeout counter.
         */
         MoCSOP_ctErrMMRespByte++;
         /* EasyCASE - */
         /*
         * the fault reaction is executed, the response-time will be set new
         */
         stErr = NOT_VALID;
         }
      /* Check Response Counter */
      if ((MoCSOP_stMm & (MO_BIT00_MSK | MO_BIT01_MSK)) != MO_ZERO)
         {
         /*
         Fehlermeldung vom Ueberwachungsmodul, das es keine Antwort erhalten hat, oder die
         Anwort zu frueh gekommen ist. Dies darf waehrend des Abschaltpfadtests nicht vorkommen
         Timeout Error Zaehler vom Betriebssystem inkrementieren
         */
         MoCSOP_ctErrMMRespByte++;
         /* EasyCASE - */
         /*
          * the fault reaction is executed, the response-time will be set new
          */
         stErr = NOT_VALID;
         }
      /* EasyCASE ) */
      }
   return stErr;
   }
/* EasyCASE ) */
/* EasyCASE ( 1854
   MoCSOP_Mm_SetRespTime */
/* EasyCASE F */
/*
 *********************************************************************
 * MoCSOP_Mm_SetRespTime - Function to Set the Response Time from MM
 *
 * The function set the Response Time from MM
 *
 * \param      Time for Response Time from MM
 * \return
 *
 *********************************************************************
 */
void MoCSOP_Mm_SetRespTime(uint32 tiRespTime)
   {
   /* set the Response Time from MM */
   /* EasyCASE - */
   /*
   Rueckmeldung: Nach der Beschreibung vom Core gibt es
                fuer WdgIf_Rb_SetResponseTime() nur
                zwei verschiedene Rueckmeldungen:
                TRUE  fuer kein Fehler
                FALSE fuer Fehler
   */
   if (WdgIf_Rb_SetResponseTime(tiRespTime) == E_NOT_OK)
      {
      /* SPI errors occurred; */
      MoCSOP_ctErrSPI++;
      }
   }
/* EasyCASE ) */
/* EasyCASE ( 1855
   MoCSOP_Mm_Transmit */
/* EasyCASE F */
/*
 *********************************************************************
 * MoCSOP_Mm_Transmit - Function to transmit the data to SPI.
 *
 * The function transmit the data to the SPI CY320
 *
 * \param
 * \return
 *
 *********************************************************************
 */
void MoCSOP_Mm_Transmit(void)
   {
   /* initiate SPI-transmission */
   /* EasyCASE - */
   /*
   Rueckmeldung: Nach der Beschreibung vom Core gibt es
                fuer WdgIf_Rb_Transmit() nur
                zwei verschiedene Rueckmeldungen:
                TRUE  fuer kein Fehler
                FALSE fuer Fehler
   */
   if (WdgIf_Rb_Transmit() == E_NOT_OK)
      {
      /* SPI error occurred */
      MoCSOP_ctErrSPI++;
      }
   }
/* EasyCASE ) */
/* EasyCASE ( 61
   MoCSOP_PerformCorrAnsw */
/* EasyCASE F */
/*
 *********************************************************************
 * MoCSOP_PerformCorrAnsw - Function perform a correct answer to CY320.
 *
 * The function gets the correct answer to the CY320 and
 * depending on the current query.
 *
 * \param  1  current query
 * \return
 *
 *********************************************************************
 */
void MoCSOP_PerformCorrAnsw(uint8 numQuery)
   {
   /* EasyCASE ( 73
      Variables */
   /*
   *********************************************************************
   * Variables
   *********************************************************************
   */

   uint32 dResponse;
   /* EasyCASE ) */
   if (numQuery < MOCSOP_NUM_ANSW)
      {
      /* get the correct answer for the current query */
      dResponse = MoCSOP_RAMInitCorrResp1[numQuery]^
                  MoCSOP_RAMInitCorrResp2[numQuery]^
                  0xFF;
      }
   else
      {
      /* wrong query number */
      /* -> return wrong answer */
      dResponse = MOCSOP_INCORRECT_RESPONSE;
      }
   /* transfer response to SPI-buffer */
   WdgIf_Rb_SetResponse(dResponse);
   }
/* EasyCASE ) */
/* EasyCASE ) */
/* EasyCASE ) */
/* EasyCASE ) */
