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

#ifndef _SRVF_AUTOSAR_H
#define _SRVF_AUTOSAR_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "Mfl.h"
#include "Ifl.h"


/*
 **********************************************************************************************************************
 * Adapter DGS --> AUTOSAR
 **********************************************************************************************************************
 */
#define SrvF_Abs_R32(X)                                    Mfl_Abs_f32((X))
#define SrvF_CalcTeQApp_R32(T1rec,dT)                      Mfl_CalcTeQApp_f32((T1rec),(dT))
#define SrvF_IpoCurve_R32_R32(Xin,N,X,Val)                 Ifl_IntIpoCur_f32_f32((Xin),(N),(X),(Val))
#define SrvF_IpoMap_R32R32_R32(Xin,Yin,Nx,Ny,X,Y,Val)      Ifl_IntIpoMap_f32f32_f32((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvF_Max_R32(X,Y)                                  Mfl_Max_f32((X),(Y))
#define SrvF_Min_R32(X,Y)                                  Mfl_Min_f32((X),(Y))
#define SrvF_PCalc(X0,State,Kp)                            Mfl_PCalc((X0),(State),(Kp))
#define SrvF_POut_R32(State)                               Mfl_POut_f32((State))
#define SrvF_RangeLimiter_R32(X,Min,Max)                   Mfl_Limit_f32((X),(Min),(Max))
#define SrvF_SortAscR32(Array,N)                           Mfl_SortAscend_f32((Array),(N))
#define SrvF_SortDescR32(Array,N)                          Mfl_SortDescend_f32((Array),(N))
#define SrvF_SwitchHystCHD_R32_B(X,Center,DeltaHalf,State) Mfl_HystCenterHalfDelta_f32_u8((X),(Center),(DeltaHalf),(State))
#define SrvF_SwitchHystDR_R32_B(X,Delta,Rsp,State)         Mfl_HystDeltaRight_f32_u8((X),(Delta),(Rsp),(State))
#define SrvF_SwitchHystLD_R32_B(X,Lsp,Delta,State)         Mfl_HystLeftDelta_f32_u8((X),(Lsp),(Delta),(State))
#define SrvF_SwitchHystLR_R32_B(X,Lsp,Rsp,State)           Mfl_HystLeftRight_f32_u8((X),(Lsp),(Rsp),(State))
/* Special inline services */
#define SrvF_Max_R32_inline(X,Y)                           Mfl_Prv_Max_f32_Inl((X),(Y))
#define SrvF_Min_R32_inline(X,Y)                           Mfl_Prv_Min_f32_Inl((X),(Y))
#define SrvF_RangeLimiter_R32_inline(X,MIN,MAX)            Mfl_Prv_Limit_f32_Inl((X),(MIN),(MAX))


/*
 ***********************************************************************************************************************
 *
 * Mapping of Macros to Inline Functions... To Enforce parameter Type Validation.
 *
 ***********************************************************************************************************************
*/


LOCAL_INLINE void SrvF_CtrlSetLimit(SrvF_Limits_t *const Limits_cpst, real32 Min_r32, real32 Max_r32)
{
	Mfl_CtrlSetLimit((Mfl_Limits_Type* const)(void* const)(Limits_cpst),(Min_r32),(Max_r32));
}

LOCAL_INLINE void SrvF_DT1Typ1Calc(real32 X0_r32, SrvF_StateDT1Typ1_t *const State_cpst, real32 Kd_r32, real32 TeQ_r32,real32 dT_r32)
{
	Mfl_DT1Typ1Calc((X0_r32),(Mfl_StateDT1Typ1_Type* const)(void* const)(State_cpst),(Kd_r32),(TeQ_r32),(dT_r32));
}

LOCAL_INLINE real32 SrvF_DT1Typ1Out_R32(const SrvF_StateDT1Typ1_t *const State_cpcst)
{
	return( Mfl_DT1Typ1Out_f32((const Mfl_StateDT1Typ1_Type* const)(const void* const)(State_cpcst)) );
}

LOCAL_INLINE void SrvF_DT1Typ1SetState(SrvF_StateDT1Typ1_t *const State_cpst , real32 X1_r32, real32 X2_r32, real32 Y1_r32)
{
	Mfl_DT1Typ1SetState((Mfl_StateDT1Typ1_Type* const)(void* const)(State_cpst),(X1_r32),(X2_r32),(Y1_r32));
}

LOCAL_INLINE void SrvF_DT1Typ2Calc(real32 X0_r32, SrvF_StateDT1Typ2_t *const State_cpst, real32 Kd_r32, real32 TeQ_r32,
                                real32 dT_r32)
{
	Mfl_DT1Typ2Calc((X0_r32),(Mfl_StateDT1Typ2_Type* const)(void* const)(State_cpst),(Kd_r32),(TeQ_r32),(dT_r32));
}

LOCAL_INLINE real32 SrvF_DT1Typ2Out_R32(const SrvF_StateDT1Typ2_t *const State_cpcst)
{
	return ( Mfl_DT1Typ2Out_f32((const Mfl_StateDT1Typ2_Type* const)(const void* const)(State_cpcst)) );
}

LOCAL_INLINE void SrvF_DT1Typ2SetState(SrvF_StateDT1Typ2_t *const State_cpst , real32 X1_r32, real32 Y1_r32)
{
	Mfl_DT1Typ2SetState((Mfl_StateDT1Typ2_Type* const)(void* const)(State_cpst),(X1_r32),(Y1_r32));
}

LOCAL_INLINE void SrvF_ICalc(real32 X0_r32, SrvF_StateI_t *const State_cpst, real32 Ki_r32, real32 dT_r32)
{
	Mfl_ICalc((X0_r32),(Mfl_StateI_Type* const)(void* const)(State_cpst),(Ki_r32),(dT_r32));
}


LOCAL_INLINE void SrvF_ILimCalc(real32 X0_r32, SrvF_StateI_t *const State_cpst, real32 Ki_r32,
                                const SrvF_Limits_t *const Limits_cpcst, real32 dT_r32)
{
	Mfl_ILimCalc((X0_r32),(Mfl_StateI_Type* const)(void* const)(State_cpst),(Ki_r32),(const Mfl_Limits_Type* const)(const void* const)(Limits_cpcst),(dT_r32));
}


LOCAL_INLINE real32 SrvF_IOut_R32(const SrvF_StateI_t *const State_cpcst)
{
	return (Mfl_IOut_f32((const Mfl_StateI_Type* const)(const void* const)(State_cpcst)));
}


LOCAL_INLINE real32 SrvF_IpoCurveGroup_R32(const SrvF_SearchResultR32_t* const SRes_cpcst, const real32* Val_pcr32)
{
	return (Ifl_IpoCur_f32((const Ifl_DPResultF32_Type* const)(const void* const)(SRes_cpcst),(Val_pcr32)));
}


LOCAL_INLINE real32 SrvF_IpoMapGroup_R32(const SrvF_SearchResultR32_t* const SResX_cpcst, const SrvF_SearchResultR32_t* const SResY_cpcst, uint32 N_u32, const real32 *Val_pcr32)
{
	return (Ifl_IpoMap_f32((const Ifl_DPResultF32_Type* const)(const void* const)(SResX_cpcst), (const Ifl_DPResultF32_Type* const)(const void* const)(SResY_cpcst), (N_u32),(Val_pcr32)));
}


LOCAL_INLINE void SrvF_ISetState(SrvF_StateI_t *const State_cpst, real32 X1_r32, real32 Y1_r32)
{
	Mfl_ISetState((Mfl_StateI_Type* const)(void* const)(State_cpst),(X1_r32),(Y1_r32));
}


LOCAL_INLINE void SrvF_PDCalc(real32 X0_r32, SrvF_StatePD_t *const State_cpst, const SrvF_ParamPD_t *const Param_cpcst,
                                real32 dT_r32)
{
	Mfl_PDCalc((X0_r32),(Mfl_StatePD_Type* const)(void* const)(State_cpst),(const Mfl_ParamPD_Type* const)(const void* const)(Param_cpcst),(dT_r32));
}


LOCAL_INLINE real32 SrvF_PDOut_R32(const SrvF_StatePD_t *const State_cpcst)
{
	return (Mfl_PDOut_f32((const Mfl_StatePD_Type* const)(const void* const)(State_cpcst)));
}


LOCAL_INLINE void SrvF_PDSetParam (SrvF_ParamPD_t *const Param_cpst, real32 Kp_r32, real32 Tv_r32)
{
	Mfl_PDSetParam((Mfl_ParamPD_Type* const)(void* const)(Param_cpst),(Kp_r32),(Tv_r32));
}


LOCAL_INLINE void SrvF_PDSetState (SrvF_StatePD_t *const State_cpst, real32 X1_r32, real32 Y1_r32)
{
	Mfl_PDSetState((Mfl_StatePD_Type* const)(void* const)(State_cpst),(X1_r32),(Y1_r32));
}


LOCAL_INLINE void SrvF_PIDLimTyp1Calc(real32 X0_r32, SrvF_StatePID_t *const State_cpst, const SrvF_ParamPID_t *const Param_cpcst,
                                const SrvF_Limits_t *const Limits_cpcst, real32 dT_r32)
{
	Mfl_PIDTyp1LimCalc((X0_r32),(Mfl_StatePID_Type* const)(void* const)(State_cpst),(const Mfl_ParamPID_Type* const)(const void* const)(Param_cpcst),(const Mfl_Limits_Type* const)(const void* const)(Limits_cpcst),(dT_r32));
}


LOCAL_INLINE void SrvF_PIDLimTyp2Calc(real32 X0_r32, SrvF_StatePID_t *const State_cpst, const SrvF_ParamPID_t *const Param_cpcst,
                                const SrvF_Limits_t *const Limits_cpcst, real32 dT_r32)
{
	Mfl_PIDTyp2LimCalc((X0_r32),(Mfl_StatePID_Type* const)(void* const)(State_cpst),(const Mfl_ParamPID_Type* const)(const void* const)(Param_cpcst),(const Mfl_Limits_Type* const)(const void* const)(Limits_cpcst),(dT_r32));
}


LOCAL_INLINE real32 SrvF_PIDOut_R32(const SrvF_StatePID_t *const State_cpcst)
{
	return(Mfl_PIDOut_f32((const Mfl_StatePID_Type* const)(const void* const)(State_cpcst)));
}


LOCAL_INLINE void SrvF_PIDSetParam(SrvF_ParamPID_t *const Param_cpst, real32 Kp_r32, real32 Tv_r32, real32 Tn_r32)
{
	Mfl_PIDSetParam((Mfl_ParamPID_Type* const)(void* const)(Param_cpst),(Kp_r32),(Tv_r32),(Tn_r32));
}


LOCAL_INLINE void SrvF_PIDSetState(SrvF_StatePID_t *const State_cpst, real32 X1_r32, real32 X2_r32, real32 Y1_r32)
{
	Mfl_PIDSetState((Mfl_StatePID_Type* const)(void* const)(State_cpst),(X1_r32),(X2_r32),(Y1_r32));
}


LOCAL_INLINE void SrvF_PIDTyp1Calc(real32 X0_r32, SrvF_StatePID_t *const State_cpst, const SrvF_ParamPID_t *const Param_cpcst,
                                real32 dT_r32)
{
	Mfl_PIDTyp1Calc((X0_r32),(Mfl_StatePID_Type* const)(void* const)(State_cpst),(const Mfl_ParamPID_Type* const)(const void* const)(Param_cpcst),(dT_r32));
}


LOCAL_INLINE void SrvF_PIDTyp2Calc(real32 X0_r32, SrvF_StatePID_t *const State_cpst, const SrvF_ParamPID_t *const Param_cpcst,
                                real32 dT_r32)
{
	Mfl_PIDTyp2Calc((X0_r32),(Mfl_StatePID_Type* const)(void* const)(State_cpst),(const Mfl_ParamPID_Type* const)(const void* const)(Param_cpcst),(dT_r32));
}


LOCAL_INLINE void SrvF_PILimTyp1Calc (real32 X0_r32, SrvF_StatePI_t *const State_cpst, const SrvF_ParamPI_t *const Param_cpcst,
                                const SrvF_Limits_t *const Limits_cpcst, real32 dT_r32)
{
	Mfl_PITyp1LimCalc((X0_r32),(Mfl_StatePI_Type* const)(void* const)(State_cpst),(const Mfl_ParamPI_Type* const)(const void* const)(Param_cpcst),(const Mfl_Limits_Type* const)(const void* const)(Limits_cpcst),(dT_r32));
}


LOCAL_INLINE void SrvF_PILimTyp2Calc (real32 X0_r32, SrvF_StatePI_t *const State_cpst, const SrvF_ParamPI_t *const Param_cpcst,
                                const SrvF_Limits_t *const Limits_cpcst, real32 dT_r32)
{
	Mfl_PITyp2LimCalc((X0_r32),(Mfl_StatePI_Type* const)(void* const)(State_cpst),(const Mfl_ParamPI_Type* const)(const void* const)(Param_cpcst),(const Mfl_Limits_Type* const)(const void* const)(Limits_cpcst),(dT_r32));
}


LOCAL_INLINE real32 SrvF_PIOut_R32(const SrvF_StatePI_t *const State_cpcst)
{
	return (Mfl_PIOut_f32((const Mfl_StatePI_Type* const)(const void* const)(State_cpcst)));
}


LOCAL_INLINE void SrvF_PISetParam (SrvF_ParamPI_t *const Param_cpst, real32 Kp_r32, real32 Tn_r32)
{
	Mfl_PISetParam((Mfl_ParamPI_Type* const)(void* const)(Param_cpst),(Kp_r32),(Tn_r32));
}


LOCAL_INLINE void SrvF_PISetState(SrvF_StatePI_t *const State_cpst, real32 X1_r32, real32 Y1_r32)
{
	Mfl_PISetState((Mfl_StatePI_Type* const)(void* const)(State_cpst),(X1_r32),(Y1_r32));
}


LOCAL_INLINE void SrvF_PITyp1Calc(real32 X0_r32, SrvF_StatePI_t *const State_cpst, const SrvF_ParamPI_t *const Param_cpcst,
                                real32 dT_r32)
{
	Mfl_PITyp1Calc((X0_r32),(Mfl_StatePI_Type* const)(void* const)(State_cpst),(const Mfl_ParamPI_Type* const)(const void* const)(Param_cpcst),(dT_r32));
}


LOCAL_INLINE void SrvF_PITyp2Calc(real32 X0_r32, SrvF_StatePI_t *const State_cpst, const SrvF_ParamPI_t *const Param_cpcst,
                                real32 dT_r32)
{
	Mfl_PITyp2Calc((X0_r32),(Mfl_StatePI_Type* const)(void* const)(State_cpst),(const Mfl_ParamPI_Type* const)(const void* const)(Param_cpcst),(dT_r32));
}


LOCAL_INLINE void SrvF_PT1Calc(real32 X0_r32, SrvF_StatePT1_t *const State_cpst, real32 Kp_r32, real32 TeQ_r32)
{
	Mfl_PT1Calc((X0_r32),(Mfl_StatePT1_Type* const)(void* const)(State_cpst),(Kp_r32),(TeQ_r32));
}


LOCAL_INLINE real32 SrvF_PT1Out_R32(const SrvF_StatePT1_t *const State_cpcst)
{
	return (Mfl_PT1Out_f32((const Mfl_StatePT1_Type* const)(const void* const)(State_cpcst)));
}


LOCAL_INLINE void SrvF_PT1SetState(SrvF_StatePT1_t *const State_cpst, real32 X1_r32, real32 Y1_r32)
{
	Mfl_PT1SetState((Mfl_StatePT1_Type* const)(void* const)(State_cpst),(X1_r32),(Y1_r32));
}


LOCAL_INLINE void SrvF_RampCalc(real32 X_r32, SrvF_StateRamp_t * const State_cpst,
                              const SrvF_ParamRamp_t * const Param_cpcst, real32 dT_r32)
{
	Mfl_RampCalc((X_r32),(Mfl_StateRamp_Type* const)(void* const)(State_cpst),(const Mfl_ParamRamp_Type* const)(const void* const)(Param_cpcst),(dT_r32));
}


LOCAL_INLINE void SrvF_RampCalcJump(real32 X_r32, SrvF_StateRamp_t * const State_cpst)
{
	Mfl_RampCalcJump((X_r32),(Mfl_StateRamp_Type* const)(void* const)(State_cpst));
}


LOCAL_INLINE real32 SrvF_RampCalcSwitch_R32(real32 Xa_r32, real32 Xb_r32, bool Switch_b,
                                          SrvF_StateRamp_t * const State_cpst)
{
	return(Mfl_RampCalcSwitch_f32((Xa_r32),(Xb_r32),(Switch_b),(Mfl_StateRamp_Type* const)(void* const)(State_cpst)));
}


LOCAL_INLINE bool SrvF_RampCheckActivity(SrvF_StateRamp_t * const State_cpst)
{
	return(Mfl_RampCheckActivity((Mfl_StateRamp_Type* const)(void* const)(State_cpst)));
}


LOCAL_INLINE bool SrvF_RampGetSwitchPos(SrvF_StateRamp_t * const State_cpst)
{
	return(Mfl_RampGetSwitchPos((Mfl_StateRamp_Type* const)(void* const)(State_cpst)));
}


LOCAL_INLINE void SrvF_RampInitState(SrvF_StateRamp_t * const State_cpst, real32 Val_r32)
{
	Mfl_RampInitState((Mfl_StateRamp_Type* const)(void* const)(State_cpst),(Val_r32));
}


LOCAL_INLINE real32 SrvF_RampOut_R32(const SrvF_StateRamp_t * const State_cpst)
{
	return (Mfl_RampOut_f32((const Mfl_StateRamp_Type* const)(const void* const)(State_cpst)));
}


LOCAL_INLINE void SrvF_RampSetParam(SrvF_ParamRamp_t * const Param_pcst, real32 SlopeValPos_r32, real32 SlopeValNeg_r32)
{
	Mfl_RampSetParam((Mfl_ParamRamp_Type* const)(void* const)(Param_pcst),(SlopeValPos_r32),(SlopeValNeg_r32));
}


LOCAL_INLINE void SrvF_SearchDistr_R32(SrvF_SearchResultR32_t* const SResX_cpst, real32 Xin_r32, uint32 N_u32, const real32* X_pcr32)
{
	Ifl_DPSearch_f32((Ifl_DPResultF32_Type* const)(void* const)(SResX_cpst),(Xin_r32),(N_u32),(X_pcr32));
}


LOCAL_INLINE real32 SrvF_ArrayAverage_R32U32_R32(real32* Array_pr32, uint32 Count_u32)
{
   return(Mfl_ArrayAverage_f32_f32(Array_pr32, Count_u32));
}

/* _SRVF_AUTOSAR_H */
#endif

