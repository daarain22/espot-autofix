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

#ifndef _SRVX_CONTROLLER_H
#define _SRVX_CONTROLLER_H

/*
 ***********************************************************************************************************************
 * List of functions
 *
 * SrvX_PCalc
 *
 * SrvX_PT1Calc
 *
 * SrvX_DT1Typ1Calc
 *
 * SrvX_DT1Typ2Calc
 *
 * SrvX_PDCalc
 *
 * SrvX_ICalc           SrvX_ILimCalc
 *
 * SrvX_PITyp1Calc      SrvX_PILimTyp1Calc
 * SrvX_PITyp2Calc      SrvX_PILimTyp2Calc
 *
 * SrvX_PIDTyp1Calc     SrvX_PIDLimTyp1Calc
 * SrvX_PIDTyp2Calc     SrvX_PIDLimTyp2Calc
 *
 ***********************************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Constants used for the Conrollers
 ***************************************************************************************************
 */

 /* Special data types limits for controller */
#define MINS16SHL16 MINSINT32 /* MINSINT16, (SH)ifted (L)eft by (16) positions */
/* Normally this is 0x80000000, but creates MISRA warnings */
/* MINSINT32 is a MISRA conform definition of 0x80000000 */
#define MAXS16SHL16 (0x7FFF0000L) /* MAXSINT16, (SH)ifted (L)eft by (16) positions */
#define MAXS8SHL16  (0x007F0000L) /* MAXSINT8, (SH)ifted (L)eft by (16) positions */
/* MINSINT8, (SH)ifted (L)eft by (16) positions */
#define MINS8SHL16 (-(MAXS8SHL16) - 0x10000L) /* = 0xFF800000 */


/*
 ***************************************************************************************************
 * Type definitions : Auxiliary structures
 ***************************************************************************************************
 */

typedef struct
{
    sint32 Min_C;
    sint32 Max_C;
}SrvX_Limits_t;

/*
 ***************************************************************************************************
 * Type definitions : State  structures
 ***************************************************************************************************
 */

typedef struct
{
    sint32 X1;
    sint32 Y1;
}SrvX_StatePT1_t;

typedef struct
{
    sint32 X1;
    sint32 X2;
    sint32 Y1;
}SrvX_StateDT1Typ1_t;

typedef struct
{
    sint32 X1;
    sint32 Y1;
}SrvX_StateDT1Typ2_t;

typedef struct
{
    sint32 X1;
    sint32 Y1;
}SrvX_StatePD_t;

typedef struct
{
    sint32 X1;
    sint32 Y1;
}SrvX_StateI_t;

typedef struct
{
    sint32 X1;
    sint32 Y1;
}SrvX_StatePI_t;

typedef struct
{
    sint32 X1;
    sint32 X2;
    sint32 Y1;
}SrvX_StatePID_t;

/*
 ***************************************************************************************************
 * Type definitions : Param  structures
 ***************************************************************************************************
 */

typedef struct
{
    sint32 Kp_C;
    sint32 Tv_C;
}SrvX_ParamPD_t;

typedef struct
{
    sint32 Kp_C;
    sint32 Tn_C;
}SrvX_ParamPI_t;

typedef struct
{
    sint32 Kp_C;
    sint32 Tv_C;
    sint32 Tn_C;
}
SrvX_ParamPID_t;


/*
 ***************************************************************************************************
 * Configurable declarations
 ***************************************************************************************************
 */
/* SRVX_CALCTEQ_S32_LOCATION ******************************************************************************************/
#if (SRVX_CALCTEQ_S32_LOCATION == SRVX_LOCATION_CACHED)

    extern sint32 SrvX_CalcTeQ_S32(sint32 T1rec_s32, sint32 dT_s32);

#elif (SRVX_CALCTEQ_S32_LOCATION == SRVX_LOCATION_INLINE)

    #define SrvX_CalcTeQ_S32 SrvX_CalcTeQ_S32_inline

#elif (SRVX_CALCTEQ_S32_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvX_CalcTeQ_S32(sint32 T1rec_s32, sint32 dT_s32));

#else
    #error >>>> 'Configuration for SrvX_CalcTeQ_S32 is not supported'

/* SRVX_CALCTEQ_S32_LOCATION */
#endif



/* _SRVX_CONTROLLER_H */
#endif
