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

#ifndef _SRVF_ADAPTER_H
#define _SRVF_ADAPTER_H


/*********************************************************************************************************************/
/*********************************************************************************************************************/
/* Old DS specific services ******************************************************************************************/
/*********************************************************************************************************************/
/*********************************************************************************************************************/


/* Include of other old DS/GS specific implementations */
#include "srvf_dt1.h"
#include "srvf_dt1win.h"
#include "srvf_iwin.h"
#include "srvf_pwin.h"
#include "srvf_piwin.h"
#include "srvf_pdt1.h"
#include "srvf_pdt1win.h"
#include "srvf_pt1.h"
#include "srvf_ramp.h"
#include "srvf_rampswitch.h"

/* Parameter struct for Hysteresis. */
typedef struct
{
    real32 XLow;        /**< Lower threshold                                                      */
    real32 XHigh;       /**< Upper threshold                                                      */
    real32 YLow;        /**< Output value for lower threshold                                     */
    real32 YHigh;       /**< Output value for upper threshold                                     */
} SrvF_HysteresisParam_t;

/* Other types */
typedef struct
{
    uint32 xSize;
    real32 xzData[1];
} fCurve;

typedef struct
{
    uint32 xSize;
    uint32 ySize;
    real32 xyzData[1];
} fMap;

typedef struct
{
    uint32 index;
    real32 ratio;
} fSstIdx;

#ifndef __ASW_NAMES__
/** define structure type according to CORE naming convention for internal use */

    /** Type for keeping search result                                                                */
    typedef struct
    {
        sint32 Index;            /**< Index of distribution entry right before search value           */
        real32 Ratio;            /**< Ration between the two distribution entries                     */
    } SrvF_SearchResult_t;

    /** Curve structure (minimum size => don't use for declaring curve data!!)                        */
    typedef struct
    {
        sint32 XSize;        /**< Number of entries                                                   */
        real32 XZData[1];    /**< Pointer to distribution and data array                              */
    } SrvF_Curve_t;

    /** Map structure (minimum size => don't use for declaring map data!!)                            */
    typedef struct
    {
        sint32 XSize;        /**< Number of entries in X direction                                    */
        sint32 YSize;        /**< Number of entries in X direction                                    */
        real32 XYZData[1];  /**< Pointer to distribution and data array                               */
    } SrvF_Map_t;

#else
/** define structure type according to ASW naming convention */

    /** Type for keeping search result                                                                */
    typedef struct
    {
        sint32 Index_C;          /**< Index of distribution entry right before search value           */
        real32 Ratio_C;          /**< Ration between the two distribution entries                     */
    } SrvF_SearchResult_t;

    /** Curve structure (minimum size => don't use for declaring curve data!!)                        */
    typedef struct
    {
        sint32 XSize_C;        /**< Number of entries                                                 */
        real32 XZData_CUR[1];    /**< Pointer to distribution and data array                          */
    } SrvF_Curve_t;

    /** Map structure (minimum size => don't use for declaring map data!!)                            */
    typedef struct
    {
        sint32 XSize_C;        /**< Number of entries in X direction                                  */
        sint32 YSize_C;        /**< Number of entries in X direction                                  */
        real32 XYZData_MAP[1];  /**< Pointer to distribution and data array                           */
    } SrvF_Map_t;

/*__ASW_NAMES__*/
#endif

/**
 ***************************************************************************************************
 * Absolute function.
 * Return the absolute value of the given parameter X.
 *
 * \param           X Input value
 * \return          Returns the absolute value of X.
 * \retval          (-X) if X is less than zero.
 * \retval          (X) if X is greater then zero.
 ***************************************************************************************************
 */
#define  SrvF_Abs(X)                                    SrvF_Abs_R32((X))


/* old hysteresis */
#define Srvf_Hysteresis(X, Par, State) \
        (SrvF_SwitchHystLR_R32_B((X), (Par)->XLow, (Par)->XHigh, (State)) ? (Par)->YHigh : (Par)->YLow)
#define Srvf_Hysteresis_Delta_RSP(X, Delta, Rsp, State)             SrvF_SwitchHystDR_R32_B((X), (Delta), (Rsp), (State))
#define Srvf_Hysteresis_LSP_Delta(X, Lsp, Delta, State)             SrvF_SwitchHystLD_R32_B((X), (Lsp), (Delta), (State))
#define Srvf_Hysteresis_MSP_DeltaHalf(X, Msp, DeltaHalf, State)     SrvF_SwitchHystCHD_R32_B((X), (Msp), (DeltaHalf), (State))
#define SrvF_Hysteresis_LSP_RSP(X, Lsp, Rsp, State)                 SrvF_SwitchHystLR_R32_B((X), (Lsp), (Rsp), (State))

__PRAGMA_USE__CODE__srv__HighSpeed__START
extern real32 SrvF_Accumulator(real32 X, real32 Min, real32 Max, real32 *Memory);
extern real32 SrvF_Exp(real32 X);
extern real32 SrvF_Sint64ToReal32(sint64 Var_s64);
extern real32 SrvF_Uint64ToReal32(uint64 Var_u64);
extern real32 SrvF_InitSin(real32 X_r32);
extern real32 SrvF_SinRough_R32(real32 X_r32);
extern real32 SrvF_Sin_R32(real32 X_r32);
extern real32 SrvF_InitCos(real32 X_r32);
extern real32 SrvF_CosRough_R32(real32 X_r32);
extern real32 SrvF_Cos_R32(real32 X_r32);
extern real32 SrvF_Arctan2_R32(real32 X1_r32, real32 X2_r32);
extern real32 SrvF_Sqrt(real32 X);
extern real32 SrvF_SqrtPrec_R32(real32 X);
__PRAGMA_USE__CODE__srv__HighSpeed__END


/*********************************************************************************************************************/
/*********************************************************************************************************************/
/* Old GS specific services ******************************************************************************************/
/*********************************************************************************************************************/
/*********************************************************************************************************************/

/* old hysteresis */
#define Hysteresis_Delta_RSP_R32(hysterese, x, delta, rsp)          SrvF_SwitchHystDR_R32_B((x),(delta),(rsp),(hysterese))
#define Hysteresis_LSP_Delta_R32(hysterese, x, lsp, delta)          SrvF_SwitchHystLD_R32_B((x),(lsp),(delta),(hysterese))
#define Hysteresis_LSP_RSP_R32(hysterese, x, lsp, rsp)              SrvF_SwitchHystLR_R32_B((x),(lsp),(rsp),(hysterese))
#define Hysteresis_MSP_DeltaHalf_R32(hysterese, x, msp, deltaHalf)  SrvF_SwitchHystCHD_R32_B((x),(msp),(deltaHalf),(hysterese))

/* old limiter */
#define Limiter_R32(mn, x, mx)                                      SrvF_RangeLimiter_R32((x),(mn),(mx))

/* old negation */
#define neg_r32_r32(x) (-(x))
#define neg_r64_r32(x) (((x) > MAXREAL32) ? (MINREAL32) : (((x) < MINREAL32) ? (MAXREAL32) : (-((real32)(x)))))
#define neg_r32_r64(x) (-((real64)(x)))
#define neg_r64_r64(x) (-(x))

extern real32 Accumulator_R32(real32 *memory, real32 in, real32 mn, real32 mx);
extern real32 IntegratorK_R32(real32 *memory, real32 in, real32 K);
extern real32 IntegratorKLimited_R32(real32 *memory, real32 in, real32 K, real32 mn, real32 mx);
extern real32 IntegratorT_R32(real32 *memory, real32 in, real32 T);
extern real32 IntegratorTLimited_R32(real32 *memory, real32 in, real32 T, real32 mn, real32 mx);
extern real32 LowPassK_R32(real32 *memory, real32 in, real32 K);
extern real32 LowPassT_R32(real32 *memory, real32 in, real32 T);
extern real32 Median5_R32(const real32 *array);
extern uint8 SrvF_RealValueClassify_U8(real32 X_r32);


/* _SRVF_ADAPTER_H */
#endif
