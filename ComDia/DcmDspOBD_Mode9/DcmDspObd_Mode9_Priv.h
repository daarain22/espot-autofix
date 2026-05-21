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
* $Name______:DcmDspObd_Mode9_Priv$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPOBD_MODE9_PRIV_H
#define _DCMDSPOBD_MODE9_PRIV_H


/**
 ***************************************************************************************************
            OBD service 0x09
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_OBDMODE9_ENABLED != DCM_CFG_OFF)

#define DCM_OBDMODE09_REQ_LEN_MIN   0x00u     /* Minimum Request Length for OBD MODE 0x09              */
#define DCM_OBDMODE09_REQ_LEN       0x01u     /* Request Length for INFOTYPEs which report data values */
#define DCM_OBDMODE09_REQ_LEN_MAX   0x07u     /* Maximum Request Length for OBD MODE 0x09 is 6 bytes   */
#define DCM_OBDMODE09_SUPPINFOTYPE  0x20u     /* supported INFOTYPES are multiples of 0x20             */


/* Definitions of States in the service */
typedef enum
{
    DCM_DSP_MODE09_UNINIT,                 /* Uninit state */
    DCM_DSP_MODE09_INIT,                   /* Default state */
    DCM_DSP_MODE09_RUNNING                 /* State to process non-supported Infotypes  */
}Dcm_DspMode09Type_ten;

#endif


#endif   /* _DCMDSPOBD_MODE9_PRIV_H */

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
