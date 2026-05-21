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

#ifndef STM_H
#define STM_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigIfAdapt.h"
#include "rba_IoSigIfAdapt_Cfg_Stm.h"
# if (RBA_IOSIGIFADAPT_STM_CFG_MODULE_ACTIVE == STD_ON)
# if (RBA_IOSIGIFADAPT_IODSIGSTM_API_ACTIVE == STD_ON)
#include "rba_IoSigStm.h"
#endif
#if(RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE== STD_ON)
#include "rba_IoExtCy150.h"
#endif
//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros
//---------------------------------------------------------------------------------------------------------------------
#define RBA_IOSIGIFADAPT_STM_SIGNAL_START           0u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_LOCK            1u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_KL15            2u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_WDA             3u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_WDA_MODE        4u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_SETHT           5u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_TESTMODE        6u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_KL15_UV         7u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_ON              8u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_OFF1            9u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_OFF2            10u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_THOLD           11u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_STAT1           12u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_STAT2           13u
#define RBA_IOSIGIFADAPT_STM_SIGNAL_ONLATCH         14u
#define RBA_IOSIGIFADAPT_STM_IO_REG                 15u
#define RBA_IOSIGIFADAPT_STM_START_REG              16u

#define RBA_IOSIGIFADAPT_STM_STARTLATCH_ACTIVE      0x1
#define RBA_IOSIGIFADAPT_STM_STARTLATCH_IDLE        0x0
#define RBA_IOSIGIFADAPT_STM_STARTLATCH_INVALID     0xFF

#if( RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE==STD_ON)
#define RBA_IOSIGIFADAPT_CY150_MEMSET_SUCCESS        1
#define RBA_IOSIGIFADAPT_CY150_MEMSET_NOTSUCCESS     0
#define RBA_IOSIGIFADAPT_CY150_MEMREG_SET_SUCCESS    1
#define RBA_IOSIGIFADAPT_CY150_MEMREG_SET_NOTSUCCESS 0
#define RBA_IOSIGIFADAPT_CY150_MEMREG_GET_SUCCESS    1
#define RBA_IOSIGIFADAPT_CY150_MEMREG_GET_NOTSUCCESS 0
#define RBA_IOSIGIFADAPT_CY150_MEMGET_SUCCESS        1
#define RBA_IOSIGIFADAPT_CY150_MEMGET_NOTSUCCESS     0xFF
#define RBA_IOSIGIFADAPT_CY150_SIGNAL_MEMEN          1
#define RBA_IOSIGIFADAPT_CY150_SIGNAL_MEMSTART       2
#define RBA_IOSIGIFADAPT_CY150_SIGNAL_CPEN           3
#define RBA_IOSIGIFADAPT_CY150_SIGNAL_MEM            4
#endif/* #if (RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE == STD_ON) */


#define RBA_IOSIGIFADAPT_STM_ON                     0
#define RBA_IOSIGIFADAPT_STM_OFF                    1

/* Bitmasks for accessing error information of both powerstages */
#define STMHAL_ERRINFO_SCB_PS1_MSK      0x0001u      /* Powerstage 1: Short cut to Battery    */
#define STMHAL_ERRINFO_SCG_PS1_MSK      0x0002u      /* Powerstage 1: Short cut to Ground     */
#define STMHAL_ERRINFO_OT_PS1_MSK       0x0004u      /* Powerstage 1: Over temperature        */
#define STMHAL_ERRINFO_OL_PS1_MSK       0x0008u      /* Powerstage 1: Open load               */
#define STMHAL_ERRINFO_SCB_PS2_MSK      0x0010u      /* Powerstage 2: Short cut to Battery    */
#define STMHAL_ERRINFO_SCG_PS2_MSK      0x0020u      /* Powerstage 2: Short cut to Ground     */
#define STMHAL_ERRINFO_OT_PS2_MSK       0x0040u      /* Powerstage 2: Over temperature        */
#define STMHAL_ERRINFO_OL_PS2_MSK       0x0080u      /* Powerstage 2: Open load               */
#define STMHAL_ERRINFO_NEW_MSK          0x8000u      /* Updated since last call               */


/*Not supported functionality*/
#define STM_SET_IO_REG(VALUE)       FALSE
#define STM_SET_START_REG(VALUE)    FALSE
#define STM_SET_WDA_MODE(VALUE)     FALSE
#define STM_SET_KL15_UV(VALUE)      FALSE
#define STM_SET_ON(VALUE)           FALSE
#define STM_SET_OFF1(VALUE)         FALSE
#define STM_SET_OFF2(VALUE)         FALSE
#define STM_SET_ONLATCH(VALUE)      FALSE
#define Stm_ChkChpPrs()             FALSE
#define Stm_GetHoldStat()           FALSE
#define STM_SET_MEM_MEM(VALUE)      FALSE

#define Stm_Get(SIGNAL)             STM_GET_##SIGNAL
#define Stm_Set(SIGNAL, VALUE)      STM_SET_##SIGNAL(VALUE)

#if(RBA_IOSIGIFADAPT_IODSIGSTM_API_ACTIVE== STD_ON)
#define Stm_On(code)                rba_IoSigIfAdapt_Stm_PwrStg_StateChange((code),RBA_IOSIGIFADAPT_STM_ON)
#define Stm_Off(code)               rba_IoSigIfAdapt_Stm_PwrStg_StateChange((code),RBA_IOSIGIFADAPT_STM_OFF)
#define Stm_GetState(pwrstg)        rba_IoSigIfAdapt_Stm_GetState(pwrstg)
#define STM_GET_STAT1               rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_STAT1)
#define Stm_OnPS1                   rba_IoSigIfAdapt_Stm_PsStg1_On
#define Stm_OffPS1                  rba_IoSigIfAdapt_Stm_PsStg1_Off
#define STM_GET_STAT2               rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_STAT2)
#define Stm_OnPS2                   rba_IoSigIfAdapt_Stm_PsStg2_On
#define Stm_OffPS2                  rba_IoSigIfAdapt_Stm_PsStg2_Off

/* STM get call */
#define STM_GET_START               rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_START)
#define STM_GET_LOCK                rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_LOCK)
#define STM_GET_KL15                rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_KL15)
#define STM_GET_WDA                 rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_WDA)
#define STM_GET_WDA_MODE            rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_WDA_MODE)
#define STM_GET_SETHT               rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_SETHT)
#define STM_GET_TESTMODE            rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_TESTMODE)
#define STM_GET_KL15_UV             rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_KL15_UV)
#define STM_GET_ON                  rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_ON)
#define STM_GET_OFF1                rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_OFF1)
#define STM_GET_OFF2                rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_OFF2)
#define STM_GET_THOLD               rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_THOLD)
#define STM_GET_ONLATCH             rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_SIGNAL_ONLATCH)
#define STM_GET_IO_REG              rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_IO_REG)
#define STM_GET_START_REG           rba_IoSigIfAdapt_Stm_Get(RBA_IOSIGIFADAPT_STM_START_REG)
#define STM_GET_STARTLATCH          rba_IoSigIfAdapt_Stm_Get_StartLatch()

/* STM set call */
#define STM_SET_STARTLATCH(VALUE)   rba_IoSigIfAdapt_Stm_Set_StartLatch(VALUE )
#define STM_SET_SETHT(VALUE)        rba_IoSigIfAdapt_Stm_Set_Hto(VALUE )
#define Stm_GetStartLatch           rba_IoSigIfAdapt_Stm_Get_StartLatch
#define Stm_ClrStartLatch           rba_IoSigIfAdapt_Stm_ClrStartLatch
#endif//#if(RBA_IOSIGIFADAPT_IODSIGSTM_API_ACTIVE== STD_ON)

#if(RBA_IOSIGIFADAPT_IODIAGPS_API_ACTIVE== STD_ON)
#define Stm_GetErrorInfo            rba_IoSigIfAdapt_Stm_GetErrorInfo
#define Stm_GetErrorInfoPS1         rba_IoSigIfAdapt_Stm_GetErrorInfoPwrStg1
#define Stm_GetErrorInfoPS2         rba_IoSigIfAdapt_Stm_GetErrorInfoPwrStg2
#else
#define Stm_GetErrorInfo            FALSE
#define Stm_GetErrorInfoPS1         FALSE
#define Stm_GetErrorInfoPS2         FALSE
#endif//#if(RBA_IOSIGIFADAPT_IODIAGPS_API_ACTIVE== STD_ON)

#if(RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE== STD_ON)
#define STM_SET_MEM_REG(VALUE)          rba_IoSigIfAdapt_Cy150_MemRegSet(VALUE)
#define STM_SET_CP_EN(VALUE)            rba_IoSigIfAdapt_Cy150_MemSet(RBA_IOSIGIFADAPT_CY150_SIGNAL_CPEN,VALUE)
#define STM_SET_MEM_START(VALUE)        rba_IoSigIfAdapt_Cy150_MemSet(RBA_IOSIGIFADAPT_CY150_SIGNAL_MEMSTART,VALUE)
#define STM_SET_MEM_EN(VALUE)           rba_IoSigIfAdapt_Cy150_MemSet(RBA_IOSIGIFADAPT_CY150_SIGNAL_MEMEN,VALUE)


#define STM_GET_MEM_REG                 rba_IoSigIfAdapt_Cy150_MemRegGet()
#define STM_GET_CP_EN                   rba_IoSigIfAdapt_Cy150_MemGet(RBA_IOSIGIFADAPT_CY150_SIGNAL_CPEN)
#define STM_GET_MEM_START               rba_IoSigIfAdapt_Cy150_MemGet(RBA_IOSIGIFADAPT_CY150_SIGNAL_MEMSTART)
#define STM_GET_MEM_EN                  rba_IoSigIfAdapt_Cy150_MemGet(RBA_IOSIGIFADAPT_CY150_SIGNAL_MEMEN)
#define STM_GET_MEM_MEM                 rba_IoSigIfAdapt_Cy150_MemGet(RBA_IOSIGIFADAPT_CY150_SIGNAL_MEM)
#else
#define STM_SET_MEM_REG(VALUE)          FALSE
#define STM_SET_CP_EN(VALUE)            FALSE
#define STM_SET_MEM_START(VALUE)        FALSE
#define STM_SET_MEM_EN(VALUE)           FALSE


#define STM_GET_MEM_REG                 FALSE
#define STM_GET_CP_EN                   FALSE
#define STM_GET_MEM_START               FALSE
#define STM_GET_MEM_EN                  FALSE
#define STM_GET_MEM_MEM                 FALSE

#endif//#if(RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE== STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Extern declarations
//---------------------------------------------------------------------------------------------------------------------
#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H
#if(RBA_IOSIGIFADAPT_IODSIGSTM_API_ACTIVE== STD_ON)
extern FUNC(boolean, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_GetStart( void );
extern FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_Get_StartLatch( void );
extern FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_ClrStartLatch( void );
extern FUNC(boolean, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_Get( const uint16 idSignal_cu16 );
extern FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_PwrStg_StateChange(const uint32 nrCode_cu32,
                                                                                  const boolean stPwrStgState_cb);
extern FUNC(boolean, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_GetState( const uint8 nrStmPwrStg_cu8 );
extern FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_Set_StartLatch( rba_IoSigStm_tu8 startLatch_u8 );
extern FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_Set_Hto( rba_IoSigStm_tu8 setHto_u8 );
extern FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_PsStg1_On(void);
extern FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_PsStg2_On(void);
extern FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_PsStg1_Off(void);
extern FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_PsStg2_Off(void);
#endif// #if(RBA_IOSIGIFADAPT_IODSIGSTM_API_ACTIVE== STD_ON)

#if(RBA_IOSIGIFADAPT_IODIAGPS_API_ACTIVE== STD_ON)
extern FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_GetErrorInfo( void );
extern FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_GetErrorInfoPwrStg1( void );
extern FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_GetErrorInfoPwrStg2( void );
#endif//#if(RBA_IOSIGIFADAPT_IODIAGPS_API_ACTIVE== STD_ON)

#if(RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE== STD_ON)
extern FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Cy150_MemGet(const uint16 idSignal_cu16);
extern FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Cy150_MemSet(const uint16 idSignal_cu16,
                                                                             rba_IoExtCy150_tu16 memSetValue_u16);
extern FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Cy150_MemRegSet(rba_IoExtCy150_tu16 memSetRegValue_u16);
extern FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Cy150_MemRegGet(void);
#endif//#if(RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE== STD_ON)
#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif//# if (RBA_IOSIGIFADAPT_STM_CFG_MODULE_ACTIVE == STD_ON)

#endif /* #ifndef STM_H */

