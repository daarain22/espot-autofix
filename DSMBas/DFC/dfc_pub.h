/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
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


#ifndef _DFC_PUB_H
#define _DFC_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - fault check status array definition
 *              Definition of public interfaces
 *
 *
 * \scope           API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* Defines for the arguments of DFC interface */
/* Fault levels */
#define   DSM_FAULT_PERCENT_00            0u
#define   DSM_FAULT_PERCENT_25            4u
#define   DSM_FAULT_PERCENT_50            8u
#define   DSM_FAULT_PERCENT_100           15u

/* Debounce levels */
#define   DSM_DEBOUNCE_PERCENT_00         0u
#define   DSM_DEBOUNCE_PERCENT_25         4u
#define   DSM_DEBOUNCE_PERCENT_50         8u
#define   DSM_DEBOUNCE_PERCENT_75         12u
#define   DSM_DEBOUNCE_PERCENT_100        15u


/* Tested State */
#define DSM_TST_NOT_READY                 0u
#define DSM_TST_READY                     1u


/* Bit positions and field lengths (if more than one bit) within the status words */
/* fault status and masks*/
/* Fault status: */


/* Bit fields */
/* Bit position */
#define DSM_ST_CHECK_ST_FAULT_POS     0u
/* number of bits */
#define DSM_ST_CHECK_ST_FAULT_LEN     4u
/* access mask */
#define DSM_ST_CHECK_ST_FAULT_MSK     \
        ((uint)((((uint32)(1uL << (DSM_ST_CHECK_ST_FAULT_LEN)))-1u) << (DSM_ST_CHECK_ST_FAULT_POS)))
                
/* maximum value */
#define DSM_ST_CHECK_ST_FAULT_MAX     15u



/* Debounce status: */
/* Bit position */
#define DSM_ST_CHECK_ST_DEB_POS       8u
/* number of bits */
#define DSM_ST_CHECK_ST_DEB_LEN       4u
/* access mask */
#define DSM_ST_CHECK_ST_DEB_MSK     \
        ((uint)((((uint32)(1uL << (DSM_ST_CHECK_ST_DEB_LEN)))-1u) << (DSM_ST_CHECK_ST_DEB_POS)))
/* maximum value */
#define DSM_ST_CHECK_ST_DEB_MAX       15u



/* single Bits */

/* Last debounced digital fault state */
#define DSM_ST_CHECK_ST_LDF_POS       4u
#define DSM_ST_CHECK_ST_LDF_MSK     \
        ((uint)(1uL << (DSM_ST_CHECK_ST_LDF_POS)))

/* Test status since power fail (old) */
#define DSM_ST_CHECK_ST_TPF_POS       5u
#define DSM_ST_CHECK_ST_TPF_MSK     \
        ((uint)(1uL << (DSM_ST_CHECK_ST_TPF_POS)))

/* Test status since clear (new) */
#define DSM_ST_CHECK_ST_TSC_POS       5u
#define DSM_ST_CHECK_ST_TSC_MSK     \
       ((uint)(1uL << (DSM_ST_CHECK_ST_TSC_POS)))

/* Memory status */
#define DSM_ST_CHECK_ST_MEM_POS       6u
#define DSM_ST_CHECK_ST_MEM_MSK     \
        ((uint)(1uL << (DSM_ST_CHECK_ST_MEM_POS)))

/* Run status (active/passive) */
#define DSM_ST_CHECK_ST_RUN_POS       7u
#define DSM_ST_CHECK_ST_RUN_MSK     \
        ((uint)(1uL << (DSM_ST_CHECK_ST_RUN_POS)))

/* Fault since clear status */
#define DSM_ST_CHECK_ST_FSC_POS       12u
#define DSM_ST_CHECK_ST_FSC_MSK     \
        ((uint)(1uL << (DSM_ST_CHECK_ST_FSC_POS)))

/* Test status */
#define DSM_ST_CHECK_ST_TST_POS       13u
#define DSM_ST_CHECK_ST_TST_MSK     \
        ((uint)(1uL << (DSM_ST_CHECK_ST_TST_POS)))

/* test finalized for this driving cycle (not further test possible) */
#define DSM_ST_CHECK_ST_FINAL_POS     15u
#define DSM_ST_CHECK_ST_FINAL_MSK     \
        ((uint)(1uL << (DSM_ST_CHECK_ST_FINAL_POS)))



/*
 ***************************************************************************************************
 * Defines for DFC disable state (used by DSM_GetDFCDisblSt() )
 ***************************************************************************************************
 */

#define DSM_ST_DFC_DYN_DISBL_POS        0u
#define DSM_ST_DFC_DYN_DISBL_MSK        \
        ((uint)(1uL << (DSM_ST_DFC_DYN_DISBL_POS)))

#define DSM_ST_DFC_STAT_DISBL_POS       1u
#define DSM_ST_DFC_STAT_DISBL_MSK       \
        ((uint)(1uL << (DSM_ST_DFC_STAT_DISBL_POS)))

#define DSM_ST_DFC_FLTCLS_DISBL_POS     2u
#define DSM_ST_DFC_FLTCLS_DISBL_MSK     \
        ((uint)(1uL << (DSM_ST_DFC_FLTCLS_DISBL_POS)))

/* Get macros */
/**************************************************************************************************/
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_GetSFCErr(stCheck)  ((uint)SrvB_GetBitField( (stCheck), DSM_ST_CHECK_ST_FAULT_POS, DSM_ST_CHECK_ST_FAULT_LEN))


/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_GetSFCDeb(stCheck)  ((uint)SrvB_GetBitField( (stCheck), DSM_ST_CHECK_ST_DEB_POS, DSM_ST_CHECK_ST_DEB_LEN))

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_GetSFCErD(stCheck)  ((uint)SrvB_GetBitU16_B((stCheck), DSM_ST_CHECK_ST_LDF_POS))
                                  
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_GetSFCZyf(stCheck)  ((uint)SrvB_GetBitU16_B((stCheck), DSM_ST_CHECK_ST_TST_POS))

/* provide Test since clear also with new name to enable migration to new name */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_GetSFCTst(stCheck)  (DSM_GetSFCZyf(stCheck))

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_GetSFCZpf(stCheck)  ((uint)SrvB_GetBitU16_B( (stCheck), DSM_ST_CHECK_ST_TPF_POS))

/* provide Test since clear also with new name to enable migration to new name */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_GetSFCTSC(stCheck)  (DSM_GetSFCZpf(stCheck))

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_GetSFCMem(stCheck)  ((uint)SrvB_GetBitU16_B( (stCheck), DSM_ST_CHECK_ST_MEM_POS))

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_GetSFCRun(stCheck)  ((uint)SrvB_GetBitU16_B( (stCheck), DSM_ST_CHECK_ST_RUN_POS))

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_GetSFCFSC(stCheck)  ((uint)SrvB_GetBitU16_B( (stCheck), DSM_ST_CHECK_ST_FSC_POS))

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_GetSFCFinal(stCheck)    ((uint)SrvB_GetBitU16_B( (stCheck), DSM_ST_CHECK_ST_FINAL_POS))


/*
 ******************************************
 * Macro to convert from DFCType to DFC.id
 ******************************************
*/
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_DFCTypeToIdx(Cname)     ((uint)((Cname).id))



/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/**
 DFC = Diagnostic fault check reference type.
 Integer packed into structure to enable parameter checking */
/********************************/
/* MISRA RULE 111 VIOLATION: bit field of uint16 required to spare resources */
typedef struct
{
    uint id      : 12;  /* reference number  */
    uint debmode : 4;   /* assigned predebouncing mode */
} DSM_DFCType;

/**
 SFC = Status Fault Check.
 container for the status bits of fault checks and signal Qualities
 This is a simple scalar type because access shall happen with Masks
 instead of bit fields                                                */
/*******************************/
typedef uint16  DSM_SFCType;


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START

/* Message containing the number of DFCs Tested. This message is externally visible */
extern uint16 DFC_ctTstd;

__PRAGMA_USE__dsm__1_5ms__RAM__x16__END


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_RepCheck
    (
        DSM_DFCType CName,
        uint        stResult,
        uint        stTst,
        uint        stDeb,
        uint        stAttrib
    );
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
DSM_DFCType DSM_DFCArray( DSM_DFCType CName
                         ,uint  idx
                        );
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


__PRAGMA_USE__CODE__dsm__NormalSpeed__START
DSM_SFCType  DSM_GetCheckStatus( DSM_DFCType    CName        /* Reference to check                */
                               );
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_GetDFCNumber(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_SetDFCFinal(DSM_DFCType CName  /* Reference to check */ );
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/* similar conditions interface */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool DSM_DfcGetFcmFrzExists(DSM_DFCType CName);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 DSM_DfcGetFcmEngineSpeedP0C(DSM_DFCType CName);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_DfcGetFcmLoadCondP04(DSM_DFCType CName);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_DfcGetFcmCoolTempP05(DSM_DFCType CName);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_DfcGetFcmFuelSysUsgP9F(DSM_DFCType CName, uint8* valBuf);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 DSM_GetCurrEngineSpeedP0C(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetCurrLoadCondP04(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetCurrCoolTempP05(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_GetFuelSysPerUsgP9F(uint8 valBuf[]);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 DSM_GetThresEngineSpeedP0C(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetThresLoadCondP04(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetThresCoolTempP05(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_DfcGetFcmFuelSystemStatusP03A(DSM_DFCType CName);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_DfcGetFcmFuelSystemStatusP03B(DSM_DFCType CName);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetCurrFuelSystemStatusP03A(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetCurrFuelSystemStatusP03B(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetMaskFuelSystemStatusP03A(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetMaskFuelSystemStatusP03B(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_GetThresFuelSysUsgP9F(uint8 fThres[]);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_GetDFCCtlMsk(uint numCheck);           /* reference number for DFC (fault check number)  */
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_GetDFCDisblMsk(uint numCheck);         /* reference number for DFC (fault check number)  */
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint32 DSM_GetDFCDisblMsk2(uint numCheck);         /* reference number for DFC (fault check number)  */
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_GetDFCDisblSt(uint idxDFC);            /* Get disable state of a DFC  */
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool DFC_GetInitState(uint numCheck);            /* Check whether DFC is currently in reinitialization */
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


#endif
