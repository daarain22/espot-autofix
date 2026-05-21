/* EasyCASE V6.5 18/10/2011 14:56:02 */
/* EasyCASE O
If=horizontal
LevelNumbers=no
LineNumbers=no
Colors=16777215,0,12582912,12632256,0,0,0,16711680,8388736,0,33023,32768,0,0,0,0,0,32768,12632256,255,65280,255,255,16711935
ScreenFont=System,,100,1,-13,0,700,0,0,0,0,0,0,1,2,1,34,96,96
PrinterFont=Courier,,100,1,-85,0,400,0,0,0,0,0,0,1,2,1,49,600,600
LastLevelId=6 */
/* EasyCASE ( 1 */
/* EasyCASE < */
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
 * Administrative Information (automatically filled in by [N]estor)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Repository:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *************************************************************************
 * Points to be taken into consideration when/if the module is modified:
 *
 * $LinkTo____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef INJDDGDI_H
#define INJDDGDI_H

/* Include Headerfiles */
/* =================== */
#include "cdrv_memlay.h"         /* cdrv memory location                        */
#include "cdrv_shared.h"         /* cdrv common header because of inline macro  */

#ifndef INLINE_FUNCTION
        #error  "inline makro INLINE_FUNCTION not defined"
#endif

/** enumerator defining the activator test states **/
typedef enum
{
/** negative response or ini value                 **/
    INJDDGDI_TEST_NEG_RESPONSE,
/** positive response                             **/
    INJDDGDI_TEST_OK,
/** negative response if engine speed >0          **/
    INJDDGDI_TEST_NMOT_GT_0,
/** negative response if test already active      **/
    INJDDGDI_TEST_ALREADY_RUNNING
} injddgdi_test_status_t;

/** Compatibility Defines for activator Test **/
#define status_t            injddgdi_test_status_t

/* function prototype for injection monitoring */
CODE_NORM( extern uint32        injddgdi_MonNumInj(void) );
INLINE_FUNCTION uint32  kt_es_MonNumInj(void);

/** function prototypes for activator test **/
CODE_NORM( extern uint32        injddgdi_testNumInj(void) );
CODE_NORM( extern injddgdi_test_status_t injddgdi_Test (uint16 cylmsk, uint32 duration, uint32 period, uint16 nof) );
CODE_NORM( extern void injddgdi_Stoptest (void) );
INLINE_FUNCTION status_t GDItest(uint16 cyl, uint32 duration, uint32 period, uint16 count);
INLINE_FUNCTION void Stoptest(void);

/** function prototype for initialization function for the driver **/
CODE_NORM( extern void injddgdi_Proc_SyncIni(void) );
CODE_NORM( extern void injddgdi_Proc_IniEnd(void) );
INLINE_FUNCTION void InjVlv_InjImRst(void);

#if (DRCTSTRT_SY == 2)
/** function prototype for a time based multi injection pulse **/
CODE_NORM( extern void InjVlv_trigTimeBased(uint8 cyl, sint32 t_ref) );
#endif

/** function prototype for a single immediate time based injection pulse **/
CODE_NORM( extern void injddgdi_InjSetPulseTimeBased(uint8 cyl, sint32 pulseStartTimeOffset, sint32 pulseDuration) );
INLINE_FUNCTION void InjVlv_InjImTiBd(uint8 cyl_u8, uint16 ti_duration_u16);
/** function prototype for reset of internal state machine injddgdi_outpCtlState[]*/
/****************************************************************
function: injddgdi_UnlckInjIf
purpose:  Reset of the internal state machine injddgdi_outpCtlState[]
input:    cylinder number
          output:
          The function is only for Ford
****************************************************************/
CODE_NORM( extern void injddgdi_UnlckInjIf (uint8 cyl) );
/** function prototype to set the first cylinder as wished***/
/****************************************************************
function: injddgdi_SetFirstInjCyl ()
purpose:  This function sets the frstinjcyl as wished
input:    cyl
          output:
          This function is only for Ford
****************************************************************/
CODE_NORM( extern void injddgdi_SetFirstInjCyl (uint8 cyl) );

#if (CVOCFG_SC > 0)

/*CVO Measurement Data structure for adaptation module*/
typedef struct
{
        uint16 ti;              /*Injection duration of the Pulse*/
        uint16 tp;              /*Time between the end of previous pulse and present Pulse*/
        sint16 dti;             /*Delta correction time*/
        uint16 tiDesOpen;       /*InjSys_tiDesOpenInjCvox_Ary*/
        uint8  cyl;             /*Cyl no. for which CVO measurement is triggered*/
        uint8  DeltaP;          /*InjSys_pInjIndCvo_Ary*/
        uint8  pPntOperCvo;     /*Pressure Index:InjSys_pPntOperCvo_Ary*/
        uint8  tmpr;            /*Fuel Temparature: thdev*/
        uint8  tPntCvo;         /*Temparature Index: InjSys_tPntCvo*/
        uint8  measpulsnum;     /*measured pulse number*/
        uint8  MeasMod;        /*CVO measurement mode:0 = Adaption/Post-Adaption; 1 = Control (Regelung)*/
}injddgdi_CVOData_t;

/*function prototype for CVO measurement Triggering*/
CODE_NORM( extern bool injddgdi_trigCvoMeas(uint16 cylMsk, uint8 injNo, uint16 limPT) );
CODE_NORM( extern injddgdi_CVOData_t *InjDDGdi_getCVOData(void) );
/* EasyCASE > */
/* EasyCASE - */
#endif

#endif
/* EasyCASE ) */
