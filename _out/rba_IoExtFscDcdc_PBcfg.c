/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 ***************************************************************************************************
 </RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscDcdc.h"
#include "rba_IoExtFscDcdc_Prv.h"



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#ifdef RBA_IOEXTFSCDCDC_ACTIVE

#define  RBA_IOEXTFSCDCDC_START_SEC_CONFIG_DATA_POSTBUILD_32
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Configuration set identifiers                                                                                      */
/* ------------------------------------------------------------------------------------------------------------------ */
CONST(rba_IoExtFscDcdc_ConfigType, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_ConfigSet_4Cyl = 0;

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CONFIG_DATA_POSTBUILD_32
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Postbuild configuration sets                                                                                       */
/* ------------------------------------------------------------------------------------------------------------------ */
CONST(rba_IoExtFscDcdc_Pb_tst, RBA_IOEXTFSCDCDC_CONST)  rba_IoExtFscDcdc_Pb_cast[RBA_IOEXTFSCDCDC_NUM_PB]=
{
    { /* [0] rba_IoExtFscDcdc_ConfigSet_4Cyl */
        &rba_IoExtFscDcdc_C0_Unit_capst[0],                           /* ptr to unit data */
        &rba_IoExtFscDcdc_LC0_xFctPtrTblCfg_cacpa[0],                 /* ptr to function pointer table */
        RBA_IOEXTFSCDCDC_C0_NUM_UNIT                                  /* number of units */
    }
};


/* ------------------------------------------------------------------------------------------------------------------ */
/* Signal information unit/device                                                                                     */
/* ------------------------------------------------------------------------------------------------------------------ */
/* ------------------------------------------------------------------------------------------------------------------ */
/* Signals                                                                                                            */
/* ------------------------------------------------------------------------------------------------------------------ */
/* Logical unit 0 used for C0_D0 */
CONST(rba_IoExtFscDcdc_Signal_tst, RBA_IOEXTFSCDCDC_CONST)  rba_IoExtFscDcdc_LD0_Signal_cast[RBA_IOEXTFSCDCDC_LD0_NUM_SIGNAL]=
{
    { /* PWMCHRGTMACT - variable */
        NULL_PTR,                                                     /* UserCallback_pfct */
        12                                                            /* (2000) regVal_u16 */
    },
    { /* PWMCHRGTMDEACT - variable */
        NULL_PTR,                                                     /* UserCallback_pfct */
        51                                                            /* (8500) regVal_u16 */
    },
    { /* SETPNTVOLT - variable */
        NULL_PTR,                                                     /* UserCallback_pfct */
        208                                                           /* (65000) regVal_u16 */
    },
    { /* ACT - variable */
        NULL_PTR,                                                     /* UserCallback_pfct */
        0                                                             /* (1) regVal_u16 */
    },
    { /* CHRGCURR - variable */
        NULL_PTR,                                                     /* UserCallback_pfct */
        52518                                                         /* (14000/930) regVal_u16 */
    },
    { /* CHRGCURRMIN - variable */
        NULL_PTR,                                                     /* UserCallback_pfct */
        38                                                            /* (930) regVal_u16 */
    },
    { /* DIAG - variable */
        NULL_PTR,                                                     /* UserCallback_pfct */
        0                                                             /* (0) regVal_u16 */
    },
    { /* CHRGCURRMAX - variable */
        NULL_PTR,                                                     /* UserCallback_pfct */
        205                                                           /* (14000) regVal_u16 */
    },
    { /* SLEWRLSON - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        1                                                             /* (300000) regVal_u16 */
    },
    { /* SOFTSLEWRLSOFF - Not used in this unit */
        NULL_PTR,                                                     /* UserCallback_pfct */
        0                                                             /* (0) regVal_u16 */
    },
    { /* PWRUPTIMEMAX - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        500                                                           /* (500000000) regVal_u16 */
    },
    { /* SLEWRLSOFF - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        0                                                             /* (1500000) regVal_u16 */
    },
    { /* SWITCHDELAY - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        48                                                            /* (8000) regVal_u16 */
    },
    { /* BMFTYPE - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        1                                                             /* (1) regVal_u16 */
    },
    { /* DRVENCTRL - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        1                                                             /* (1) regVal_u16 */
    },
    { /* BSTCURMAX2 - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        5                                                             /* (26560) regVal_u16 */
    },
    { /* SETPNTVOLTMAX - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        208                                                           /* (65000) regVal_u16 */
    },
    { /* BSTCURMAX1 - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        5                                                             /* (26560) regVal_u16 */
    },
    { /* DIAGBSTVOLT - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        64                                                            /* (20000) regVal_u16 */
    },
    { /* BMFTIM - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        299                                                           /* (50000) regVal_u16 */
    },
    { /* SOFTSLEWRLSON - Not used in this unit */
        NULL_PTR,                                                     /* UserCallback_pfct */
        0                                                             /* (0) regVal_u16 */
    },
    { /* ASYNCMODE - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        0                                                             /* (0) regVal_u16 */
    },
    { /* PWMACT - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        0                                                             /* (0) regVal_u16 */
    },
    { /* ASYNCVDSDIAGTIMEOUT - Not used in this unit */
        NULL_PTR,                                                     /* UserCallback_pfct */
        0                                                             /* (0) regVal_u16 */
    },
    { /* ASYNCVDSTIMEOUT - constant */
        NULL_PTR,                                                     /* UserCallback_pfct */
        119                                                           /* (20000) regVal_u16 */
    },
    { /* SOFTSLEWDELAY - Not used in this unit */
        NULL_PTR,                                                     /* UserCallback_pfct */
        0                                                             /* (0) regVal_u16 */
    },
    { /* CHRGCURRMAX_TOLR - config */
        NULL_PTR,                                                     /* UserCallback_pfct */
        77                                                            /* (1) regVal_u16 */
    },
    { /* SETPNTVOLT_TOLR - config */
        NULL_PTR,                                                     /* UserCallback_pfct */
        313                                                           /* (1) regVal_u16 */
    },
    { /* CHRGCURRMIN_TOLR - config */
        NULL_PTR,                                                     /* UserCallback_pfct */
        77                                                            /* (1) regVal_u16 */
    }
};


/* ------------------------------------------------------------------------------------------------------------------ */
/* Units (assignment to configuration sets)                                                                           */
/* ------------------------------------------------------------------------------------------------------------------ */
CONSTP2CONST(rba_IoExtFscDcdc_UnitC_tst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_C0_Unit_capst[RBA_IOEXTFSCDCDC_C0_NUM_UNIT]=
{
    &rba_IoExtFscDcdc_C0_D0_Unit_cst,                                 /* UNIT DCDC0 - BASIC */
};


/* ------------------------------------------------------------------------------------------------------------------ */
/* Unit specific information and methods                                                                              */
/* ------------------------------------------------------------------------------------------------------------------ */
CONST(rba_IoExtFscDcdc_UnitC_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_C0_D0_Unit_cst=
{ /* UNIT DCDC0 - BASIC */
    &rba_IoExtFscDcdc_LD0_Signal_cast[0],                             /* xSignal_pca */
    &rba_IoExtFscDcdc_D0_MethodIdInit_ca[0],                          /* xMethodIdInit_pca */
    &rba_IoExtFscDcdc_D0_UnitMethod_cst,                              /* xUnitMethod_pcst */
    &rba_IoExtFscDcdc_C0_D0_UnitAdrOffs_ca[0],                        /* xAdrOffs_pca */
    RBA_IOEXTFSCDCDC_C0_D0_GAIN,                                      /* Gain */
    RBA_IOEXTFSCDCDC_C0_D0_SHUNT,                                     /* Shunt */
    RBA_IOEXTFSCDCDC_C0_D0_PWMCHRGTMACT,                              /* PWMCHRGTMACT correction value */
    RBA_IOEXTFSCDCDC_C0_D0_PWMCHRGTMDEACT,                            /* PWMCHRGTMDEACT correction value */
    RBA_IOEXTFSCDCDC_LD0_NUM_METHOD_INIT,                             /* Number of init Methods */
};


CONST(uint16, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_C0_D0_UnitAdrOffs_ca[RBA_IOEXTFSCDCDC_NUM_PARAMETER_VAR_MAX]=
{ /* UNIT DCDC0 */
    RBA_IOEXTFSCDCDC_C0_D0_PWMCHRGTMACT_ADR_OFFS,
    RBA_IOEXTFSCDCDC_C0_D0_PWMCHRGTMDEACT_ADR_OFFS,
    RBA_IOEXTFSCDCDC_C0_D0_SETPNTVOLT_ADR_OFFS,
    RBA_IOEXTFSCDCDC_C0_D0_ACT_ADR_OFFS,
    RBA_IOEXTFSCDCDC_C0_D0_CHRGCURR_ADR_OFFS,
    RBA_IOEXTFSCDCDC_C0_D0_CHRGCURR_ADR_OFFS,
    RBA_IOEXTFSCDCDC_C0_D0_DIAG_ADR_OFFS,
    RBA_IOEXTFSCDCDC_C0_D0_CHRGCURR_ADR_OFFS,
};


CONST(rba_IoExtFscDcdc_UnitMethod_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_D0_UnitMethod_cst=
{ /* UNIT DCDC0 */
    &rba_IoExtFscDcdc_D0_GetVarFunc_CallbackWrapper,                  /* xCallbackWrapperGet_pfct */
    &rba_IoExtFscDcdc_D0_GetVarFuncAll_CallbackWrapper,               /* xCallbackWrapperGetAll_pfct */
    &rba_IoExtFscDcdc_D0_SetVarFunc_CallbackWrapper,                  /* xCallbackWrapperSet_pfct */
    &rba_IoExtFscDcdc_D0_DiagProc_CallbackWrapper,                    /* xCallbackWrapperDiag_pfct */
    RBA_IOEXTFSCSRV_METHODID_DCDC_D0_READ_GET,                        /* xMethodIdGet_en */
    RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_SET,                       /* xMethodIdSet_en */
    RBA_IOEXTFSCSRV_METHODID_DCDC_D0_READ_DIAG,                       /* xDiagMethodId_en */
    RBA_IOEXTFSCSRV_DIAGID_DCDC0_CERR,                                /* xDiagId_en */
};


CONST(rba_IoExtFscDcdc_InitMethod_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_D0_MethodIdInit_ca[RBA_IOEXTFSCDCDC_NUM_PARAMETER_INIT_MAX]=
{
    { /* UNIT DCDC0 Init PWMCHRGTMACT */
        &rba_IoExtFscDcdc_D0_PWMCHRGTMACT_IniProc_CallbackWrapper,
        RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_PWMCHRGTMACT
    },
    { /* UNIT DCDC0 Init PWMCHRGTMDEACT */
        &rba_IoExtFscDcdc_D0_PWMCHRGTMDEACT_IniProc_CallbackWrapper,
        RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT
    },
    { /* UNIT DCDC0 Init SETPNTVOLT */
        &rba_IoExtFscDcdc_D0_SETPNTVOLT_IniProc_CallbackWrapper,
        RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_SETPNTVOLT
    },
    { /* UNIT DCDC0 Init ACT */
        &rba_IoExtFscDcdc_D0_ACT_IniProc_CallbackWrapper,
        RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_ACT
    },
    { /* UNIT DCDC0 Init CHRGCURR */
        &rba_IoExtFscDcdc_D0_CHRGCURR_IniProc_CallbackWrapper,
        RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_CHRGCURR
    }
};


/* ------------------------------------------------------------------------------------------------------------------ */
/* Function pointer tables for invalid signal, variable signal, constant signal and logical configuration             */
/* ------------------------------------------------------------------------------------------------------------------ */
/* Function pointer table for invalid signal                                                                          */
CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_xFctPtrTblNOK_st =
{
    &rba_IoExtFscDcdc_VarNOK,
    /* MISRA RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    /* MR12 RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    (Std_ReturnType (*)(uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_cps32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en)) &rba_IoExtFscDcdc_VarNOK,
    &rba_IoExtFscDcdc_VarNOK,
    /* MISRA RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    /* MR12 RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    (Std_ReturnType (*)(uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDiagInfo_cpu32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en)) &rba_IoExtFscDcdc_VarNOK
};

/* Function pointer table for variable signal                                                                         */
CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_xFctPtrTblVar_st =
{
    &rba_IoExtFscDcdc_IniVarVal,
    (Std_ReturnType (*)(uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_cps32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en)) &rba_IoExtFscDcdc_GetVarFunc,
    &rba_IoExtFscDcdc_SetVarFunc,
    /* MISRA RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    /* MR12 RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    (Std_ReturnType (*)(uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDiagInfo_cpu32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en)) &rba_IoExtFscDcdc_VarNOK
};

/* Function pointer table for constant signal                                                                         */
CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_xFctPtrTblConst_st =
{
    &rba_IoExtFscDcdc_VarNOK,
    (Std_ReturnType (*)(uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_cps32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en)) &rba_IoExtFscDcdc_GetVarVal,
    &rba_IoExtFscDcdc_VarNOK,
    /* MISRA RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    /* MR12 RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    (Std_ReturnType (*)(uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDiagInfo_cpu32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en)) &rba_IoExtFscDcdc_VarNOK
};

/* Function pointer table for diagnosis / error interface                                                             */
CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_xFctPtrTblDiag_st =
{
    &rba_IoExtFscDcdc_VarNOK,
    /* MISRA RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    /* MR12 RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    (Std_ReturnType (*)(uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_cps32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en)) &rba_IoExtFscDcdc_VarNOK,
    &rba_IoExtFscDcdc_VarNOK,
    &rba_IoExtFscDcdc_GetDiagCerr
};

/* Function pointer table for logical configuration 0 and variable signal                                             */
CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC0_xFctPtrTblVar_st =
{ /* Function pointer table for variable parameters (used for C0)                                                     */
    &rba_IoExtFscDcdc_LC0_IniVarVal,
    &rba_IoExtFscDcdc_LC0_GetVarFunc,
    &rba_IoExtFscDcdc_LC0_SetVarFunc,
    /* MISRA RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    /* MR12 RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    (Std_ReturnType (*)(uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDiagInfo_cpu32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en)) &rba_IoExtFscDcdc_VarNOK
};

/* Function pointer table for logical configuration 0 and constant signal                                             */
CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st =
{ /* Function pointer table for constant parameters (used for C0)                                                     */
    &rba_IoExtFscDcdc_VarNOK,
    &rba_IoExtFscDcdc_LC0_GetVarVal,
    &rba_IoExtFscDcdc_VarNOK,
    /* MISRA RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    /* MR12 RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    (Std_ReturnType (*)(uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDiagInfo_cpu32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en)) &rba_IoExtFscDcdc_VarNOK
};

/* Function pointer table for logical configuration 0 and diagnosis signal                                            */
CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC0_xFctPtrTblDiag_st =
{ /* Function pointer table for constant parameters (used for C0)                                                     */
    &rba_IoExtFscDcdc_VarNOK,
    /* MISRA RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    /* MR12 RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */
    (Std_ReturnType (*)(uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_cps32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en)) &rba_IoExtFscDcdc_VarNOK,
    &rba_IoExtFscDcdc_VarNOK,
    &rba_IoExtFscDcdc_LC0_GetDiagCerr
};


/* ------------------------------------------------------------------------------------------------------------------ */
/* Parameter pointer tables for logical devices and logical configuration                                             */
/* ------------------------------------------------------------------------------------------------------------------ */
/* Logical parameter pointer table 0 used for C0_D0 */
CONSTP2CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LD0_xParaFctPtrTbl_cacpst[RBA_IOEXTFSCDCDC_NUM_PARAMETER_ALL_MAX] =
{
    &rba_IoExtFscDcdc_xFctPtrTblVar_st, /* PWMCHRGTMACT */
    &rba_IoExtFscDcdc_xFctPtrTblVar_st, /* PWMCHRGTMDEACT */
    &rba_IoExtFscDcdc_xFctPtrTblVar_st, /* SETPNTVOLT */
    &rba_IoExtFscDcdc_xFctPtrTblVar_st, /* ACT */
    &rba_IoExtFscDcdc_xFctPtrTblNOK_st, /* CHRGCURR */
    &rba_IoExtFscDcdc_xFctPtrTblVar_st, /* CHRGCURRMIN */
    &rba_IoExtFscDcdc_xFctPtrTblDiag_st, /* DIAG */
    &rba_IoExtFscDcdc_xFctPtrTblVar_st, /* CHRGCURRMAX */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* SLEWRLSON */
    &rba_IoExtFscDcdc_xFctPtrTblNOK_st, /* SOFTSLEWRLSOFF */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* PWRUPTIMEMAX */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* SLEWRLSOFF */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* SWITCHDELAY */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* BMFTYPE */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* DRVENCTRL */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* BSTCURMAX2 */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* SETPNTVOLTMAX */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* BSTCURMAX1 */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* DIAGBSTVOLT */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* BMFTIM */
    &rba_IoExtFscDcdc_xFctPtrTblNOK_st, /* SOFTSLEWRLSON */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* ASYNCMODE */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* PWMACT */
    &rba_IoExtFscDcdc_xFctPtrTblNOK_st, /* ASYNCVDSDIAGTIMEOUT */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* ASYNCVDSTIMEOUT */
    &rba_IoExtFscDcdc_xFctPtrTblNOK_st, /* SOFTSLEWDELAY */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* CHRGCURRMAX_TOLR */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* SETPNTVOLT_TOLR */
    &rba_IoExtFscDcdc_xFctPtrTblConst_st, /* CHRGCURRMIN_TOLR */
};

/* Logical parameter pointer table 1 used for LC0 */
CONSTP2CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LD1_xParaFctPtrTbl_cacpst[RBA_IOEXTFSCDCDC_NUM_PARAMETER_ALL_MAX] =
{
    &rba_IoExtFscDcdc_LC0_xFctPtrTblVar_st, /* PWMCHRGTMACT */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblVar_st, /* PWMCHRGTMDEACT */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblVar_st, /* SETPNTVOLT */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblVar_st, /* ACT */
    &rba_IoExtFscDcdc_xFctPtrTblNOK_st, /* CHRGCURR */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblVar_st, /* CHRGCURRMIN */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblDiag_st, /* DIAG */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblVar_st, /* CHRGCURRMAX */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* SLEWRLSON */
    &rba_IoExtFscDcdc_xFctPtrTblNOK_st, /* SOFTSLEWRLSOFF */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* PWRUPTIMEMAX */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* SLEWRLSOFF */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* SWITCHDELAY */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* BMFTYPE */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* DRVENCTRL */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* BSTCURMAX2 */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* SETPNTVOLTMAX */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* BSTCURMAX1 */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* DIAGBSTVOLT */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* BMFTIM */
    &rba_IoExtFscDcdc_xFctPtrTblNOK_st, /* SOFTSLEWRLSON */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* ASYNCMODE */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* PWMACT */
    &rba_IoExtFscDcdc_xFctPtrTblNOK_st, /* ASYNCVDSDIAGTIMEOUT */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* ASYNCVDSTIMEOUT */
    &rba_IoExtFscDcdc_xFctPtrTblNOK_st, /* SOFTSLEWDELAY */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* CHRGCURRMAX_TOLR */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* SETPNTVOLT_TOLR */
    &rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st, /* CHRGCURRMIN_TOLR */
};


/* ------------------------------------------------------------------------------------------------------------------ */
/* Device pointer tables for assignment of logical devices to logical configuration                                   */
/* ------------------------------------------------------------------------------------------------------------------ */
/* Logical device pointer table 0 used for C0 */
CONSTP2VAR(rba_IoExtFscDcdc_xParaFctPtrTbl_tcpcst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC0_xFctPtrTblCfg_cacpa[RBA_IOEXTFSCDCDC_ALL_NUM_UNIT + 1] =
{
    &rba_IoExtFscDcdc_LD0_xParaFctPtrTbl_cacpst[0],
    &rba_IoExtFscDcdc_LD1_xParaFctPtrTbl_cacpst[0],
};




#define  RBA_IOEXTFSCDCDC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Pointer to selected postbuild configuration                                                                        */
/* ------------------------------------------------------------------------------------------------------------------ */
P2CONST(rba_IoExtFscDcdc_Pb_tst, AUTOMATIC, RBA_IOEXTFSCDCDC_VAR) rba_IoExtFscDcdc_Pb_pcst;

#define  RBA_IOEXTFSCDCDC_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Device specific working buffer                                                                                     */
/* ------------------------------------------------------------------------------------------------------------------ */
VAR(rba_IoExtFscDcdc_Unit_tst, RBA_IOEXTFSCDCDC_VAR)  rba_IoExtFscDcdc_Unit_ast[RBA_IOEXTFSCDCDC_ALL_NUM_UNIT]=
{
    { /* Unit0 */
        RBA_IOEXTFSCDCDC_UNIT_NULL,
    }
};

#define  RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Functions used for simultaneous access to all devices                                                              */
/* ------------------------------------------------------------------------------------------------------------------ */
/* Simultaneous access function for GetDiagCerr used for LC0 / C0 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_LC0_GetDiagCerr(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDiagInfo_cpu32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
)
{
    (void) idxDcdc_u16;
    return (rba_IoExtFscDcdc_GetDiagCerr(0, signal_u16, xDiagInfo_cpu32, xGetMode_en));
}

/* Simultaneous access function for GetVarFunc used for LC0 / C0 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_LC0_GetVarFunc(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_cps32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
)
{
    (void) idxDcdc_u16;
    return (rba_IoExtFscDcdc_GetVarFunc(0, signal_u16, xDest_cps32, xGetMode_en));
}

/* Simultaneous access function for GetVarVal used for LC0 / C0 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_LC0_GetVarVal(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_cps32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
)
{
    (void) idxDcdc_u16;
    return (rba_IoExtFscDcdc_GetVarVal(0, signal_u16, xDest_cps32, xGetMode_en));
}

/* Simultaneous access function for IniVarVal used for LC0 / C0 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_LC0_IniVarVal(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    sint32 xValue_s32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
)
{
    (void) idxDcdc_u16;
    return (rba_IoExtFscDcdc_IniVarVal(0, signal_u16, xValue_s32, xGetMode_en));
}

/* Simultaneous access function for SetVarFunc used for LC0 / C0 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_LC0_SetVarFunc(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    sint32 xValue_s32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
)
{
    (void) idxDcdc_u16;
    return (rba_IoExtFscDcdc_SetVarFunc(0, signal_u16, xValue_s32, xGetMode_en));
}


#define  RBA_IOEXTFSCDCDC_STOP_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_CALLOUT_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Callback wrapper for each device                                                                                   */
/* ------------------------------------------------------------------------------------------------------------------ */
/* Callback wrapper (PWMCHRGTMACT) for device 0 */
FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_PWMCHRGTMACT_IniProc_CallbackWrapper(
    void
)
{
    rba_IoExtFscDcdc_IniProc_Callback(0, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX);
}

/* Callback wrapper (PWMCHRGTMDEACT) for device 0 */
FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_PWMCHRGTMDEACT_IniProc_CallbackWrapper(
    void
)
{
    rba_IoExtFscDcdc_IniProc_Callback(0, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX);
}

/* Callback wrapper (SETPNTVOLT) for device 0 */
FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_SETPNTVOLT_IniProc_CallbackWrapper(
    void
)
{
    rba_IoExtFscDcdc_IniProc_Callback(0, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX);
}

/* Callback wrapper (ACT) for device 0 */
FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_ACT_IniProc_CallbackWrapper(
    void
)
{
    rba_IoExtFscDcdc_IniProc_Callback(0, RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX);
}

/* Callback wrapper (CHRGCURR) for device 0 */
FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_CHRGCURR_IniProc_CallbackWrapper(
    void
)
{
    rba_IoExtFscDcdc_IniProc_Callback(0, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURR_IDX);
}

/* Callback wrapper (DiagProc) for device 0 */
FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_DiagProc_CallbackWrapper(
    void
)
{
    rba_IoExtFscDcdc_DiagProc_Callback(0);
}

/* Callback wrapper (GetVarFunc) for device 0 */
FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_GetVarFunc_CallbackWrapper(
    void
)
{
    rba_IoExtFscDcdc_GetVarFunc_Callback(0, RBA_IOEXTFSCDCDC_MODE_SINGLE);
}

/* Callback wrapper (GetVarFuncAll) for device 0 */
FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_GetVarFuncAll_CallbackWrapper(
    void
)
{
    rba_IoExtFscDcdc_GetVarFunc_Callback(0, RBA_IOEXTFSCDCDC_MODE_MULTI);
}

/* Callback wrapper (SetVarFunc) for device 0 */
FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_SetVarFunc_CallbackWrapper(
    void
)
{
    rba_IoExtFscDcdc_SetVarFunc_Callback(0);
}


#define  RBA_IOEXTFSCDCDC_STOP_SEC_CALLOUT_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* RBA_IOEXTFSCDCDC_ACTIVE */
#endif
