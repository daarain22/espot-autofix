#ifndef _BASSVRAPPL_EDAT_DAT_H
#define _BASSVRAPPL_EDAT_DAT_H

#define _DAT_H

/* Macro for MPDisplay */
#ifndef LOCAL_INLINE
#define LOCAL_INLINE static inline __attribute__ ((always_inline))
#endif


/* ------------------------------------------------------------- */
/* ------------------ Common Typedeclarations ------------------ */
/* ------------------------------------------------------------- */




/* Defined Parameter VARLDEF */
#ifndef _VARLDEF_DEF
#define _VARLDEF_DEF
typedef uint8 VARLDEF_t[8];
#endif /* _VARLDEF_DEF */

/* Defined Parameter BasSvrAppl_EepHwPartNum_C */
#ifndef _BasSvrAppl_EepHwPartNum_C_DEF
#define _BasSvrAppl_EepHwPartNum_C_DEF
/* N_DclFm: BasSvrAppl_EepHwPartNum_C */
#endif /* _BasSvrAppl_EepHwPartNum_C_DEF */

/* Defined Parameter BasSvrAppl_EepODXFileID_C */
#ifndef _BasSvrAppl_EepODXFileID_C_DEF
#define _BasSvrAppl_EepODXFileID_C_DEF
/* N_DclFm: BasSvrAppl_EepODXFileID_C */
#endif /* _BasSvrAppl_EepODXFileID_C_DEF */

/* Defined Parameter BasSvrAppl_EepODXFileVer_C */
#ifndef _BasSvrAppl_EepODXFileVer_C_DEF
#define _BasSvrAppl_EepODXFileVer_C_DEF
/* N_DclFm: BasSvrAppl_EepODXFileVer_C */
#endif /* _BasSvrAppl_EepODXFileVer_C_DEF */

/* Defined Parameter BasSvrAppl_EepPartNr_C */
#ifndef _BasSvrAppl_EepPartNr_C_DEF
#define _BasSvrAppl_EepPartNr_C_DEF
/* N_DclFm: BasSvrAppl_EepPartNr_C */
#endif /* _BasSvrAppl_EepPartNr_C_DEF */

/* Defined Parameter BasSvrAppl_EepPrgVer_C */
#ifndef _BasSvrAppl_EepPrgVer_C_DEF
#define _BasSvrAppl_EepPrgVer_C_DEF
/* N_DclFm: BasSvrAppl_EepPrgVer_C */
#endif /* _BasSvrAppl_EepPrgVer_C_DEF */

/* Defined Parameter BasSvrAppl_EepSysName2_C */
#ifndef _BasSvrAppl_EepSysName2_C_DEF
#define _BasSvrAppl_EepSysName2_C_DEF
/* N_DclFm: BasSvrAppl_EepSysName2_C */
#endif /* _BasSvrAppl_EepSysName2_C_DEF */

/* Defined Parameter BasSvrAppl_EepSysName_C */
#ifndef _BasSvrAppl_EepSysName_C_DEF
#define _BasSvrAppl_EepSysName_C_DEF
/* N_DclFm: BasSvrAppl_EepSysName_C */
#endif /* _BasSvrAppl_EepSysName_C_DEF */

/* Defined Parameter BasSvrAppl_EngineCodeL_C */
#ifndef _BasSvrAppl_EngineCodeL_C_DEF
#define _BasSvrAppl_EngineCodeL_C_DEF
/* N_DclFm: BasSvrAppl_EngineCodeL_C */
#endif /* _BasSvrAppl_EngineCodeL_C_DEF */

/* Defined Parameter BasSvrAppl_numValofSysName_C */
#ifndef _BasSvrAppl_numValofSysName_C_DEF
#define _BasSvrAppl_numValofSysName_C_DEF
#define BasSvrAppl_numValofSysName_CM BasSvrAppl_numValofSysName_C
#endif /* _BasSvrAppl_numValofSysName_C_DEF */

/* Defined Parameter BasSvrAppl_VWWorkShopSysN_C */
#ifndef _BasSvrAppl_VWWorkShopSysN_C_DEF
#define _BasSvrAppl_VWWorkShopSysN_C_DEF
/* N_DclFm: BasSvrAppl_VWWorkShopSysN_C */
#endif /* _BasSvrAppl_VWWorkShopSysN_C_DEF */

/* ------------------------------------------------------------- */
/* ----------- Substruct and Class Typedefinitions  ------------ */
/* ------------------------------------------------------------- */

/* ------------------------------------------------------------- */
/* ----------------- Declaration of System Constants ----------- */
/* ------------------------------------------------------------- */


/* Referenced System Constant ECUIDECL_SY */


/* ECUIDECL_SY Typ=ub */
#ifndef ECUIDECL_SY
  #define ECUIDECL_SY 1L
#elif (ECUIDECL_SY != 1L)
  #error >>>> 'ECUIDECL_SY' multiple defined
#endif


/* Referenced System Constant ECU_GENR_SY */


/* ECU_GENR_SY Typ= */
#ifndef ECU_GENR_SY
  #define ECU_GENR_SY 6L
#elif (ECU_GENR_SY != 6L)
  #error >>>> 'ECU_GENR_SY' multiple defined
#endif


/* Referenced System Constant FLASH_CONFIG_SY */


/* FLASH_CONFIG_SY Typ=ub */
#ifndef FLASH_CONFIG_SY
  #define FLASH_CONFIG_SY 10L
#elif (FLASH_CONFIG_SY != 10L)
  #error >>>> 'FLASH_CONFIG_SY' multiple defined
#endif


/* Referenced System Constant HESRV_HETYP_SY */


/* HESRV_HETYP_SY Typ= */
#ifndef HESRV_HETYP_SY
  #define HESRV_HETYP_SY 255L
#elif (HESRV_HETYP_SY != 255L)
  #error >>>> 'HESRV_HETYP_SY' multiple defined
#endif


/* Referenced System Constant HESRV_MASTER */


/* HESRV_MASTER Typ= */
#ifndef HESRV_MASTER
  #define HESRV_MASTER 0L
#elif (HESRV_MASTER != 0L)
  #error >>>> 'HESRV_MASTER' multiple defined
#endif


/* Referenced System Constant HESRV_MASTERSLAVE */


/* HESRV_MASTERSLAVE Typ= */
#ifndef HESRV_MASTERSLAVE
  #define HESRV_MASTERSLAVE 1L
#elif (HESRV_MASTERSLAVE != 1L)
  #error >>>> 'HESRV_MASTERSLAVE' multiple defined
#endif


/* Referenced System Constant HESRV_SLAVE */


/* HESRV_SLAVE Typ= */
#ifndef HESRV_SLAVE
  #define HESRV_SLAVE 1L
#elif (HESRV_SLAVE != 1L)
  #error >>>> 'HESRV_SLAVE' multiple defined
#endif


/* Referenced System Constant PART_PROG_SY */


/* PART_PROG_SY Typ=ub */
#ifndef PART_PROG_SY
  #define PART_PROG_SY 1L
#elif (PART_PROG_SY != 1L)
  #error >>>> 'PART_PROG_SY' multiple defined
#endif


/* Referenced System Constant SIA_GENR_SY */


/* SIA_GENR_SY Typ=ub */
#ifndef SIA_GENR_SY
  #define SIA_GENR_SY 0L
#elif (SIA_GENR_SY != 0L)
  #error >>>> 'SIA_GENR_SY' multiple defined
#endif


/* Referenced System Constant VARCOD_SY */


/* VARCOD_SY Typ=ub */
#ifndef VARCOD_SY
  #define VARCOD_SY 1L
#elif (VARCOD_SY != 1L)
  #error >>>> 'VARCOD_SY' multiple defined
#endif

/* ------------------------------------------------------------- */
/* ------------------- Declaration of variables ---------------- */
/* ------------------------------------------------------------- */


/* ------------------------------------------------------------------------ */
/* ----------- Imported, Defined and Exported Class Attributes ------------ */
/* ------------------------------------------------------------------------ */

/* ------------------------------------------------------------- */
/* ------- Substruct and Class Instance Declarations ----------- */
/* ------------------------------------------------------------- */


/* ------------------------------------------------------------- */
/* ---------------- Referenced PTA Structures ------------------ */
/* ------------------------------------------------------------- */

/* -- No referenced PTA Structures of GConf_Sy -- */
/* -- No referenced PTA Structures of MEDC_FixConst_DS_CELPrj -- */

/* ------------------------------------------------------------- */
/* ----- Macro Definition of Referenced PTA Structures --------- */
/* ------------------------------------------------------------- */


/* ------------------------------------------------------------- */
/* -------------------- Own PTA Structures --------------------- */
/* ------------------------------------------------------------- */


/* +++++ Addressschema DataFar +++++ */

/* -- Typedef of the PTA-Structure -- */
#ifndef DATA_BASSVRAPPL_EDAT_DATAFAR_T_DEF
#define DATA_BASSVRAPPL_EDAT_DATAFAR_T_DEF
typedef struct
{
    /* ----- Parameter VARLDEF ----- */
    VARLDEF_t _VARLDEF ;
} DATA_BasSvrAppl_EDat_DataFar_t;

/* -- Extern Declaration of the Data Structure -- */
extern const DATA_BasSvrAppl_EDat_DataFar_t DATA_BasSvrAppl_EDat_DataFar
    __attribute__ ((asection (".pta_dataDataFar_BasSvrAppl_EDat","f=a")));

/* -- Extern Declaration of the Pointer to the Structure -- */
extern const DATA_BasSvrAppl_EDat_DataFar_t * const VECT_BasSvrAppl_EDat_DataFar
    __attribute__ ((asection (".sdata.pta_vectDataFar_BasSvrAppl_EDat","f=as")));
#endif

/* +++++ Addressschema dir +++++ */

/* -- Typedef of the PTA-Structure -- */
#ifndef DATA_BASSVRAPPL_EDAT_DIR_T_DEF
#define DATA_BASSVRAPPL_EDAT_DIR_T_DEF
typedef struct
{
    /* ----- Parameter BasSvrAppl_EepHwPartNum_C ----- */
    uint8 _BasSvrAppl_EepHwPartNum_C[12];
    /* ----- Parameter BasSvrAppl_EepODXFileID_C ----- */
    uint8 _BasSvrAppl_EepODXFileID_C[27];
    /* ----- Parameter BasSvrAppl_EepODXFileVer_C ----- */
    uint8 _BasSvrAppl_EepODXFileVer_C[7];
    /* ----- Parameter BasSvrAppl_EepPartNr_C ----- */
    uint8 _BasSvrAppl_EepPartNr_C[13];
    /* ----- Parameter BasSvrAppl_EepPrgVer_C ----- */
    uint8 _BasSvrAppl_EepPrgVer_C[5];
    /* ----- Parameter BasSvrAppl_EepSysName2_C ----- */
    uint8 _BasSvrAppl_EepSysName2_C[21];
    /* ----- Parameter BasSvrAppl_EepSysName_C ----- */
    uint8 _BasSvrAppl_EepSysName_C[21];
    /* ----- Parameter BasSvrAppl_EngineCodeL_C ----- */
    uint8 _BasSvrAppl_EngineCodeL_C[5];
    /* ----- Parameter BasSvrAppl_numValofSysName_C ----- */
    uint8 _BasSvrAppl_numValofSysName_C;
    /* ----- Parameter BasSvrAppl_VWWorkShopSysN_C ----- */
    uint8 _BasSvrAppl_VWWorkShopSysN_C[6];
} DATA_BasSvrAppl_EDat_dir_t;

/* -- Extern Declaration of the Data Structure -- */
extern const DATA_BasSvrAppl_EDat_dir_t DATA_BasSvrAppl_EDat_dir
    __attribute__ ((asection (".pta_datadir_BasSvrAppl_EDat","f=a")));

/* -- Extern Declaration of the Pointer to the Structure -- */
extern const DATA_BasSvrAppl_EDat_dir_t * const VECT_BasSvrAppl_EDat_dir
    __attribute__ ((asection (".sdata.pta_vectdir_BasSvrAppl_EDat","f=as")));
#endif


/* ------------------------------------------------------------- */
/* --------- Macro Definition of Own PTA Structures  ----------- */
/* ------------------------------------------------------------- */

/* +++++ Addressschema DataFar +++++ */

/* -- Macro for local Parameter VARLDEF -- */
#ifndef VARLDEF
#define VARLDEF (VECT_BasSvrAppl_EDat_DataFar->_VARLDEF)
#endif

#ifndef RP_VARLDEF
#define RP_VARLDEF (DATA_BasSvrAppl_EDat_DataFar._VARLDEF)
#endif

#ifndef __VARLDEF
#define __VARLDEF (VECT_BasSvrAppl_EDat_DataFar->_VARLDEF)
#endif

/* +++++ Addressschema dir +++++ */

/* -- Macro for local Parameter BasSvrAppl_EepHwPartNum_C -- */
#ifndef BasSvrAppl_EepHwPartNum_C
#define BasSvrAppl_EepHwPartNum_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepHwPartNum_C)
#endif

#ifndef RP_BasSvrAppl_EepHwPartNum_C
#define RP_BasSvrAppl_EepHwPartNum_C (DATA_BasSvrAppl_EDat_dir._BasSvrAppl_EepHwPartNum_C)
#endif

#ifndef __BasSvrAppl_EepHwPartNum_C
#define __BasSvrAppl_EepHwPartNum_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepHwPartNum_C)
#endif

/* -- Macro for local Parameter BasSvrAppl_EepODXFileID_C -- */
#ifndef BasSvrAppl_EepODXFileID_C
#define BasSvrAppl_EepODXFileID_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepODXFileID_C)
#endif

#ifndef RP_BasSvrAppl_EepODXFileID_C
#define RP_BasSvrAppl_EepODXFileID_C (DATA_BasSvrAppl_EDat_dir._BasSvrAppl_EepODXFileID_C)
#endif

#ifndef __BasSvrAppl_EepODXFileID_C
#define __BasSvrAppl_EepODXFileID_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepODXFileID_C)
#endif

/* -- Macro for local Parameter BasSvrAppl_EepODXFileVer_C -- */
#ifndef BasSvrAppl_EepODXFileVer_C
#define BasSvrAppl_EepODXFileVer_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepODXFileVer_C)
#endif

#ifndef RP_BasSvrAppl_EepODXFileVer_C
#define RP_BasSvrAppl_EepODXFileVer_C (DATA_BasSvrAppl_EDat_dir._BasSvrAppl_EepODXFileVer_C)
#endif

#ifndef __BasSvrAppl_EepODXFileVer_C
#define __BasSvrAppl_EepODXFileVer_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepODXFileVer_C)
#endif

/* -- Macro for local Parameter BasSvrAppl_EepPartNr_C -- */
#ifndef BasSvrAppl_EepPartNr_C
#define BasSvrAppl_EepPartNr_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepPartNr_C)
#endif

#ifndef RP_BasSvrAppl_EepPartNr_C
#define RP_BasSvrAppl_EepPartNr_C (DATA_BasSvrAppl_EDat_dir._BasSvrAppl_EepPartNr_C)
#endif

#ifndef __BasSvrAppl_EepPartNr_C
#define __BasSvrAppl_EepPartNr_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepPartNr_C)
#endif

/* -- Macro for local Parameter BasSvrAppl_EepPrgVer_C -- */
#ifndef BasSvrAppl_EepPrgVer_C
#define BasSvrAppl_EepPrgVer_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepPrgVer_C)
#endif

#ifndef RP_BasSvrAppl_EepPrgVer_C
#define RP_BasSvrAppl_EepPrgVer_C (DATA_BasSvrAppl_EDat_dir._BasSvrAppl_EepPrgVer_C)
#endif

#ifndef __BasSvrAppl_EepPrgVer_C
#define __BasSvrAppl_EepPrgVer_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepPrgVer_C)
#endif

/* -- Macro for local Parameter BasSvrAppl_EepSysName2_C -- */
#ifndef BasSvrAppl_EepSysName2_C
#define BasSvrAppl_EepSysName2_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepSysName2_C)
#endif

#ifndef RP_BasSvrAppl_EepSysName2_C
#define RP_BasSvrAppl_EepSysName2_C (DATA_BasSvrAppl_EDat_dir._BasSvrAppl_EepSysName2_C)
#endif

#ifndef __BasSvrAppl_EepSysName2_C
#define __BasSvrAppl_EepSysName2_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepSysName2_C)
#endif

/* -- Macro for local Parameter BasSvrAppl_EepSysName_C -- */
#ifndef BasSvrAppl_EepSysName_C
#define BasSvrAppl_EepSysName_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepSysName_C)
#endif

#ifndef RP_BasSvrAppl_EepSysName_C
#define RP_BasSvrAppl_EepSysName_C (DATA_BasSvrAppl_EDat_dir._BasSvrAppl_EepSysName_C)
#endif

#ifndef __BasSvrAppl_EepSysName_C
#define __BasSvrAppl_EepSysName_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EepSysName_C)
#endif

/* -- Macro for local Parameter BasSvrAppl_EngineCodeL_C -- */
#ifndef BasSvrAppl_EngineCodeL_C
#define BasSvrAppl_EngineCodeL_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EngineCodeL_C)
#endif

#ifndef RP_BasSvrAppl_EngineCodeL_C
#define RP_BasSvrAppl_EngineCodeL_C (DATA_BasSvrAppl_EDat_dir._BasSvrAppl_EngineCodeL_C)
#endif

#ifndef __BasSvrAppl_EngineCodeL_C
#define __BasSvrAppl_EngineCodeL_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_EngineCodeL_C)
#endif

/* -- Macro for local Parameter BasSvrAppl_numValofSysName_C -- */
#ifndef BasSvrAppl_numValofSysName_C
#define BasSvrAppl_numValofSysName_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_numValofSysName_C)
#endif

#ifndef RP_BasSvrAppl_numValofSysName_C
#define RP_BasSvrAppl_numValofSysName_C (DATA_BasSvrAppl_EDat_dir._BasSvrAppl_numValofSysName_C)
#endif

#ifndef __BasSvrAppl_numValofSysName_C
#define __BasSvrAppl_numValofSysName_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_numValofSysName_C)
#endif

/* -- Macro for local Parameter BasSvrAppl_VWWorkShopSysN_C -- */
#ifndef BasSvrAppl_VWWorkShopSysN_C
#define BasSvrAppl_VWWorkShopSysN_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_VWWorkShopSysN_C)
#endif

#ifndef RP_BasSvrAppl_VWWorkShopSysN_C
#define RP_BasSvrAppl_VWWorkShopSysN_C (DATA_BasSvrAppl_EDat_dir._BasSvrAppl_VWWorkShopSysN_C)
#endif

#ifndef __BasSvrAppl_VWWorkShopSysN_C
#define __BasSvrAppl_VWWorkShopSysN_C (VECT_BasSvrAppl_EDat_dir->_BasSvrAppl_VWWorkShopSysN_C)
#endif


#undef _DAT_H
#endif /* _BASSVRAPPL_EDAT_DAT_H */
