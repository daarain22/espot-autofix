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
* $Namespace_:\Misc\DiagAdapt$
* $Class_____:H$
* $Name______:diagadapt_pub$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DIAGADAPT_PUB_H
#define _DIAGADAPT_PUB_H

#include "diagadapt_auto_conf.h"
/**
 ***************************************************************************************************
 * \moduledescription
 *      Public header for diagadapt module : Diagnostic Adapter
 *
 * \scope              [API]
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


/*
 **************************************************************************************************
 *    Defines
 **************************************************************************************************
 */

/*
 * MEDC17 services use the functions DiagCom_*. ADAPTER provides the substitute functions DiagAdapt_*
 * Using the following defines DiagCom_* functions in service will be substituted by DiagAdapt_ functions
 */
#define DiagCom_GetDiaMode  DiagAdapt_GetDiaMode
#define DiagCom_GetSecLevel DiagAdapt_GetSecLevel
#define DiagCom_GetMediumId() DiagAdapt_Medium_u8
#define DiagCom_GetEcuPhysAddr() (DIAGADAPT_ECU_PHYSICAL_ADDRESS)
#define DiagCom_Medium_pcs  DiagAdapt_Medium_pcs


/* Macro "DiagCom_GetPerm" might be defined in Uacc adapter part of DCM */
#ifndef DiagCom_GetPerm
#define DiagCom_GetPerm     DiagAdapt_GetPerm
#endif

/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */
/*
 * Service Types defined by ADAPTER
 * The individual type description are as follows:
 * TYPE_1 : These services are selected from MEDC17 services and the decision is taken at the configuration time.
 * It is not possible to take a decision at runtime based on the subfunc-tion/identifier etc.
 *
 * TYPE_2 : These services are selected from DCM-DSP services and the decision is taken at the configuration time.
 * It is not possible to take a decision at runtime based on the subfunc-tion/identifier etc. These services should
 * be directly configured in DslDsd table as there is no need for these services to go through ADAPTER layer.
 * This type is not supported in ADAPTER.
 *
 * TYPE_3 : These services are selected from either MEDC17 or DCM-DSP based on the subfunction parameter ,
 * which is present immediately after SID. The decision is taken at run time.
 *
 * TYPE_4 : These services are selected form either MEDC17 or DCM-DSP based on the two byte identifier and the
 * identifier is present immediately after SID. The decision is taken at run time.
 *
 * TYPE_5 : These services can be selected from either MEDC17 or DCM-DSP based on the two byte identifier and the
 * identifier is present after a subfunction parameter ie one byte after SID.The decision is taken at run time.
 *
 * TYPE_6 : These services should be selected from DCM-DSP services as it is not possible to select it from MEDC17
 * application because these services have dependencies to lower layer. These services are not supported in ADAPTER.
 * These services have to be configured in DslDsd table. Ex : DSC, Security Access, Link Control.
 */
typedef enum
{
    TYPE_1,
    TYPE_2,
    TYPE_3,
    TYPE_4,
    TYPE_5,
    TYPE_6
}
DiagAdapt_ServiceType_t;

/* Define function pointer type for MEDC17 service interpreter */
typedef void (*DiagAdapt_Medc17Interpreter) (const void *Config_pv, DiagCom_Msg_t *Msg_ps);

/********************** CONFIGURATION STRUCTURE DEFINITIONS START **************************************/
typedef const struct
{
    /*
     * This is a function pointer to MEDC17 service interpreter.
     * This will be initialized with MEDC17  service interpreter.
     */
    DiagAdapt_Medc17Interpreter  MEDC17ServiceHandler_pf;
    /*
     * Pointer to MEDC17 service configuration structure.This pointer should be passed to MEDC17 service interpreter
     * while calling the service.
     */
    const void * Config_pv;

    /* SID of the service*/
    uint8   SID_u8;
}
DiagAdapt_SrvTable_t;

/*
 * Protocol Configuration structure in ADAPTER.
 * For each protocol configured in DCM , Rx & Tx buffers can be same or different.This information is needed
 * in ADAPTER while converting the DCM-DSP interface to MEDC17 interface.
 */
typedef const struct
{
    /* Protocol ID. Protocol ID will be configured in DCM. */
    Dcm_ProtocolType  ProtocolID_u8;
    /*
     * TRUE : In DCM, same Rx & Tx buffer is configured for the protocol
     * FALSE : In DCM, different Rx & Tx buffer is configured for the protocol
     */
    bool  RxTxBuffer_b;
}
DiagAdapt_ProtocolBuffer_Config_t;

/* Main configuration structure for ADAPTER
 * This structure contains pointers to other structures.
 */
typedef struct
{
    /* Pointer to ADAPTER service table */
    DiagAdapt_SrvTable_t *ServiceTable_pcs;
    /* Pointer to Session Lookup Table */
    const uint8   *SessionLookupTable_pca;
    /* Pointer to Security Lookup Table */
    const uint8   *SecurityLookupTable_pca;
    /* Pointer to Protocol Configuration structure */
    DiagAdapt_ProtocolBuffer_Config_t   *ProtocolBuffer_Config_pcs;
    /* Size of Session Lookup Table */
    uint8 SessionTableSize_u8;
    /* Size of Security Lookup Table */
    uint8 SecurityTableSize_u8;
    /*Size of Protocol Configuration structure */
    uint8 ProtocolTableSize_u8;
}
DiagAdapt_Config_t;

/********************** CONFIGURATION STRUCTURE DEFINITIONS END **************************************/

/*
 ***************************************************************************************************
 * Extern variable declarations
 ***************************************************************************************************
 */
extern const DataLinkVirtualTable*  DiagAdapt_Medium_pcs;

extern uint8   DiagAdapt_Medium_u8;

extern DiagAdapt_Config_t DiagAdapt_Config_cs;

/*
 ***************************************************************************************************
 * Extern function declarations
 ***************************************************************************************************
 */
extern uint8 DiagAdapt_GetDiaMode(void);

extern uint8  DiagAdapt_GetSecLevel(void);

extern bool DiagAdapt_GetPerm(bit32 dProtection_b32);

extern void DiagAdapt_StartProtocol(Dcm_ProtocolType ProtocolID);

extern void DiagAdapt_StopProtocol(Dcm_ProtocolType ProtocolID);

extern void DiagAdapt_Co_Proc(void);

extern void DiagAdapt_Co_Proc_Ini(void);

extern void DiagAdapt_Confirmation(Dcm_IdContextType idContext, PduIdType dcmRxPduId,
                Dcm_ConfirmationStatusType status);

extern void DiagAdapt_ConfirmationRespPend(Dcm_ConfirmationStatusType status);

extern void DiagAdapt_Confirmation_GeneralReject(Dcm_IdContextType idContext);

extern uint8  DiagAdapt_GetMediumId(void);

/**************************************************************************************************/
/*!!!!!!!!!!!!!!!!! DO   N O T   E D I T   T H E   F O L L O W I N G   P A R T   !!!!!!!!!!!!!!!!!*/
/**************************************************************************************************/

/* Enumerators for diagnostic modes: */
/* ================================= */

/* Generate enumerator with bitpositions of diagnostic modes: */
#undef  DGM
/* MISRA RULE 96 VIOLATION:   can not put brace  */
#define DGM(mode) DIAGCOM_BP_##mode##_E,
enum{
_DIAGCOM_DUMMY_DGM_E = DIAGCOM_INI_MODE_DU8-1,
DIAGCOM_DIAMODES
DIAGCOM_NUM_DIAMODES_E};

/* Generate enumerator with bitmasks of diagnostic modes: */
#undef  DGM
/* MISRA RULE 96 VIOLATION:   can not put brace  */
#define DGM(mode) DIAGCOM_##mode##_DB32 = (1<<DIAGCOM_BP_##mode##_E),
enum{
DIAGCOM_DIAMODES
DIAGCOM_ALL_DEF_DIAMODES_DB32 = (1<<DIAGCOM_NUM_DIAMODES_E)-1};
#undef  DGM
#undef  DIAGCOM_DIAMODES

/* Macro for getting bitposition: */
#define DGM(mode)       DIAGCOM_BP_##mode##_E

/* Macro for getting bitmask: */
#define DGM_BM(mode)    (bit32)DIAGCOM_##mode##_DB32


/*
 ***************************************************************************************************
 *    External Data
 ***************************************************************************************************
 */


/*
 **************************************************************************************************
 * Function prototypes
 **************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */




/* Macro for configuring diagnostic modes: */
#define NOT_IN_DIAMODES(list)       (0xFFFFFFFFUL&~(list))



/**********        **************       ***************/



/* ADAPTER : Disable system constants */
#ifndef DIAGCOM_RESPONEVT_SY
	#define DIAGCOM_RESPONEVT_SY    DIAGCOM_ROE_DISABLED
#endif
#ifndef DIAGCOM_RDPI_SY
	#define DIAGCOM_RDPI_SY         DIAGCOM_RDPI_DISABLED
#endif
#ifndef DIAGCOM_RINGBUF_SY
	#define DIAGCOM_RINGBUF_SY      DIAGCOM_RINGBUFF_DISABLED
#endif

/*
 * CARB 9 service uses the function Diag_Status_getAddrMode() to read the current Address Mode.
 * It compares the current address mode with ADRM(CARB)
 * Refer file i15031_appl_conf.c  Function : Carb9_getAddrMode.
 * But both of these are not supported in ADAPTER.
 * Hence they are defined to be equal to default values and exported.
 */
#define Diag_Status_getAddrMode()   1L
#define ADRM(CARB)  0L

#endif    /* _DIAGADAPT_PUB_H */
