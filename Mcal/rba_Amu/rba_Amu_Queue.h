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
 * \rba_comp rba_Amu_Queue
 *  @{
 */

#ifndef RBA_AMU_QUEUE_H
#define RBA_AMU_QUEUE_H
#include "rba_Amu.h"
#include "rba_Amu_Prv_Types.h"


// extern declarations are only present if Amu is configured
#if (RBA_AMU_CFG_USED == STD_ON)


#define RBA_AMU_ABS_MAX_TEMP_REGISTERS                  5
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)




/*
 ***********************************************************************************************************************
 * Extern declarations
 ***********************************************************************************************************************
*/
#define RBA_AMU_START_SCTN_CODE_SLOW
#include "rba_Amu_MemMap.h"

extern void rba_Amu_Prv_Queue_Init(void);

#define RBA_AMU_STOP_SCTN_CODE_SLOW
#include "rba_Amu_MemMap.h"


#define RBA_AMU_START_SCTN_CODE_FAST
#include "rba_Amu_MemMap.h"


extern void rba_Amu_Prv_Queue_PrepareNextQueueData( rba_Amu_Prv_QueueEntry_tst  *xQueueEntry_pst );
extern void rba_Amu_Prv_Queue_PrepareInputVector( rba_Amu_Prv_QueueEntry_tst  *xQueueEntry_pst );
extern rba_Amu_Prv_ModelCalc_tst* rba_Amu_Prv_Queue_FindHighestPriorityQueueEntry( void );
extern rba_Amu_Prv_QueueEntry_tst* rba_Amu_Prv_Queue_GetQueueEntry( uint8 idxQueue_u8 );
extern void rba_Amu_Prv_Queue_InitEntry(rba_Amu_Prv_QueueEntry_tst *xQueueEntry_pst );


extern void rba_Amu_Prv_Queue_InitModelCalculation(rba_Amu_Prv_Model_tst *rba_Amu_Model_pst,
                                                   rba_Amu_Prv_ModelCalc_tst *ModelCalc_pst,
                                                   const float32* inputVector_pu32,
                                                   uint8 nrInpuctVectors_u8);

extern boolean rba_Amu_Prv_Queue_AddModel(rba_Amu_Prv_Model_tst *rba_Amu_Model_pst,
                                          float32 *inputVector_pu32,
                                          uint8 nrInpuctVectors_u8,
                                          float32* resultVect_pf32);



#define RBA_AMU_STOP_SCTN_CODE_FAST
#include "rba_Amu_MemMap.h"


#define RBA_AMU_START_RAM1_CLEARED_UNSPECIFIED
#include "rba_Amu_MemMap.h"
extern rba_Amu_Prv_QueueEntry_tst rba_Amu_Queue_ast[RBA_AMU_CFG_LAST_MODEL_NUMBER];
#define RBA_AMU_STOP_RAM1_CLEARED_UNSPECIFIED
#include "rba_Amu_MemMap.h"

#endif //(RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
#endif //(RBA_AMU_CFG_USED == STD_ON)
#endif //(RBA_AMU_QUEUE_H)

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
