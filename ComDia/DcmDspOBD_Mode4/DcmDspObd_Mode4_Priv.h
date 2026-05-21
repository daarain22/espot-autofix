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
* $Name______:DcmDspObd_Mode4_Priv$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPOBD_MODE4_PRIV_H
#define _DCMDSPOBD_MODE4_PRIV_H

/**************************************************************************************************/
/* Included  header files                                                                         */
/**************************************************************************************************/


/**
 ***************************************************************************************************
            OBD Service 0x04 (clear or reset all emission related diagnostic information)
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_OBDMODE4_ENABLED != DCM_CFG_OFF)

#define DCM_OBDMODE04_REQ_LEN        0x00u     /* Request Length for OBD MODE 0x04 */

/* Definitions of States of OBD Mode 04 */
typedef enum
{
    DCM_DSP_MODE04_UNINIT,                           /* uninit state */
    DCM_DSP_MODE04_INIT,                             /* Default state */
    DCM_DSP_MODE04_CLEAR                             /* State to Clear all emission related diagnostic information */
}Dcm_DspObdMode04Type_ten;

#endif    /* DCM_CFG_DSP_OBDMODE4_ENABLED */


#endif   /* _DCMDSPOBD_MODE4_PRIV_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 0     17.04.2015 YPR5KOR
*   CSCRM00788967
* 
* AR40.7.0.0; 1     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 0     13.11.2013 GIN9COB
*   CSCRM00588368
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.5.0.0; 0     23.11.2012 GET1COB
*   CSCRM00474652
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
