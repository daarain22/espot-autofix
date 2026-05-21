/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef RBA_AMU_CFG_PRV_H
#define RBA_AMU_CFG_PRV_H

#include "rba_Amu_Cfg.h"


#if (RBA_AMU_CFG_USED == STD_ON)


//! \brief Data type used to set calculation speed.
typedef enum
{
    RBA_AMU_CALCSPEED_FULL_E  = 0,
    RBA_AMU_CALCSPEED_HALF_E,
    RBA_AMU_CALCSPEED_QUARTER_E,
    RBA_AMU_CALCSPEED_ONE_8TH_E
} rba_Amu_CalcSpeed_ten;

typedef struct
{
    const uint8                     Gradients_u8;
    const uint32                    ModelPriority_u32;
    const uint8                     maxInputVectors_u8;
    float32*    const              calcResultBuffer_pf32;
    uint32*     const              calcStateBuffer_u32;
} rba_Amu_Cfg_ModelCalcRef_tst;

//! \brief This data type is used to store a model configuration.
typedef struct
{
    const void*                 modelData_pv;
    uint16                      modelSize_u16;
    uint16                      modelTimeout_u16;
    uint32                      modelCalculationPriority_u32; // TODO: Remove
    uint8                       amuInstance_u8;
    rba_Amu_CalcSpeed_ten       stCalculationSpeed_en;
    boolean                     modelInRam_b;
    uint8                       Cnt_u8;
} rba_Amu_Cfg_ModelRef_tst;

//! \brief The configuration parameters of the rba_Amu.
struct rba_Amu_ConfigType
{
    uint8                                    numberOfModels_u8;
    const rba_Amu_Cfg_ModelRef_tst*          modelRefTbl_pcst;
} ;


extern const rba_Amu_Cfg_ModelCalcRef_tst rba_Amu_ModelCalcIndex_acst[RBA_AMU_CFG_LAST_MODEL_CALCULATION_NUMBER];

#endif

#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
