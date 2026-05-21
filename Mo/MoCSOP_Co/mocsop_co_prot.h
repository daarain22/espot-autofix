/* EasyCASE V6.5 21.02.2008 19:10:27 */
/* EasyCASE O
If=horizontal
LevelNumbers=no
LineNumbers=no
Colors=16777215,0,12582912,12632256,0,0,0,16711680,8388736,0,33023,32768,0,0,0,0,0,32768,12632256,255,65280,255,255,16711935
ScreenFont=Courier New,Standard,80,4,-11,0,400,0,0,0,0,0,0,3,2,1,49,96,96
PrinterFont=Courier New,,100,4,-168,0,400,0,0,0,0,0,0,3,2,1,49,1200,1200
LastLevelId=9 */
/* EasyCASE ( 1
   MoCSOP_Co_prot.h */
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
#ifndef _MOCSOP_CO_PROT_H                                           /* protect multiple includes */
#define _MOCSOP_CO_PROT_H
/* EasyCASE - */
/*
***************************************************************************************************
* defines
***************************************************************************************************
*/


/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

/*
 * the value is defined as the time-difference for the next schedule
 * of the task (dT=2.2ms for CallBackService)
 */
#define MOCSOP_SCHED_TEST         2200UL

/*
 * the value is defined as the time-difference for the next schedule
 * of the task (dT=2.2ms for CallBackService) if the shut of path
 * test is ready
 */
#define MOCSOP_SCHED_EXIT         8000UL

/*
 * the value represents the repeat-cycle of the CallBack-function
 */
#define MOCSOP_CYCLE_REPEAT       0UL   /* CallBack-Function is only once per activation */

/*
 * the value represents the timer-id of the ERCOS-kernel which is
 * used for the CallBack-function
 */
DeclareAlarm(OS_Mo_Alarm);

/*
 * the value is defined as the response time of the MM communication
 * during initialization of the operating system
 * value in us
 */
#define MOCSOP_INIT_RESPTIME      1600UL

/*
 * the value is defined as the response time of the MM communication
 * during the drive mode; value in us
 */
#define MOCSOP_DRVMOD_RESPTIME    75200UL

/*
 * the value represents the defined incorrect response which is sent to the external watchdog.
 */
#define MOCSOP_INCORRECT_RESPONSE 0x0

/*
 * number of different queries from the monitoring module
 */
#define MOCSOP_NUM_ANSW 0x10

/*
 * for each of the 16 queries a initial response during shut-off-path-test has
 * to be provided. Responses are provided according to the calculation-algorithm
 * of the program.
 * The complete answer is calculated by XOR-combiantion of part 1 and part 2
 * Initial-values for part 1
 */
#define   InitCorrResp1_00   0x42894292UL
#define   InitCorrResp1_01   0xED837D07UL
#define   InitCorrResp1_02   0x179978E2UL
#define   InitCorrResp1_03   0x9CB76353UL
#define   InitCorrResp1_04   0x0C466C32UL
#define   InitCorrResp1_05   0x944C64A7UL
#define   InitCorrResp1_06   0x1D161202UL
#define   InitCorrResp1_07   0x83701CFBUL
#define   InitCorrResp1_08   0x99E90662UL
#define   InitCorrResp1_09   0x01D30EC7UL
#define   InitCorrResp1_10   0xF55905B2UL
#define   InitCorrResp1_11   0x5E673E13UL
#define   InitCorrResp1_12   0xC0663F82UL
#define   InitCorrResp1_13   0x4F1C2067UL
#define   InitCorrResp1_14   0xB75627D2UL
#define   InitCorrResp1_15   0xA050A04BUL

/*
 * for each of the 16 queries a initial response during shut-off-path-test has
 * to be provided. Responses are provided according to the calculation-algorithm
 * of the program.
 * The complete answer is calculated by XOR-combiantion of part 1 and part 2
 * Initial-values for part 2
 */
#define   InitCorrResp2_00   0xBD86B26DUL
#define   InitCorrResp2_01   0x5DC3C2B7UL
#define   InitCorrResp2_02   0xFE809E0BUL
#define   InitCorrResp2_03   0x3AE1CAF5UL
#define   InitCorrResp2_04   0x79C31647UL
#define   InitCorrResp2_05   0xAE86519DUL
#define   InitCorrResp2_06   0x7E857E61UL
#define   InitCorrResp2_07   0xAFAC3FD7UL
#define   InitCorrResp2_08   0x4BCBDBB0UL
#define   InitCorrResp2_09   0x9CBE9C5AUL
#define   InitCorrResp2_10   0x316DCE76UL
#define   InitCorrResp2_11   0xD51CBA98UL
#define   InitCorrResp2_12   0x98CE68DAUL
#define   InitCorrResp2_13   0x58FB3870UL
#define   InitCorrResp2_14   0xF9E8669CUL
#define   InitCorrResp2_15   0xA1A1AE4AUL

/*
 * reset value for RAM-memory in which the partial responses were located
 * during the init of the ECU
 */
#define MOCSOP_RAM_RESET 0x0

/*
 * the value represents the defined incorrect response which is sent to the external watchdog.
 */
#define MOCSOP_INCORRECT_RESPONSE 0x0

#define MOCSOP_MMRESPCNT_CORRECT        0x03 /* to test whether all 4 response bytes arrived to MM  */

/*
 * indicator for software reset in case of error
 */
#define MOCSOP_SWRSTACTV 0x1

/*
 * indicator for error reaction of monitoring module depending on the error
 * counter (reset can be performed)
 */
#define MOCSOP_MMERRREACACTV 0x1

/*
 * indicator for error reaction of monitoring module depending on the error
 * counter (disabling of CAN-module can be performed)
 */
#define MOCSOP_CANERRREACACTV 0x1


/*
***************************************************************************************************
* type defs and enums
***************************************************************************************************
*/

enum {
        MOCSOP_ERRLEVEL_0 = 0,
        MOCSOP_ERRLEVEL_1    ,
        MOCSOP_ERRLEVEL_2    ,
        MOCSOP_ERRLEVEL_3    ,
        MOCSOP_ERRLEVEL_4    ,
        MOCSOP_ERRLEVEL_5    , /* if value is reached injection units must turned of */
        MOCSOP_ERRLEVEL_6    ,
        MOCSOP_ERRLEVEL_7      /* max error counter for the MM communication */
        };

/* EasyCASE > */
/* EasyCASE - */
/* EasyCASE < */
/*
***************************************************************************************************
* Prototypes
***************************************************************************************************
*/

/* Process for shut off path test with initialization part
 */
MEMLAY_USE_MO_CHCCODE(extern void MoCSOP_Co_Proc_Ini(void));
MEMLAY_USE_MO_CHCCODE(extern void MoCSOP_Co_Proc(void));

/* Procedures required for set and reset required RAM-Table-values during
 * shut off path test
 */
MEMLAY_USE_MO_CHCCODE(extern void MoCSOP_SetInitCorrRAMTables(void));
MEMLAY_USE_MO_CHCCODE(extern void MoCSOP_ResetInitCorrRAMTables (void));

/* Procedures to exchange query and answer with the monitoring module */
MEMLAY_USE_MO_CHCCODE(extern bool MoCSOP_ReceiveQuery(uint32 tiRespTime));
MEMLAY_USE_MO_CHCCODE(extern void MoCSOP_Mm_SetRespTime(uint32 tiRespTime));
MEMLAY_USE_MO_CHCCODE(extern void MoCSOP_Mm_Transmit(void));
MEMLAY_USE_MO_CHCCODE(extern void MoCSOP_PerformCorrAnsw (uint8 numQuery));
MEMLAY_USE_MO_CHCCODE(extern void MoCSOP_PerformIncorrAnsw(void));

/* diagnosis process */

__PRAGMA_USE__CODE__moc__HighSpeed__START
extern void MoCSOP_Diag_Proc(void);
__PRAGMA_USE__CODE__moc__HighSpeed__END
/* EasyCASE > */
/* EasyCASE - */
#endif /* _MOCSOP_CO_PROT_H */
/* EasyCASE ) */
