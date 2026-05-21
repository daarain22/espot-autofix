/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Deliveries\DGS_MDG1$
* $Class_____:C$
* $Name______:Swc_NvM_User$
* $Variant___:13.09.00_COMMON$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/


#include <Std_Types.h>
#include "Rte_UserCfg.h"

extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_DISTURBANCE_MEMORY_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_DISTURBANCE_MEMORY_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVT_STATUSBYTE_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVT_STATUSBYTE_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_DEM_GENERIC_NV_DATA_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_DEM_GENERIC_NV_DATA_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_0_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_0_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_1_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_1_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_2_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_2_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_3_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_3_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_4_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_4_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_5_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_5_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_6_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_6_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_7_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_7_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_8_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_8_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_9_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_9_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_10_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_10_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_11_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_11_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_12_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_12_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_13_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_13_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_14_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_14_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_15_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_15_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_16_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_16_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_17_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_17_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_18_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_18_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_19_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_19_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_20_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_20_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_21_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_21_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_22_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_22_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_23_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_23_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_24_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_24_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_25_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_25_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_26_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_26_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_27_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_27_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_28_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_28_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_29_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);
extern FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_29_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr);

/*Function Prototypes*/
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_DISTURBANCE_MEMORY_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_DISTURBANCE_MEMORY_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVT_STATUSBYTE_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVT_STATUSBYTE_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_DEM_GENERIC_NV_DATA_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_DEM_GENERIC_NV_DATA_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_0_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_0_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_1_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_1_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_2_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_2_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_3_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_3_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_4_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_4_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_5_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_5_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_6_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_6_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_7_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_7_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_8_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_8_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_9_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_9_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_10_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_10_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_11_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_11_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_12_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_12_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_13_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_13_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_14_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_14_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_15_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_15_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_16_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_16_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_17_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_17_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_18_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_18_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_19_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_19_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_20_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_20_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_21_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_21_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_22_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_22_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_23_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_23_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_24_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_24_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_25_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_25_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_26_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_26_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_27_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_27_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_28_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_28_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_29_MirrorRead(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
FUNC(Std_ReturnType, NvM_Client_SWCD_CODE) NvM_User_NVM_ID_EVMEM_LOC_29_MirrorWrite(CONSTP2VAR(void, AUTOMATIC, RTE_APPL_DATA) SrcPtr){ (void)(SrcPtr); return E_OK; };
