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

#ifndef _DEVLIB_TRANSSTAGE_PUB_H
#define _DEVLIB_TRANSSTAGE_PUB_H

/*
 ***************************************************************************************************
 * macros
 ***************************************************************************************************
 */

#define TEMP_DEFECT  0x01
#define FINAL_DEFECT 0x00

#define DEVLIB_HEALING_RAMP_DESIRED_BP     0x01   /* healing ramp is desired                      */
#define DEVLIB_HEALING_RAMP_ACTIVE_BP      0x02   /* healing ramp is active                       */
#define DEVLIB_DEFECT_RAMP_COMPLETED_BP    0x03   /* defect ramp already completed                */
#define DEVLIB_DEFECT_RAMP_ACTIVE_BP       0x04   /* defect ramp is active                        */

#define DEVLIB_SENSVAL_MODE                0x00   /* sensed value as the replacement value        */
#define DEVLIB_FRZVAL_MODE                 0x01   /* frozen value as the replacement value        */
#define DEVLIB_JMPVAL_MODE                 0x02   /* jump to the replacememt value                */
#define DEVLIB_RMPVAL_MODE                 0x04   /* ramp to the replacement value                */

/*
 ***************************************************************************************************
 * typedef for interface function DevLib_TransStage() supporting 16-bit sensed value
 ***************************************************************************************************
 */

typedef struct
{
    sint16 OldVal;      /* last valid value supported by sint16                                   */
    uint8  StateVal;    /* status of the previous errors                                          */
} DevLib_TransStageState;

typedef struct
{
    sint16 InVal;       /* sensed value supported by sint16                                       */
    sint16 ModVal;      /* model value supported by sint16                                        */
    uint8  stSig;       /* signal status                                                          */
    uint8  stErr;       /* status of the errors                                                   */
} DevLib_TransStageInput;

typedef struct
{
    sint16  Dfl_C;       /* fixed replacement value supported by sint16                           */
    uint8   stSensId_C;  /* Sensor Id word                                                        */
} DevLib_TransStagePar;

/*
 ***************************************************************************************************
 * typedef for interface function DevLib_TransStage_r32() supporting 32-bit sensed value
 ***************************************************************************************************
 */
typedef struct
{
    real32 OldVal_r32;      /* last valid value supported by real32                               */
    uint8  StateVal;        /* status of the previous errors                                      */
} DevLib_TransStageState_r32;

typedef struct
{
    real32 InVal_r32;       /* sensed value supported by real32                                   */
    real32 ModVal_r32;      /* model value supported by real32                                    */
    uint8  stSig;           /* signal status                                                      */
    uint8  stErr;           /* status of the errors                                               */
} DevLib_TransStageInput_r32;

typedef struct
{
    real32  Dfl_r32_C;       /* fixed replacement value supported by real32                       */
    uint8   stSensId_C;      /* Sensor Id word                                                    */
} DevLib_TransStagePar_r32;

/*
 ***************************************************************************************************
 * Prototype for integer function DevLib_TranStage() supporting 16-bit sensed value
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__devlib__HighSpeed__START
sint16 DevLib_TransStage( DevLib_TransStageState     *State,
                          DevLib_TransStageInput     *InStruct,
                          const DevLib_TransStagePar *ParStruct,
                          const SrvX_RampParam_t     *RampStruct,
                          sint32                      T0
                        );

__PRAGMA_USE__CODE__devlib__HighSpeed__END

/*
 ***************************************************************************************************
 * Prototype for interface function DevLib_TransStage_r32() supporting 32-bit sensed value 
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__devlib__HighSpeed__START
real32 DevLib_TransStage_r32( DevLib_TransStageState_r32      *State_pr32,
                              DevLib_TransStageInput_r32      *InStruct_pr32,
                              const DevLib_TransStagePar_r32  *ParStruct_pcr32,
                              const SrvF_RampParam_t          *RampStruct_pcr32,
                              real32                           T0
                            );

__PRAGMA_USE__CODE__devlib__HighSpeed__END

#endif
