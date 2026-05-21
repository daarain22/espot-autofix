/*<BASDKey>

</BASDKey>*/
#include "Std_Types.h"

#ifndef SWAdp_SWINTRPT_H
#define SWadp_SWINTRPT_H

#include "Mcu.h"
#include "rba_reg.h"
#include "Bfx.h"

/*Configuration Section for SW-Interrupts                                                    */
/*********************************************************************************************/
/*Replace first part of define with defines, given by Complex Driver                         */
/* Target value of define must not be changed!                                               */
/* Double check configured source from list below vs. EbOS-Configuration of Interrupt source */
/*                                                                                           */
/* Example:                                                                                  */
/*                                                                                           */
/*  To configure a InjVlv_ProgSoIBnk0-Interrupt to a Sw-Inerrupt Source change:              */
/*                                                                                           */
/*      #define NOT_USED  &INTC.SSCIR[4]                                                     */
/*  to:                                                                                      */
/*      #define IVH_PROGSOIBNK2_INTSRC &INTC.SSCIR[4]                                        */
/*                                                                                           */
/*                                                                                           */
/*********************************************************************************************/



/*Define Section for IFX-CPU (for JDP see below)*/
/************************************************/
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_SRC_H

/* type definition for Interrupt-Source. Different base type for IFX(u32) and JDP(u8)*/
typedef volatile uint32*  SWADP_ptrIntSrc_t;

/*Define Macros for Interrupt usage*/
/*DO NOT CHANGE THES MACRO!*/
#define SWAdp_SetIrq(SRCNUM)  *SRCNUM|= 0x04000000
#define SWAdp_ClrIrq(SRCNUM)  *SRCNUM|= 0x02000000

/*SW Int 0*/
/*MUST NOT BE USED, RESERVED FOR OS &SRC.GPSR00 */

/*SW Int 1*/
/*MUST NOT BE USED, RESERVED FOR OS &SRC.GPSR01 */

/*SW Int 2*/
/*MUST NOT BE USED, RESERVED FOR OS &SRC.GPSR02 */

/*SW Int 3*/
/*#define NOT_USED  &SRC.GPSR03 */

/*SW Int 4*/
#define IVH_PROGSOIBNK0_INTSRC &SRC.GPSR10

/*SW Int 5*/
#define IVH_PROGSOIBNK1_INTSRC &SRC.GPSR11

/*SW Int 6*/
#define IVH_PROGSOIBNK2_INTSRC &SRC.GPSR12

/*SW Int 7*/
#define IVH_PROGSOIBNK3_INTSRC &SRC.GPSR13

/*SW Int 8*/
#define EPM_SYNCPRE_INTSRC     &SRC.GPSR20

/*SW Int 9*/
#define ESC_SYNCPRE_INTSRC     &SRC.GPSR21

/*SW Int 10*/
/*#define NOT_USED  &SRC.GPSR22*/

/*SW Int 11*/
/*#define NOT_USED  &SRC.GPSR23*/

#endif


/*Define Section for JDP-CPU (for IFX see above)*/
/************************************************/

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include RBA_REG_INTC_H

/* type definition for Interrupt-Source. Different base type for IFX(u32) and JDP(u8)*/
typedef volatile uint8* SWADP_ptrIntSrc_t;

/* Define Macros for Interrupt usage*/
/*DO NOT CHANGE THESE MACRO!*/
#define SWAdp_SetIrq(SRCNUM)  *SRCNUM = ((uint8) 0x2)
#define SWAdp_ClrIrq(SRCNUM)  *SRCNUM = ((uint8) 0x1)

/*SW Int  0*/
/*MUST NOT BE USED, RESERVED FOR OS &INTC.SSCIR[0]*/

/*SW Int  0*/
/*MUST NOT BE USED, RESERVED FOR OS &INTC.SSCIR[1]*/

/*SW Int  0*/
/*MUST NOT BE USED, RESERVED FOR OS&INTC.SSCIR[2]*/

/*SW Int  0*/
/*#define NOT_USED  &INTC.SSCIR[3]*/

/*SW Int  1*/
/*#define NOT_USED  &INTC.SSCIR[4]*/

/*SW Int  2*/
#define IVH_PROGSOIBNK2_INTSRC &INTC.SSCIR[5]

/*SW Int  3*/
#define IVH_PROGSOIBNK3_INTSRC &INTC.SSCIR[6]

/*SW Int  4*/
/*#define NOT_USED    &INTC.SSCIR[7]*/

/*SW Int  5*/
/*#define NOT_USED    &INTC.SSCIR[8]*/

/*SW Int  6*/
/*#define NOT_USED    &INTC.SSCIR[9]*/

/*SW Int  7*/
/*#define NOT_USED    &INTC.SSCIR[10]*/

/*SW Int  8*/
/*#define NOT_USED    &INTC.SSCIR[11]*/

/*SW Int  9*/
/*#define NOT_USED    &INTC.SSCIR[12]*/

/*SW Int  10*/
/*#define NOT_USED    &INTC.SSCIR[13]*/

/*SW Int  11*/
/*#define NOT_USED    &INTC.SSCIR[14]*/

/*SW Int  12*/
/*#define NOT_USED    &INTC.SSCIR[15]*/

/*SW Int  13*/
/*#define NOT_USED    &INTC.SSCIR[16]*/

/*SW Int  14*/
/*#define NOT_USED    &INTC.SSCIR[17]*/

/*SW Int  15*/
/*#define NOT_USED    &INTC.SSCIR[18]*/

/*SW Int  16*/
/*#define NOT_USED    &INTC.SSCIR[19]*/

/*SW Int  17*/
/*#define NOT_USED    &INTC.SSCIR[20]*/

/*SW Int  18*/
/*#define NOT_USED    &INTC.SSCIR[21]*/

/*SW Int  19*/
/*#define NOT_USED    &INTC.SSCIR[22]*/

/*SW Int  20*/
/*#define NOT_USED    &INTC.SSCIR[23]*/

/*SW Int  24*/
#define ESC_SYNCPRE_INTSRC       &INTC.SSCIR[24]

/*SW Int  22*/
#define IVH_PROGSOIBNK1_INTSRC   &INTC.SSCIR[25]

/*SW Int  23*/
#define IVH_PROGSOIBNK0_INTSRC   &INTC.SSCIR[26]

/*SW Int  24*/
#define EPM_SYNCPRE_INTSRC       &INTC.SSCIR[27]


/*SW Int  25*/
/*#define NOT_USED    &INTC.SSCIR[28]*/

/*SW Int  26*/
/*#define NOT_USED    &INTC.SSCIR[29]*/

/*SW Int  27*/
/*#define NOT_USED    &INTC.SSCIR[30]*/

/*SW Int  28*/
/*#define NOT_USED    &INTC.SSCIR[31]*/
#endif


#endif // SWAdp_SWINTRPT_H



