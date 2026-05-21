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
 * $Namespace_:\Misc\WdgIf$
 * $Class_____:H$
 * $Name______:WdgIf_Types$
 * $Variant___:AR40.7.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

 #ifndef WDGIF_TYPES_H
 #define WDGIF_TYPES_H
 /*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
 /*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define WDGIF_TYPES_AR_RELEASE_MAJOR_VERSION            (4)
#define WDGIF_TYPES_AR_RELEASE_MINOR_VERSION            (0)
#define WDGIF_TYPES_AR_RELEASE_REVISION_VERSION         (2)
#define WDGIF_TYPES_SW_MAJOR_VERSION                    (7)
#define WDGIF_TYPES_SW_MINOR_VERSION                    (0)
#define WDGIF_TYPES_SW_PATCH_VERSION                    (0)

 /*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
/*TRACE[WDGIF010] All type definations in WdgIf_Types.h*/
 typedef enum
 {
        WDGIF_UNINIT,
        WDGIF_IDLE,
        WDGIF_BUSY
 }WdgIf_StatusType;

 /*TRACE[WDGIF016] Definations of WdgIf Mode Type*/
 typedef enum
 {
        WDGIF_OFF_MODE,
        WDGIF_SLOW_MODE,
        WDGIF_FAST_MODE
 }WdgIf_ModeType;

 /*Old :  WdgIf_RequestType_t usage will be depriciated and later discontinued.
  *New :  WdgIf_Rb_RequestType_tst will be used instead*/
 typedef struct
 {
     VAR(uint32,AUTOMATIC)  rb_responseTime;        /* current response time in microsec */
     VAR(uint32,AUTOMATIC)  rb_timeStampLastTrans;  /* timestamp of last SPI transmission in timer ticks */
     VAR(uint8,AUTOMATIC)   rb_currentRequestMm;    /* current request of monitoring module (0..16) */
     VAR(uint8,AUTOMATIC)   rb_errorCounter;        /* value of error counter (0..7) */
     VAR(uint8,AUTOMATIC)   rb_statusBitsMm;        /* status bits of the monitoring module (bit coded) */
 } WdgIf_RequestType_t;


  typedef struct
  {
      VAR(uint32,AUTOMATIC)  tiResp_u32;          /* current response time in microsec */
      VAR(uint32,AUTOMATIC)  tiStampLastTx_u32;   /* timestamp of last SPI transmission in timer ticks */
      VAR(uint8,AUTOMATIC)   xCurrReq_u8;         /* current request of monitoring module (0..16) */
      VAR(uint8,AUTOMATIC)   cntrErr_u8;          /* value of error counter (0..7) */
      VAR(uint8,AUTOMATIC)   stMm_u8;             /* status bits of the monitoring module (bit coded) */
  } WdgIf_Rb_RequestType_tst;

#endif  /* WDGIF_TYPES_H */

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.7.0.0; 0     16.07.2015 MAL6KOR
 *   CSCRM00881375 : Software version update & MISRA 2012 warning analysis & 
 *   removal
 * 
 * AR40.6.0.0; 0     16.01.2015 JGU4KOR
 *   CSCRM00725008: Modified for E01/2015 release
 * 
 * AR40.5.1.0; 0     30.10.2014 JGU4KOR
 *   CSCRM00738394: Update the software release version for E10/2014 (pre 
 *   release)
 * 
 * AR40.5.0.0; 0     02.07.2014 MAL6KOR
 *   CSCRM00677142 : Check and correct BASD header's in C and H file for WdgS
 * 
 * AR40.4.0.0; 1     27.12.2013 JGU4KOR
 *   updation of SW major & minor version number
 * 
 * AR40.4.0.0; 0     03.12.2013 JGU4KOR
 *     CSCRM00572711: Review changes for Compiler Abstraction
 * 
 * AR40.3.0.0; 1     10.10.2013 JGU4KOR
 *   CSCRM00522972 : To include new typedef struct WdgIf_Rb_RequestType_tst
 * 
 * AR40.3.0.0; 0     05.07.2013 MAL6KOR
 *   Renamed from WdgIf_types.h(AR40.3.0.0;0)  to WdgIf_Types.h
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:WdgIf_Types$
 **********************************************************************************************************************
</BASDKey>*/
