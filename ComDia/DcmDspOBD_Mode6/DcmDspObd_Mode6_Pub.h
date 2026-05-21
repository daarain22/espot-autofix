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
* $Name______:DcmDspObd_Mode6_Pub$
* $Variant___:AR40.7.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPOBD_MODE6_PUB_H
#define _DCMDSPOBD_MODE6_PUB_H


#ifndef DCM_DTRSTATUS_VISIBLE
#define DCM_DTRSTATUS_VISIBLE     0
#endif
#ifndef DCM_DTRSTATUS_INVISIBLE
#define DCM_DTRSTATUS_INVISIBLE   1
#endif
/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * Function pointer for the  function GetDTRvalue with OpStatus
 */
typedef P2FUNC(Std_ReturnType,TYPEDEF,GetDTRvalue_pf1)(VAR(Dcm_OpStatusType,AUTOMATIC) OpStatus,
													   P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) Testval,
													   P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) Minlimit,
													   P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) Maxlimit,
													   P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA)Status
																);
/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * Function pointer for the  function GetDTRvalue without OpStatus
 */
typedef P2FUNC(Std_ReturnType,TYPEDEF,GetDTRvalue_pf2)(
														P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) Testval,
														P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) Minlimit,
														P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) Maxlimit,
														P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA)Status
													   );

#if(DCM_CFG_DSP_OBDMODE6_ENABLED != DCM_CFG_OFF)
/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * Dcm_Dsp_Mode6BitMask_Type:Structure contains,\n
 * uint32 BitMask_u32;        Bit mask for the special OBDMID\n
 * uint8  StartIndex_u8;     Starting index of OBDMID array for this special OBDMID\n
 * uint8  NumMids_u8;       Number of OBDMIDs configured for this special OBDMID \n
 */
/* Bitmask array */
typedef struct
{
    uint32 BitMask_u32;       /* Bit mask for the special OBDMID */
    uint8  StartIndex_u8;     /* Starting index of OBDMID array for this special OBDMID */
    uint8  NumMids_u8;        /* Number of OBDMIDs configured for this special OBDMID */
}Dcm_Dsp_Mode6BitMask_Type;

/* OBDMID array */
/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * Dcm_Dsp_ObdMidArray_Type:Structure contains,
 * uint16 Tid_ArrayIndex_u16;  Index to the data source in TID array \n
 * uint8 Mid_Id_u8;            Identifier of the OBDMID \n
 * uint8 Num_Tids_u8;          Number of data source (TIDs) exists for this OBDMID
 */
typedef struct
{
    uint16 Tid_ArrayIndex_u16; /* Index to the data source in TID array */
    uint8 Mid_Id_u8;           /* Identifier of the OBDMID */
    uint8 Num_Tids_u8;         /* Number of data source (TIDs) exists for this OBDMID */
}Dcm_Dsp_ObdMidArray_Type;

/* TID array */
/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * Dcm_Dsp_TidArray_Type:Structure contains,
 * void* const GetDTRvalue_pf;       Function to get TID data\n
 * uint8 UnitScale_u8;               Unit and scaling value\n
 * uint8 Tid_Id_u8;                  Tid Identifier\n
 * boolean Is_UsePort_Enabled_b   ;  Is use port enabled or not \n
 */

typedef struct
{
	void* const GetDTRvalue_pf;      /* Function to get TID data */
    uint8 UnitScale_u8;              /* Unit and scaling value */
    uint8 Tid_Id_u8;                 /* Tid Identifier */
    boolean Is_UsePort_Enabled_b   ; /* Is use port enabled or not */
}Dcm_Dsp_TidArray_Type;

/***************************************************************************************************/
/*                      Externs                                                                    */
/***************************************************************************************************/
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * Bitmask array for OBD mode6
 * */
extern CONST(Dcm_Dsp_Mode6BitMask_Type, DCM_CONST) Dcm_Dsp_Mode6Bitmask_acs[8];
/**
 * @ingroup DCMDSP_OBD
 * OBDMID array  for OBD mode6
 * */
extern CONST(Dcm_Dsp_ObdMidArray_Type, DCM_CONST) Dcm_Dsp_ObdMidArray_acs[DCM_CFG_DSP_OBDMIDARRAYSIZE];
/**
 * @ingroup DCMDSP_OBD_EXTENDED
 * TID array  for OBD mode6
 * */
extern CONST(Dcm_Dsp_TidArray_Type, DCM_CONST) Dcm_Dsp_TidArray_acs[];

#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#endif /* For switch DCM_CFG_DSP_OBDMODE6_ENABLED*/
#include "Dcm_Cfg_MemMap.h"
#endif /* For end of file */
/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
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
* AR40.1.0.0; 0     16.08.2011 OPI2KOR
*   Migration of AR31.9.1.0 to AR40.1.0.0
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
