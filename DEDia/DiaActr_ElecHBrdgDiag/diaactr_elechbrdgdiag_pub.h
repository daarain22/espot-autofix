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

#ifndef _DIAACTR_ELECHBRDGDIAG_PUB_H
#define _DIAACTR_ELECHBRDGDIAG_PUB_H

#include "hbr.h"                                    /* To include HBr functionality                         */
#include "dsm.h"                                    /* To include dsm functionality                         */
#include "srvb.h"                                   /* To include basic service library #defines            */

/*
 *************************************************************************************************************
 * Types
 *************************************************************************************************************
 */
/************************************************************************************************************/
/*                                  Calibration parameter Class                                             */
/************************************************************************************************************/
typedef struct {
    /* SC, OT diagnosis                                                                                     */
    sint16          tiBtwTestPrel_C;                        /* Time between test during prelim error and    */
                                                            /* prelim heal                                  */
    sint16          tiBtwTestPrmnt_C;                       /* Time between test during Permanent error     */

    sint16          tiBtwTestPrmntOL_C;                     /* Time between test during permanent error for */
                                                            /* OL diagnosis in continuous mode              */

    /* Following are for OL diagnosis in disable (switchoff) mode                                           */
    sint16          tiOpenLoadDiagDurn_C;                   /* Open load diagnosis duration                 */
    sint16          tiExtdOpenLoadDiagDurn_C;               /* Extended open load diagnosis duration        */    
} DiaActr_ElecHBrdgDiagSigPrmClass_t;
/************************************************************************************************************/

/* Hint :
* tiOpnLoadDiagDurn_C > (OL delay time configured in hwe + max(debdef_c,debok_c for OL))
* tiExtdOpnLoadDiagDurn_C > max(debdef_c,debok_c for OL)
*/

/************************************************************************************************************/
/*                                      Diagnosis Error Class                                               */
/************************************************************************************************************/
typedef struct {
    DSM_DFCType         DFCTyp;                             /* DFC name of the error                        */
    uint8               ErrTyp;                             /* Error type                                   */
} DiaActr_ElecHBrdgDiagErrClass_t;
/************************************************************************************************************/

/************************************************************************************************************/
/*                                      Diagnosis Signal Class                                              */
/************************************************************************************************************/
typedef struct
{
    Hbr_Signal_t        SigId;                              /* Signal name used in HWE                      */

    SrvB_SWTmrS16       tmrTiBtwTest;                       /* Timer for time between test- short circuit   */
    SrvB_SWTmrS16       tmrTstPls;                          /* Timer for Test Pulse Completion              */

    uint32              SigErrInfo;                         /* Actual HWE error information                 */
    uint32              OLSigErrInfo;                       /* Open load error information                  */
    uint8               stIniTestPls;                       /* Status of initialise test pulse              */
    uint8               SigIniSts;                          /* Signal initialised status                    */

    uint8               TestPlsReq;                         /* Current test pulse request state             */
    uint8               stDiagCtrl;                         /* Diagnosis control status                     */

    uint8               StsTestPlsRunngNotCmpl;             /* Status of Test Pulse running not complete    */
    uint8               TestPlsRqrd;                        /* Test pulse required                          */
    uint8               stTestPlsRejctd;                    /* Test pulse requested but rejected by HWE     */

    uint8               stDiagRes;                          /* Diagnosis result status                      */
    uint8               i_openload;                         /* Store index for open load error              */

    uint8               stOLAbortReq;                       /* OL diagnosis abort request status            */
    uint8               stOLDiagMode;                       /* Configured Open Load diagnosis mode          */
    uint8               stOLDiag;                           /* Open load diagnosis status                   */
    uint8               stAddOLDiag;                        /* Additional OL diagnosis status               */

    uint8               stOlTestFlg;                        /* Status of Open Load Test Flag                */

    uint8               nrDiagErr;                          /* Number of errors                             */
    DiaActr_ElecHBrdgDiagErrClass_t * DiagHBrdgErr;         /* Points to the error object array             */
} DiaActr_ElecHBrdgDiagSigClass_t;
/************************************************************************************************************/


/************************************************************************************************************/
/*                                          Macros                                                          */
/************************************************************************************************************/
/* \param HbrdgSigName is the character string which is the name of the diagnostic                          */
/* signal object defined by this macro                                                                      */
/* \param NrError defines the number of errors for the signal. Depending on it                              */
/* a array will be defined with NrError element objects                                                     */


#define DiaActr_ElecHBrdgDiagDef(HBrdgSigName, NrError)                           \
    /* MISRA RULE 19.10 VIOLATION: Here no braces on the parameters are used */   \
    static DiaActr_ElecHBrdgDiagErrClass_t HBrdgSigName##_ErrObj[ NrError ];      \
    static DiaActr_ElecHBrdgDiagSigClass_t HBrdgSigName = {                       \
        (Hbr_Signal_t)0,                        \
        { 0 },                                  \
        { 0 },                                  \
        0,                                      \
        0,                                      \
        0,                                      \
        0,                                      \
        0,                                      \
        0,                                      \
        0,                                      \
        0,                                      \
        0,                                      \
        0,                                      \
        0,                                      \
        0,                                      \
        0,                                      \
        0,                                      \
        0,                                      \
        0,                                      \
        NrError,                                \
        HBrdgSigName##_ErrObj                   \
        };
/************************************************************************************************************/




/*
 *************************************************************************************************************
 * Methods / Functions
 *************************************************************************************************************
 */

/************************************************************************************************************/
/*                              Initialisation functions                                                    */
/************************************************************************************************************/
__PRAGMA_USE__CODE__devlib__LowSpeed__START
/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiagSigIni -- Initialise the signal with default values                                 */
/* Input parameters - Signal object (pDiagSignal)                                                           */
/*                  - Hbr Signal Name (SigId)                                                               */
/*                                                                                                          */
/************************************************************************************************************/

extern void DiaActr_ElecHBrdgDiagSigIni
            (DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal,          /* Pointer to Signal object            */
             Hbr_Signal_t SigId);                                    /* HBridge signal name/identifier      */

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiagErrIni -- Initialise the next undefined error in the error array                    */
/* Input parameter - Signal Object (pDiagSignal)                                                            */
/*                 - DFC name for the error (DFCTyp)                                                        */
/*                 - Error type  (ErrTyp)                                                                   */
/*                                                                                                          */
/* Return value: 0 --> Initialisation successful.                                                           */
/* Return value: 1 --> Initialisation failed [Error object array full]                                      */
/* Return value: 2 --> Initialisation failed [Unsupported error tyep]                                       */
/* Return value: 3 --> Initialisation failed [More than one DFC for the same error type]                    */
/* Return value: 4 --> Initialisation failed [More than one error type for the same DFC]                    */
/*                                                                                                          */
/************************************************************************************************************/

extern uint8 DiaActr_ElecHBrdgDiagErrIni
            (DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal,          /* Pointer to Signal object            */
             DSM_DFCType DFCTyp,                                     /* DFC name of the error               */
             uint8 ErrTyp);                                          /* Error Type                          */

__PRAGMA_USE__CODE__devlib__LowSpeed__END

__PRAGMA_USE__CODE__devlib__NormalSpeed__START
/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag -- Main service to perform diagnosis                                               */
/* Input parameters - Signal object (pDiagSignal)                                                           */
/*                  - Signal parameter object (SigPrmStruct)                                                */
/*                  - Diagnosis enable / disable  (stDiagDi)                                                */
/*                  - scheduling time  (dT)                                                                 */
/* Return value - 0 - Signal not initialised, no diagnosis                                                  */
/*              - 1 - Signal initialised then do diagnosis                                                  */
/*                                                                                                          */
/************************************************************************************************************/

extern uint8 DiaActr_ElecHBrdgDiag
            (DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal,         /* Pointer to Signal object            */
             const DiaActr_ElecHBrdgDiagSigPrmClass_t * SigPrmStruct,        /*Pointer to signal para obj   */
             bool stDiagDi,                                           /* Diagnosis disable(1) /enable(0)    */
             sint32 dT);

__PRAGMA_USE__CODE__devlib__NormalSpeed__END
/************************************************************************************************************/
/*                              Open Load Diagnosis Methods                                                 */
/************************************************************************************************************/
__PRAGMA_USE__CODE__devlib__LowSpeed__START
/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_SetOpenLoadMod - Interface to set open load diagnosis mode                         */
/* Input parameters - Signal object  (pDiagSignal)                                                          */
/*                  - Open load diagnosis mode  (DiagMod)                                                   */
/* Interface returns the following values                                                                   */
/* Return value = 0 - Open load diagnosis mode is set  [Successfull]                                        */
/* Return value = 1 - Open load diagnosis mode not set [Not successfull]                                    */
/* Return value = 2 - Open load diagnosis mode not switchable [Not successfull]                             */
/************************************************************************************************************/

extern uint8 DiaActr_ElecHBrdgDiag_SetOpenLoadMod
            (DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal,
             uint8 DiagMod);
__PRAGMA_USE__CODE__devlib__LowSpeed__END

__PRAGMA_USE__CODE__devlib__NormalSpeed__START
/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_GetOpenLoadMod - Interface to get open load diagnosis mode configured              */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/* Return value - DIAACTR_ELECHBRDGDIAG_OLMODNOTCFG   [OL diagnosis mode not configured                     */
/* Return value - DIAACTR_ELECHBRDGDIAG_OLMODSWTOFF   [OL diag configured - SwitchOff/Disable mode          */
/* Return value - DIAACTR_ELECHBRDGDIAG_OLMODACTV     [OL diag configured - Active/Normal drive mode        */
/************************************************************************************************************/

extern uint8 DiaActr_ElecHBrdgDiag_GetOpenLoadMod
            (const DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal);         /* Pointer to Signal object      */


/************************************************************************************************************/
/* Following methods are required only in case of OL diagnosis in disable/switchoff mode                    */
/************************************************************************************************************/

/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_OpenLoadDiagReq - Interface used for requesting open load diagnosis                */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/* Interface returns the following values                                                                   */
/* Return value = 0 - Request accepted                                                                      */
/* Return value = 1 - Request not accepted (Signal initialization [by calling function                      */
/*                              DiaActr_ElecHBrdgDiagSigIni()] is not done                                  */
/* Return value = 2 - Request not accepted (Open load diag mode is other than Switchoff/Disable)            */
/* Return value = 3 - Request not accepted (Open load error not initialised)                                */
/* Return value = 4 - Request not accepted (Reason can be OL diag is already requested/running)             */
/************************************************************************************************************/

extern uint8 DiaActr_ElecHBrdgDiag_OpenLoadDiagReq
            (DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal);         /* Pointer to Signal object            */


/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_OpenLoadDiagAbort - interface for aborting open load diagnosis                     */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/* Interface returns the following values                                                                   */
/* Return value = 0 - Request accepted                                                                      */
/* Return value = 1 - Request not accepted (Signal initialization [by calling function                      */
/*                              DiaActr_ElecHBrdgDiagSigIni()] is not done)                                 */
/* Return value = 2 - Request not accepted (Open load diag mode is other than Switchoff/Disable)            */
/* Return value = 3 - Request not accepted (Open load error not initialised)                                */
/* Return value = 4 - Request not accepted (Open load diag is not in requested/running state)               */
/************************************************************************************************************/

extern uint8 DiaActr_ElecHBrdgDiag_OpenLoadDiagAbort
            (DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal);         /* Pointer to Signal object            */


/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_GetOpenLoadDiagSts - Interface to get the status of open load diagnosis            */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/* Interface returns the following values                                                                   */
/* Return value =0 --> Open load diagnosis not requested                                                    */
/* Return value =1 --> Open load diagnosis requested                                                        */
/* Return value =2 --> Open load diagnosis running                                                          */
/* Return value =3 --> Open load diagnosis over                                                             */
/* Return value =4 --> Open load diagnosis aborted                                                          */
/************************************************************************************************************/

extern uint8 DiaActr_ElecHBrdgDiag_GetOpenLoadDiagSts
            (const DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal);         /* Pointer to Signal object      */

/************************************************************************************************************/

/************************************************************************************************************/
/*                                      Other methods/functions                                             */
/************************************************************************************************************/

/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_GetDiagCtrl - Method to indicate whether the H-Bridge output is                    */
/*                                     controlled by Diagnosis software                                     */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/* Return value  0 - Diagnosis software is not controlling the H-Bridge output                              */
/* Return value >0 - Diagnosis software is controlling the H-Bridge output                                  */
/*               1 - H-Bridge output switched off for protection of powerstage (SC/OT err exist)            */
/*               2 - Test pulse requested and awaited for it's completion (SC/OT err exist)                 */
/*               3 - Switchoff mode diagnosis is active (OL diagnosis in disable/swtoff mode)               */
/* Note: In case of test pulse requested but no more the diagnosis software is                              */
/* waiting for it's completion, then the return value will be '0'                                           */
/************************************************************************************************************/

extern uint8 DiaActr_ElecHBrdgDiag_GetDiagCtrl
            (const DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal);         /* Pointer to Signal object      */

/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_GetSigQly - Method to return the signal quality                                    */
/* Input Parameter - Signal object (pDiagSignal)                                                            */
/* Return value 0  - Signal Quality Ok                                                                      */
/*              6  - Signal quality REDUCED                                                                 */
/*              15 - Signal quality INVALID                                                                 */
/************************************************************************************************************/

extern uint DiaActr_ElecHBrdgDiag_GetSigQly
            (const DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal);         /* Pointer to Signal object      */

/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_RepDi - Method to disable or enable reporting of error to DSM                      */
/*                                             only for UV,CL and CR errors                                 */    
/* Input parameter - Signal object (pDiagSignal)                                                            */
/*                 - Error type (ErrTyp)                                                                    */
/*                 - Report Disable (RepDi)                                                                 */
/* Return value FALSE  - Not possible to Set [Reason error types other than UV,Cl or CR]                    */
/*              TRUE   - Successfully set                                                                   */
/************************************************************************************************************/
__PRAGMA_USE__CODE__devlib__NormalSpeed__END

#endif
