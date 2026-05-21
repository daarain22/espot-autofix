
/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTFSCDCDC_TYPES_H
#define RBA_IOEXTFSCDCDC_TYPES_H


/*
 ***********************************************************************************************************************
 * Defines/Macros
 ***********************************************************************************************************************
*/
#define RBA_IOEXTFSCDCDC_GETC_NULL          0,NULL_PTR
#define RBA_IOEXTFSCDCDC_SETC_NULL          0,NULL_PTR
#define RBA_IOEXTFSCDCDC_PARAMETERC_NULL    NULL_PTR,0,{RBA_IOEXTFSCDCDC_GETC_NULL},{RBA_IOEXTFSCDCDC_SETC_NULL}
#define RBA_IOEXTFSCDCDC_GET_NULL           0,0,0,NULL_PTR
#define RBA_IOEXTFSCDCDC_SET_NULL           0,0,0
#define RBA_IOEXTFSCDCDC_DIAG_NULL          0,0,0,0,0
#define RBA_IOEXTFSCDCDC_PARAMETER_NULL     {RBA_IOEXTFSCDCDC_GET_NULL},{RBA_IOEXTFSCDCDC_SET_NULL}
#define RBA_IOEXTFSCDCDC_UNITC_NULL         0,0,0,NULL_PTR,NULL_PTR,NULL_PTR
#define RBA_IOEXTFSCDCDC_UNIT_NULL          {RBA_IOEXTFSCDCDC_DIAG_NULL},0


/*
 ***********************************************************************************************************************
 * Type definitions
 ***********************************************************************************************************************
*/

typedef enum
{
    RBA_IOEXTFSCDCDC_STATE_UNINIT = 0,
    RBA_IOEXTFSCDCDC_STATE_INIT,
    RBA_IOEXTFSCDCDC_STATE_RUN
} rba_IoExtFscDcdc_stDriver_ten;

typedef enum
{
    RBA_IOEXTFSCDCDC_MODE_SINGLE = 0,
    RBA_IOEXTFSCDCDC_MODE_MULTI
} rba_IoExtFscDcdc_xGetMode_ten;

// ---------------------------------------------------------------------------------------------------------------------
typedef struct
{
    P2FUNC(void, RBA_IOEXTFSCDCDC_CODE, UserCallback_pfct) (void);                          /* user callback (NULL_PTR)        */
    uint16                                               regVal_u16;            /* init value                         */
} rba_IoExtFscDcdc_Signal_tst;

typedef struct
{
    uint8                                                xChrgCurrMin_u8;       /* current value of CHRGCURRMIN       */
    uint8                                                xChrgCurrMax_u8;       /* current value of CHRGCURRMAX       */
    uint8                                                xAct_u8;               /* current value of ACT               */
} rba_IoExtFscDcdc_InternalBuf_tst;

// ---------------------------------------------------------------------------------------------------------------------


/* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
typedef struct
{
    uint32                                               xError_u32;            /* current error  of transaction      */
    uint16                                               regVal_u16;            /* current value                      */
    uint16                                               xStatus_u16;           /* current status of transaction      */
} rba_IoExtFscDcdc_Init_tst;

typedef struct
{
    uint32                                               xError_u32;            /* current error  of transaction      */
    P2VAR(sint32, TYPEDEF, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_ps32;            /* user result buffer (only for get)  */
    uint16                                               regVal_u16;            /* current value                      */
    uint16                                               xStatus_u16;           /* current status of transaction      */
    uint16                                               xSignal_u16;           /* current signal                     */
} rba_IoExtFscDcdc_Get_tst;

typedef struct
{
    uint32                                               xError_u32;            /* current error  of transaction      */
    uint16                                               regVal_u16;            /* current value                      */
    uint16                                               xStatus_u16;           /* current status of transaction      */
    uint16                                               xSignal_u16;           /* current signal                     */
} rba_IoExtFscDcdc_Set_tst;

typedef struct
{
    uint32                                               xError_u32;            /* current error  of transaction      */
    uint32                                               xStartTimestamp_u32;   /* timestamp when dcdc was activated  */
    uint32                                               xPhyVal_u32;           /* current evaluated value            */
    uint16                                               regVal_u16;            /* current raw value                  */
    uint8                                                xPowerUpActv_u8;       /* power up phase indication          */
} rba_IoExtFscDcdc_Diag_tst;

typedef struct
{
    P2FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE, xInit_pfct) (uint16 idxDcdc_u16, uint16 signal_u16, sint32 xValue_s32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en);
    P2FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE, xGet_pfct)  (uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_cps32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en);
    P2FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE, xSet_pfct)  (uint16 idxDcdc_u16, uint16 signal_u16, sint32 xValue_s32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en);
    P2FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE, xDiag_pfct) (uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDiagInfo_cpu32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en);
} rba_IoExtFscDcdc_xFctPtrTbl_tst;

typedef CONSTP2CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST)        rba_IoExtFscDcdc_xParaFctPtrTbl_tcpcst;
typedef CONSTP2VAR(rba_IoExtFscDcdc_xParaFctPtrTbl_tcpcst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_xFctPtrTblCfg_tcpca;

typedef struct
{
  P2FUNC(void, RBA_IOEXTFSCDCDC_CODE, xCallbackWrapperIni_pfct) (void);                   /* method callback ini                */
  rba_IoExtFscSrv_MethodId_ten               xMethodIdInit_en;
} rba_IoExtFscDcdc_InitMethod_tst;

/*--------------------------------------------------------------------------------------------------------------------*/
/* UNIT specific types                                                                                                */
/*--------------------------------------------------------------------------------------------------------------------*/
typedef struct
{
    P2FUNC(void, RBA_IOEXTFSCDCDC_CODE, xCallbackWrapperGet_pfct)  (void);                  /* method callback get                */
    P2FUNC(void, RBA_IOEXTFSCDCDC_CODE, xCallbackWrapperGetAll_pfct)  (void);               /* method callback getAll             */
    P2FUNC(void, RBA_IOEXTFSCDCDC_CODE, xCallbackWrapperSet_pfct)  (void);                  /* method callback set                */
    P2FUNC(void, RBA_IOEXTFSCDCDC_CODE, xCallbackWrapperDiag_pfct) (void);                  /* method callback diag               */
    rba_IoExtFscSrv_MethodId_ten             xMethodIdGet_en;
    rba_IoExtFscSrv_MethodId_ten             xMethodIdSet_en;
    rba_IoExtFscSrv_MethodId_ten             xDiagMethodId_en;                  /* diagnosis method id                */
    rba_IoExtFscSrv_DiagId_ten               xDiagId_en;                        /* diagnosis id                       */
} rba_IoExtFscDcdc_UnitMethod_tst;

typedef struct
{
    P2CONST(rba_IoExtFscDcdc_Signal_tst, TYPEDEF, RBA_IOEXTFSCDCDC_CONST)     xSignal_pca; /* Signal (variable) data*/
    P2CONST(rba_IoExtFscDcdc_InitMethod_tst, TYPEDEF, RBA_IOEXTFSCDCDC_CONST) xMethodIdInit_pca;
    P2CONST(rba_IoExtFscDcdc_UnitMethod_tst, TYPEDEF, RBA_IOEXTFSCDCDC_CONST) xUnitMethod_pcst;
    P2CONST(uint16, TYPEDEF, RBA_IOEXTFSCDCDC_CONST) xAdrOffs_pca;
    uint16                                   xGain_u16;
    uint16                                   xShunt_u16;
    uint16                                   xPwmTmActCorr_u16;                 /* PWMCHRGTMACT correction value      */
    uint16                                   xPwmTmDeActCorr_u16;               /* PWMCHRGTMDEACT correction value    */
    uint16                                   nrInitMethod_u16;                  /* Number of init methods             */
} rba_IoExtFscDcdc_UnitC_tst;

typedef P2CONST(rba_IoExtFscDcdc_UnitC_tst, TYPEDEF, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_UnitC_tpcst;

typedef struct
{
    rba_IoExtFscDcdc_Diag_tst               xDiag_st;                     /* diag method error                        */
    uint16                                  xCErr_u16;
} rba_IoExtFscDcdc_Unit_tst;

/*--------------------------------------------------------------------------------------------------------------------*/
/* Global postbuild selectable container                                                                              */
/*--------------------------------------------------------------------------------------------------------------------*/
typedef struct
{
    CONSTP2CONST(rba_IoExtFscDcdc_UnitC_tpcst, TYPEDEF, RBA_IOEXTFSCDCDC_CONST)         xUnit_cpcap;                  /* ptr to array of Unit data           */
    /* MR12 RULE 18.5 VIOLATION: Okay here as two levels of indirection can't be avoided due to function pointer table */
    CONSTP2VAR(rba_IoExtFscDcdc_xFctPtrTblCfg_tcpca, TYPEDEF, RBA_IOEXTFSCDCDC_CONST) xPtrTable_cpcap;                /* ptr to array of function pointer    */
    uint16_least                            nrUnits_qu16;                  /* number of Units                     */
} rba_IoExtFscDcdc_Pb_tst;

typedef uint32 rba_IoExtFscDcdc_ConfigType;

/* RBA_IOEXTFSCDCDC_TYPES_H */
#endif

