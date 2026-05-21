/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:H$
* $Name______:DcmDspUds_Roe_Priv$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_ROE_PRIV_H
#define _DCMDSPUDS_ROE_PRIV_H


/**
 ***************************************************************************************************
            Response On Event (ROE) service
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_RESPONSEONEVENT_ENABLED != DCM_CFG_OFF)

#if (DCM_CFG_ROE_WINTIMEINREPEVENTSREQ != DCM_CFG_OFF)
#define DCM_DSP_ROE_MINREQLEN        0x2u        /* Minimum request length including event window time */
#else
#define DCM_DSP_ROE_MINREQLEN        0x1u        /* Minimum request length excluding event window time */
#endif

#define DCM_DSP_ROE_STORAGEBIT_MSK   0x40u      /* Bit mask to obtain the storage state bit from event type */
#define DCM_DSP_ROE_POSEVENT         0x0u        /* Position of the eventType in request message */
#define DCM_DSP_ROE_POSWINDOWTIME    0x1u        /* Position of the event window time in the request message */
#define DCM_ROE_POSEVENTRECORD       0x2u        /* Position of the event record in the request message */
#define DCM_ROE_INFINITETIME         0x02u       /* Macro for infinite event window time */

/* Definitions of states of DSC service */
typedef enum
{
    DCM_DSP_ROE_INIT,              /* Initialisation state           */
    DCM_DSP_ROE_CHECKPERMISSION,   /* ROE state to check permissions */
    DCM_DSP_ROE_CONTROLEVENT,      /* ROE state to clear events      */
    DCM_DSP_ROE_SETUPEVENT,        /* ROE state to setup events      */
    DCM_DSP_ROE_REPORTEVENTS       /* ROE state to report events     */
}Dcm_DspRoeState_ten;

#endif  /* DCM_CFG_DSP_RESPONSEONEVENT_ENABLED */

#endif   /* _DCMDSPUDS_ROE_PRIV_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* AR40.1.0.0; 2     29.09.2011 OPI2KOR
*   Camel Case for file names
* 
* AR40.1.0.0; 1     27.09.2011 OPI2KOR
*   Integration of AR40.1.0.0 changes from AR40.1.0.0_INT variant
* 
* AR40.1.0.0; 0     16.08.2011 OPI2KOR
*   Migration of AR31.9.1.0 to AR40.1.0.0
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
