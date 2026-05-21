/*<RBHead>
*************************************************************************
* *
* ROBERT BOSCH GMBH *
* STUTTGART *
* *
* Alle Rechte vorbehalten - All rights reserved *
* *
*************************************************************************
*************************************************************************
* Administrative Information (automatically filled in by eASEE) *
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

#ifndef _DIAACTR_ELECHBRDGDIAG_PRIV_H
#define _DIAACTR_ELECHBRDGDIAG_PRIV_H


/************************************************************************************************************/
/*                                         Defines                                                          */
/************************************************************************************************************/

/* OL Running states - Internal message                                                                     */
#define DIAACTR_ELECHBRDGDIAG_OLDIAGNOTRUNNG   0            /* Open load diagnosis not running              */
#define DIAACTR_ELECHBRDGDIAG_OLDIAGDURN       1            /* Open load diagnosis normal duration          */
#define DIAACTR_ELECHBRDGDIAG_OLEXTDDURN       2            /* Open load diagnosis in extended duration     */

/* Error type limits */
#define    DIAACTR_ELECHBRDGDIAG_ERRNONE        0           /* No error                                     */
#define    DIAACTR_ELCHBRDGDIAG_ERRNRMAX       11           /* Limit for Error type                         */

/* Signal initialisation status */
#define DIAACTR_ELECHBRDGDIAG_SIGNOTINI         0           /* Signal not initialised                       */
#define DIAACTR_ELECHBRDGDIAG_SIGINI            1           /* signal initialised                           */

/* Error index max value */
#define DIAACTR_ELECHBRDGDIAG_ERRIDXMAX         255         /* Error index maximum                          */

/* Ignore first two results from HWE when diagnosis is re-enabled or coming from open load diagnosis        */
/* [disable mode] or during initialisation                                                                  */
#define DIAACTR_ELECHBRDGDIAG_RESOK             0           /* Diagnosis result is OK                       */
#define DIAACTR_ELECHBRDGDIAG_RESNOTOK          1           /* Diagnosis result not OK                      */
#define DIAACTR_ELECHBRDGDIAG_FIRSTRES          2           /* Ignore first HWE result                      */
#define DIAACTR_ELECHBRDGDIAG_SECRES            3           /* Ignore second HWE result                     */

/* Maximum time for test pulse completion                                                                   */
#define DIAACTR_ELECHBRDGDIAG_MAXTITSTPLS       15          /* Wait time 150ms                              */

/* Reason for open load diagnosis abort applicable only if open load configured in switchoff \ disable mode */
#define DIAACTR_ELECHBRDGDIAG_OLNOTABORT                    0   /* Open load diagnosis not aborted          */
#define DIAACTR_ELECHBRDGDIAG_REAS_OLABORT_ABORTREQD        1   /* OL aborted requested by Actuator DE      */
#define DIAACTR_ELECHBRDGDIAG_REAS_OLABORT_DEBACTVEXTD      2   /* "" debounce active in extended duration  */
#define DIAACTR_ELECHBRDGDIAG_REAS_OLABORT_DIAGDI           3   /* "" Diagnosis disabled                    */
#define DIAACTR_ELECHBRDGDIAG_REAS_OLABORT_OLTSTDFLGNOTSET  4   /* "" OL tested flag not set                */
#define DIAACTR_ELECHBRDGDIAG_REAS_OLABORT_SWTOFFMODREQREJ  5   /* "" Switchoff requested but rej by HWE    */
#define DIAACTR_ELECHBRDGDIAG_REAS_OLABORT_SWTOFFMODABORT   6   /* "" Switchoff mode diagnosis aborted      */

/************************************************************************************************************/
/*                                      Private Functions                                                   */
/************************************************************************************************************/

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_RstDfcDeb -- Reset all DFC's except open load DFC                                  */
/* Input parameter - Signal object (pDiagSignal)                                                            */
/*                                                                                                          */
/************************************************************************************************************/

void DiaActr_ElecHBrdgDiag_RstDfcDeb(const DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal);

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_RstOLDfcDeb -- Reset Open load DFC                                                 */
/* Input parameter - Signal object (pDiagSignal)                                                            */
/*                                                                                                          */
/************************************************************************************************************/
void DiaActr_ElecHBrdgDiag_RstOLDfcDeb(const DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal);

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_SetOLAbortSt -- Set Open load abort state                                          */
/* Input parameter  - Signal object (pDiagSignal)                                                           */
/* Return value - void                                                                                      */
/*                                                                                                          */
/************************************************************************************************************/
void DiaActr_ElecHBrdgDiag_SetOLAbortSt(DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal);

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_PrmntHotErr -- Determine Permanent error / preliminary heal                        */
/*                                      for short circuit / over temperature                                */
/*                                      called during diagnosis disable / 0x7FFF                            */
/* Input parameter  - Signal object  (pDiagSignal)                                                          */
/*                  - Test flag required (TstFlgReqd)                                                       */
/* Return value - FALSE  Permanent error not detected                                                       */
/* Return value - TRUE  Permanent error detected                                                            */
/*                                                                                                          */
/************************************************************************************************************/

bool DiaActr_ElecHBrdgDiag_PrmntHotErr(const DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal,
                                       uint8 TstFlgReqd);                   /* Pointer to signal para obj   */

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_ErrSts -- Determine error status for short circuit / over temperature /            */
/*                                  open load in normal drive mode                                          */
/* Input parameter - Diagnosis info (tmp_HBrDiagInfo)                                                       */
/*                 - Error type  (ErrTyp)                                                                   */
/* Return value - FALSE  No error                                                                           */
/* Return value - TRUE   Error present                                                                      */
/*                                                                                                          */
/************************************************************************************************************/
bool DiaActr_ElecHBrdgDiag_ErrSts(uint32 tmp_HBrDiagInfo,uint8 ErrTyp);

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_TestPls -- Test pulse related handling function                                    */
/* Input parameters - Signal object  (pDiagSignal)                                                          */
/*                  - Signal parameter object  (SigPrmStruct)                                               */
/*                  - HWE diagnosis info (tmp_HBrDiagInfo)                                                  */
/*                  - Test pulse status (stTestPlsFinshd)                                                   */
/*                                                                                                          */
/************************************************************************************************************/

void DiaActr_ElecHBrdgDiag_TestPls
            (DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal,           /* Pointer to Signal object          */
             const DiaActr_ElecHBrdgDiagSigPrmClass_t * SigPrmStruct,        /*Pointer to sig paramtr obj   */
             uint32 tmp_HBrDiagInfo,
             bool stTestPlsFinshd);                                    /* Test pulse finished status        */
//***********************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_AnyHotErr - Check for any short circuit /OT error                                  */
/* Input parameter - Signal object (pDiagSignal)                                                            */
/*                 - HWE info (tmp_HBrDiagInfo)                                                             */
/* Interface returns the following values                                                                   */
/* Return value - FALSE - No error detected                                                                 */
/* Return value - TRUE - Error detected                                                                     */
/*                                                                                                          */
/************************************************************************************************************/

bool DiaActr_ElecHBrdgDiag_AnyHotErr
            (const DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal,         /* Pointer to Signal object       */
             uint32 tmp_HBrDiagInfo);
/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_OpenLoad -- Internal function for open load diagnosis                              */
/* Input parameters - Signal object  (pDiagSignal)                                                          */
/*                  - Signal parameter object  (SigPrmStruct)                                               */
/*                  - Error information  (tmp_HBrDiagInfo)                                                  */
/*                  - OL abort reason  (OlAbortReas)                                                        */
/*                  - Scheduling time  (dT)                                                                 */
/* Return value - Indicates whether then H-Bridge output is controlled by diagnosis                         */
/*                            software or not (stDiagCtrl)                                                  */
/*                                                                                                          */
/************************************************************************************************************/

uint8 DiaActr_ElecHBrdgDiag_OpenLoad
            (DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal,            /* Pointer to Signal object         */
             const DiaActr_ElecHBrdgDiagSigPrmClass_t * SigPrmStruct,         /* Signal parameter object    */
             uint32 *tmp_HBrDiagInfo,                                         /* Error information          */
             uint8 *OlAbortReas,                                        /* Open load abort reason           */
             sint32 dT);

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_HndlgDiagInfoDis -- Interface for handling diagnosis info when diagnosis           */
/*                                           is disabled                                                    */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/* Return type     - Error information                                                                      */
/*                                                                                                          */
/************************************************************************************************************/

uint32 DiaActr_ElecHBrdgDiag_HndlgDiagInfoDis(DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal);

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_ErrRprt -- Error reporting                                                         */
/* Input parameter - Signal object (pDiagSignal)                                                            */
/*                 - dT( Scheduling time )                                                                  */
/*                                                                                                          */
/************************************************************************************************************/

void DiaActr_ElecHBrdgDiag_ErrRprt(const DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal, sint32 dT);

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_OLActvSwtOff - Checking of Switch Off required in case of OL active mode           */
/* Input parameter - Signal object (pDiagSignal)                                                            */
/* Interface returns the following values                                                                   */
/* Return value -   FALSE - No Switch Off required                                                          */
/* Return value -   TRUE - Switch Off required                                                              */
/*                                                                                                          */
/************************************************************************************************************/

bool DiaActr_ElecHBrdgDiag_OLActvSwtOff(const DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal);

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_OLActvTestPlsReqd - OL active mode check test pulse required during preliminary    */
/*                                      error / permanent error /preliminary heal                           */
/* Input parameter - Signal object (pDiagSignal)                                                            */
/* Interface returns the following values                                                                   */
/* Return value - FALSE - No Test Pulse required                                                            */
/* Return value - TRUE - Test Pulse required                                                                */
/*                                                                                                          */
/************************************************************************************************************/

bool DiaActr_ElecHBrdgDiag_OLActvTestPlsReqd(const DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal);

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_stWait - Diagnosis wait state during initialisation / open load diagnosis          */
/*                                to short circuit diagnosis / diagnosis re-enable                          */
/* Input parameter - Signal object (pDiagSignal)                                                            */
/* Interface returns the following values                                                                   */
/* Return value - void                                                                                      */
/*                                                                                                          */
/************************************************************************************************************/

void DiaActr_ElecHBrdgDiag_stWait(DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal);

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_UpdMeasPnt -- Internal function to update the measurement points                   */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/*                 - Diagnosis Disable  (stDiagDi)                                                          */
/*                 - Error information  (HBrDiagInfo)                                                       */
/*                 - OL Abort reason  (OlAbortReas)                                                         */
/*                                                                                                          */
/************************************************************************************************************/

void DiaActr_ElecHBrdgDiag_UpdMeasPnt(const DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal ,
                                      bool stDiagDi,uint32 HBrDiagInfo,uint8 OlAbortReas,
                                      uint8 AbortReqd);

#endif
