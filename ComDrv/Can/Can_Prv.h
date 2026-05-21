/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Can$
* $Class_____:H$
* $Name______:Can_Prv$
* $Variant___:AR40_COMMON.18.0.1$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef CAN_PRV_H
#define CAN_PRV_H

#include "Can_Cfg.h"

/*
 ***************************************************************************************************
 * Constants definition
 ***************************************************************************************************
 */
#define CAN_APIID_INIT                         (0U)
#define CAN_APIID_MAINFUNCTION_WRITE           (1U)
#define CAN_APIID_INITCONTROLLER               (2U)
#define CAN_APIID_SETCONTROLLERMODE            (3U)
#define CAN_APIID_DISABLECONTROLLERINTERRUPTS  (4U)
#define CAN_APIID_ENABLECONTROLLERINTERRUPTS   (5U)
#define CAN_APIID_WRITE                        (6U)
#define CAN_APIID_GETVERSIONINFO               (7U)
#define CAN_APIID_MAINFUNCTION_READ            (8U)
#define CAN_APIID_MAINFUNCTION_BUSOFF          (9U)
#define CAN_APIID_MAINFUNCTION_WAKEUP          (10U)
#define CAN_APIID_CBK_WAKEUP                   (11U)
#define CAN_APIID_MAINFUNCTION_MODE            (12U)
#define CAN_APIID_CHANGEBAUDRATE               (13U)
#define CAN_APIID_CHECKBAUDRATE                (14U)
#define CAN_APIID_SETBAUDRATE                  (15U)
#define CAN_MAX_INTR_COUNT                     (255U)

/*
 ***************************************************************************************************
 * Macro definition
 ***************************************************************************************************
 */
/* Check for Whether given condition is satisfied,call DetReportError */
#if (CAN_DEV_ERROR_DETECT == STD_ON)
#define CAN_DET_REPORT_ERROR(x,i,s,e) if(x)                                                             		\
                                      {                                                                 		\
                                           (void) Det_ReportError(CAN_MODULE_ID,(uint8)i, (uint8)s, (uint8)e); 	\
                                           return;                                                      		\
                                      }

#define CAN_DET_REPORT_ERROR_NOTOK(x,i,s,e) if(x)                                                              		\
                                            {                                                                  		\
                                                 (void) Det_ReportError(CAN_MODULE_ID,(uint8)i, (uint8)s, (uint8)e);\
                                                  return CAN_NOT_OK;                                          		\
                                            }
#define CAN_DET_REPORT_ERROR_ENOTOK(x,i,s,e) if(x)                                                              		\
                                            {                                                                  		 	\
                                                  (void) Det_ReportError(CAN_MODULE_ID,(uint8)i, (uint8)s, (uint8)e); 	\
                                                   return E_NOT_OK;                                             		\	
                                            }
#else
#define CAN_DET_REPORT_ERROR(x,i,s,e)
#define CAN_DET_REPORT_ERROR_NOTOK(x,i,s,e)
#define CAN_DET_REPORT_ERROR_ENOTOK(x,i,s,e)
#endif

/*Can Hardware IP type*/
typedef enum
{
    MCAN,
    MULTICAN,
    DCAN,
    AFCAN ,
    ZYNQCAN,
    RSCAN,
    FLEXCAN
}Can_IPType_ten;

/**************************************************************************************************/
#endif /*CAN_PRV_H*/

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40_COMMON.18.0.1; 1     28.08.2015 ROP6KOR
*   CSCRM00955900 : Solve the new set of MISRA warnings generated from cchecker 
*   tool version 1.4.1
* 
* AR40_COMMON.18.0.1; 0     18.08.2015 ROP6KOR
*   CSCRM00955900 : Solve the new set of MISRA warnings generated from cchecker 
*   tool version 1.4.1
* 
* AR40_COMMON.18.0.0; 0     30.06.2015 ROP6KOR
*   CSCRM00896417: Added a new enum containing different CAN IP types.
* 
* AR40_COMMON.17.10.0; 0     26.05.2015 ROP6KOR
*   CSCRM00835354 : Design new AR4.2.1 API Can_SetBaudrate as existing API 
*   Can_ChangeBaudrate does not consider CAN-FD baudrates.
* 
* AR40_COMMON.3.6.0; 1     27.02.2013 HMA2KOR
*   Review changes done.
* 
* AR40_COMMON.3.6.0; 0     25.02.2013 HMA2KOR
*   Updated with change baudrate feature.
* 
* AR40_COMMON.3.2.0; 0     03.08.2012 UAK1COB
*   CSCRM00438996 - AR4.0 Xilinx CAN Driver upgrade for ComStd package
* 
* AR40_COMMON.3.0.0; 0     12.07.2012 UAK1COB
*   General Can for Ar4.0 for Xilinx controller
* 
* $
**********************************************************************************************************************
</BASDKey>*/
