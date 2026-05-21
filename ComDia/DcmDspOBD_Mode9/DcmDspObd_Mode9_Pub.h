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
* $Name______:DcmDspObd_Mode9_Pub$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPOBD_MODE9_PUB_H
#define _DCMDSPOBD_MODE9_PUB_H

/**
 ***************************************************************************************************
            OBD Mode 09
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_OBDMODE9_ENABLED != DCM_CFG_OFF)

typedef P2FUNC(Std_ReturnType,TYPEDEF,GetInfotypeValueData_pf1)(VAR(Dcm_OpStatusType,AUTOMATIC) OpStatus,P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) DataValueBuffer);
typedef P2FUNC(Std_ReturnType,TYPEDEF,GetInfotypeValueData_pf2)(P2VAR(uint8, AUTOMATIC,DCM_INTERN_DATA) DataValueBuffer);
/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * Dcm_Dsp_Mode9BitMask_t:            Supported INFOTYPE configuration for OBD MODE 09 service\n
 * Member elements:\n
 * uint32 BitMask_u32;                Bit mask for the special INFOTYPEs \n
 * uint8  StartIndex_u8;              Starting index of INFOTYPE array (Dcm_Dsp_VehInfoArray_acs) for this special INFOTYPE\n
 * uint8  NumInfotypes_u8;            Number of Infotypes configured for this special INFOTYPE\n
 *
 */
typedef struct
{
    uint32 BitMask_u32;                /* Bit mask for the special INFOTYPEs */
    uint8  StartIndex_u8;              /* Starting index of INFOTYPE array (Dcm_Dsp_VehInfoArray_acs)
                                                                          for this special INFOTYPE */
    uint8  NumInfotypes_u8;            /* Number of Infotypes configured for this special INFOTYPE */
}Dcm_Dsp_Mode9BitMask_t;

/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * Dcm_Dsp_Mode9_API_Type:Identifies the API type(whether it is DEM api/RTE api/user defined api)\n
 * OBD_MODE9_DEM_FNC: DEM api\n
 * OBD_MODE9_USE_FNC: RTE api\n
 * OBD_MODE9_RTE_FNC: User defined api\n
 */
typedef enum
{
    OBD_MODE9_DEM_FNC,
    OBD_MODE9_USE_FNC,
    OBD_MODE9_RTE_FNC
}Dcm_Dsp_Mode9_API_Type;

/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * Dcm_Dsp_VehInfoData_t:Member elements \n
 * void* const GetInfotypeValueData_pf;            Function to get Infotype data \n
 * uint8  Infodatatype_size_u8;                    Length of the data \n
 * Dcm_Dsp_Mode9_API_Type InfoType_APIType_e;      Flag to determine if the API type Dem/user function/RTE\n
 */
typedef struct
{
    /* Function to get Infotype data */
	void* const GetInfotypeValueData_pf;
    uint8  Infodatatype_size_u8;                                /* Length of the data */
    Dcm_Dsp_Mode9_API_Type InfoType_APIType_e;     /* Flag to determine if the API type Dem/user function/RTE*/
}Dcm_Dsp_VehInfoData_t;


/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * Dcm_Dsp_VehInfo_t:INFOTYPE Configuration for OBD MODE 09 service\n
 * uint8 Infotype_u8;                 Infotype number \n
 * uint8 NumOfInfoData_u8;            Number of Veh Info data for the Veh Info\n
 * uint16 InfoDatatypeIndex_u16;     Index to VehInfo data array\n
 */
typedef struct
{
    /* Pointer to structure containing details of Infotype */
    uint8 Infotype_u8;               /* Infotype number */
    uint8 NumOfInfoData_u8;          /* Number of Veh Info data for the Veh Info */
    uint16 InfoDatatypeIndex_u16;    /* Index to VehInfo data array */
    boolean Is_NODI_Enabled_b ; /*responsible to fill NOfdataitems*/


}Dcm_Dsp_VehInfo_t;
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * Bitmask array for OBDmode9
 */
extern CONST(Dcm_Dsp_Mode9BitMask_t,DCM_CONST) Dcm_Dsp_Mode9Bitmask_acs[8];
/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * VehicleInfo array for OBDmode9
 */
extern CONST(Dcm_Dsp_VehInfo_t,		DCM_CONST) Dcm_Dsp_VehInfoArray_acs[DCM_CFG_DSP_NUMINFOTYPESUPP];
/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * VehicleInfoData array for OBDmode9
 */
extern CONST(Dcm_Dsp_VehInfoData_t,	DCM_CONST) Dcm_Dsp_VehInfoData_acs[DCM_CFG_DSP_NUMOFINFOTYPEDATA];
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif  /* End of DCM_CFG_DSP_OBDMODE9_ENABLED */



#endif /* _DCMDSPOBD_MODE9_PUB_H  */
/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     13.02.2015 GET1COB
*   CSCRM00754064
* 
* AR40.7.0.0; 2     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.5.0.0; 1     30.11.2012 MER3KOR
*   CSCRM00440345
* 
* AR40.5.0.0; 0     29.11.2012 MER3KOR
*   AR40.5.0.0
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
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
