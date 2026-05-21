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
* $Name______:DcmDspObd_Mode1_Priv$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPOBD_MODE1_PRIV_H
#define _DCMDSPOBD_MODE1_PRIV_H

/**************************************************************************************************/
/* Included  header files                                                                         */
/**************************************************************************************************/

/**
 ***************************************************************************************************
            OBD Service 0x01 ( request current powertrain diagnostic information )
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_OBDMODE1_ENABLED != DCM_CFG_OFF)

#define DCM_OBDMODE01_REQ_LEN_MIN   0x00u     /* Minimum Request Length for OBD MODE 0x01 */
#define DCM_OBDMODE01_REQ_LEN_MAX   0x07u     /* Maximum Request Length for OBD MODE 0x01 is 6bytes */
#define DCM_OBDMODE01_SUPPPID       0x20u    /* Supported PIDS are multiples of 0x20*/
#define DCM_SUPPORT_INFO_BITMASK    0x80u     /* To calculate the support information byte */

#endif    /* DCM_CFG_DSP_OBDMODE1_ENABLED */

#endif   /* _DCMDSPOBD_MODE1_PRIV_H */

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
