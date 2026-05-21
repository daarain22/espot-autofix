/* EasyCASE V6.5 09.05.2005 13:18:55 */
/* EasyCASE O
If=horizontal
LevelNumbers=no
LineNumbers=no
Colors=16777215,0,12582912,12632256,0,0,0,16711680,8388736,0,33023,32768,0,0,0,0,0,32768,12632256,255,65280,255,255,16711935
ScreenFont=Courier New,Standard,80,4,-11,0,400,0,0,0,0,0,0,3,2,1,49,96,96
PrinterFont=Courier New,,100,4,-83,0,400,0,0,0,0,0,0,3,2,1,49,600,600
LastLevelId=12 */
/* EasyCASE ( 1 */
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

#ifndef INJDDGDI_CONFPROT_H
#define INJDDGDI_CONFPROT_H

#include <gpta.h>                     /* core, gpta public header       */
/* EasyCASE - */
/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/
#ifndef SY_ZYLZA
    #error >>>> SY_ZYLZA not defined!
#endif

#ifndef SY_ESDFPMN
    #error >>>> SY_ESDFPMN not defined!
#endif
/* EasyCASE - */
/* HWE Injection constants */

#define TIME_BOOSTER            ( GPTA_GT0_US_TO_TICKS( SY_ESDFPMN ) ) /* Minimal Pulse_x Distance between the channels [usec]         */
#define NOF_INJ_PULSES_PDC      ( 2u          )                        /* number of injection pulses per duty cycle                    */
#define NOF_INJ_CHANNELS        ( SY_ZYLZA    )                        /* number of injection channels                                 */
/* EasyCASE - */
#endif
/* EasyCASE ) */
