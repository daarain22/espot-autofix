/* EasyCASE V6.5 14.06.2011 19:28:19 */
/* EasyCASE O
If=horizontal
LevelNumbers=no
LineNumbers=no
Colors=16777215,0,12582912,12632256,0,0,0,16711680,8388736,0,33023,32768,0,0,0,0,0,32768,12632256,255,65280,255,255,16711935
ScreenFont=Courier New,Standard,80,4,-11,0,400,0,0,0,0,0,0,3,2,1,49,96,96
PrinterFont=Arial,,110,4,-89,0,400,0,0,0,0,0,0,3,2,1,34,600,600
LastLevelId=8 */
/* EasyCASE ( 1
   MoCCOm_Co_prot.h */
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
#ifndef _MOCCOM_CO_PROT_H                                           /* protect multiple includes */
#define _MOCCOM_CO_PROT_H
/* EasyCASE - */
/*
***************************************************************************************************
* defines
***************************************************************************************************
*/

/* Bit access masks for DAMOS variables */


#define MOCCOM_NUM_ANSW 0x10 /* number of different queries from the monitoring module */

/* Defines for the correct response */
#define MOCCOM_CORR_RESP_00  0xFF0FF000UL
#define MOCCOM_CORR_RESP_01  0xB040BF4FUL
#define MOCCOM_CORR_RESP_02  0xE919E616UL
#define MOCCOM_CORR_RESP_03  0xA656A959UL
#define MOCCOM_CORR_RESP_04  0x75857A8AUL
#define MOCCOM_CORR_RESP_05  0x3ACA35C5UL
#define MOCCOM_CORR_RESP_06  0x63936C9CUL
#define MOCCOM_CORR_RESP_07  0x2CDC23D3UL
#define MOCCOM_CORR_RESP_08  0xD222DD2DUL
#define MOCCOM_CORR_RESP_09  0x9D6D9262UL
#define MOCCOM_CORR_RESP_10  0xC434CB3BUL
#define MOCCOM_CORR_RESP_11  0x8B7B8474UL
#define MOCCOM_CORR_RESP_12  0x58A857A7UL
#define MOCCOM_CORR_RESP_13  0x17E718E8UL
#define MOCCOM_CORR_RESP_14  0x4EBE41B1UL
#define MOCCOM_CORR_RESP_15  0x01F10EFEUL

/* EasyCASE - */
/* EasyCASE < */
/*
***************************************************************************************************
* type defs and enums
***************************************************************************************************
*/
/*
 * the enumerator MoCCom_ComState_t is used to determine the current
 * state of the communication with the monitoring module
 */
typedef enum
{
    MOCCOM_SYNCHRONIZING,         /* in this state the responsetime is set */
    MOCCOM_RECEIVING_QUERY,       /* the next request is fetched */
    MOCCOM_SENDING,               /* in this state the timestamp of the next
                                     transmission to the MM is calculated */
    MOCCOM_TERMINATED             /* the MM communication is closed; there is not
                                     a way back from this state!*/
} MoCCom_ComState_t;

/*
 * the enumerator MoCCom_CheckState_t is used to check the external
 * monitoring module
 */
typedef enum
{
    MOCCOM_COR_IN_TIME_AND_VALUE_1, /* in this state the response of the MM communication
                                       is sent correctly (in time and value)*/
    MOCCOM_COR_IN_TIME_AND_VALUE_2, /* in this state the response of the WD communication
                                       is sent correctly (in time and value)*/
    MOCCOM_TOO_EARLY,               /* in this state the response of the WD communication
                                       is sent too early, but correctly in value*/

    MOCCOM_COR_IN_TIME_AND_VALUE_3, /* in this state the response of the WD communication
                                       is sent correctly (in time and value)*/
    MOCCOM_TOO_LATE,                /* in this state the response of the WD communication
                                       is sent too late, but correctly i value*/
    MOCCOM_COR_IN_TIME_AND_VALUE_4, /* in this state the response of the WD communication
                                       is sent correctly (in time and value)*/
    MOCCOM_COR_IN_TIME_INC_IN_VALUE /* in this state the response of the WD communication
                                       is sent correctly in time, but incorrectly in value*/
} MoCCom_CheckState_t;
/* EasyCASE > */
/* EasyCASE - */
/* EasyCASE < */
/*
***************************************************************************************************
* Prototypes
***************************************************************************************************
*/
MEMLAY_USE_MO_CHCCODE(extern void MoCCom_Co_Proc_Ini(void));
MEMLAY_USE_MO_CHCCODE(extern void MoCCom_Co_Proc(void));
bool   MoCCom_ReceiveQuery(uint32 tiRespTime);

__PRAGMA_USE__CODE__moc__HighSpeed__START
/* diagnosis process */
extern void MoCCom_Diag_Proc(void);

__PRAGMA_USE__CODE__moc__HighSpeed__END
/* EasyCASE > */
/* EasyCASE - */
#endif /* _MOCCOM_CO_PROT_H */
/* EasyCASE ) */
