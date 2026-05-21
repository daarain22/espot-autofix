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

/*!
 * \rba_comp rba_Amu_Prv_ModelParser
 *  @{
 */

#ifndef RBA_AMU_PRV_MODELPARSER
#define RBA_AMU_PRV_MODELPARSER

//#include "rba_Amu.h"

#include "rba_Amu_Cfg.h"
#include "rba_Amu_Cfg_Prv.h"
#include "rba_Amu_Prv_Types.h"


#define RBA_AMU_PRV_MODELPARSER_DATAFORMAT                                  (3)
#define RBA_AMU_PRV_MODELPARSER_MINMAXMEAN                                  (3)
#define RBA_AMU_PRV_MODELPARSER_P1_P2_L                                     (3)
#define RBA_AMU_PRV_MODELPARSER_MIN_MAX                                     (2)
#define RBA_AMU_PRV_MODELPARSER_MIN_MEAN_OFFSET                             (1)
#define RBA_AMU_PRV_MODELPARSER_OFFSET_META_INFO_BEGIN                      (3)
#define RBA_AMU_PRV_MODELPARSER_OFFSET_MIN_BEGIN                            (4)
#define RBA_AMU_PRV_MODELPARSER_OFFSET_BASISMODEL_STATIC_LENGTH_BEGIN       (6)
#define RBA_AMU_PRV_MODELPARSER_OFFSET_ERRORMODEL_STATIC_LENGTH_BEGIN       (3)


//! \brief Data type used to access the meta information of the AMU data.
typedef struct                                  /* meta data  */
{
  uint8   nrVersionDataFormat_u8;
  uint8   nrMaschinentyp_u8;
  uint8   nrSubmodels_u8;
  uint8   nrDimensions_u8;
} rba_Amu_Prv_ModelParser_ModelMetaData_tst;



//! \brief Data type used to access the parameter with static length of AMU data.
typedef struct                                  /* basis model data  */
{
  uint8   ModelType_u8;
  uint8   Exponent_u8;
  uint16  nrTrainingPoints_u16;
} rba_Amu_Prv_ModelParser_ModelBaseData_tst;



// extern declarations are only present if Amu is configured
#if (RBA_AMU_CFG_USED == STD_ON)

#define RBA_AMU_START_SCTN_CODE_SLOW
#include "rba_Amu_MemMap.h"
void rba_Amu_Prv_ModelParser_InitAmuModel( const rba_Amu_Cfg_ModelRef_tst     *rba_Amu_Cfg_ModelRef_pst,
                                           uint8                               idx_u8);

extern void rba_Amu_Prv_ModelParser_CalculateAmuDataSize( rba_Amu_Prv_Model_tst *xModel_pst );
extern void rba_Amu_Prv_ModelParser_CheckModelDataSize(rba_Amu_Prv_Model_tst *xModel_pst );
void rba_Amu_Prv_ModelParser_ParseMetaData( rba_Amu_Prv_Model_tst *xModel_pst);
void rba_Amu_Prv_ModelParser_ModelParameterStaticLength(rba_Amu_Prv_Model_tst *xModel_pst,
                                                        uint16 indexReferenzIndexBasisModell_u16 );
void rba_Amu_Prv_ModelParser_ParseModelDataVariableLength(rba_Amu_Prv_Model_tst *xModel_pst,
                                                          uint16 idxCoefficientMatrixStart_u16 );
void rba_Amu_Prv_ModelParser_ParseModelParameterVariableLength(rba_Amu_Prv_Model_tst *xModel_pst,
                                                               uint16 idxExponentialScaling_u16 );
void rba_Amu_Prv_ModelParser_ParseModelParameterExponentialScalingGradients(rba_Amu_Prv_Model_tst *xModel_pst,
                                                                            uint16 idxExponentialScalingGradients_u16 );

#define RBA_AMU_STOP_SCTN_CODE_SLOW
#include "rba_Amu_MemMap.h"


#endif //(RBA_AMU_CFG_USED == STD_ON)

#endif //(RBA_AMU_PRV_MODELPARSER)

/*! @} */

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
