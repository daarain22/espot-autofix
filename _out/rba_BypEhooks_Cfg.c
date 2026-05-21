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
</RBHead>*/


/**
 ***************************************************************************************************
 * \moduledescription
 *              rba_BypEhooks_Cfg.c: processes of rba_BypEhooks
 *
 * \scope           INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_Byp.h"
#include "rba_Byp_rba_BypEhooks.h"

#if(RBA_BYP_EHOOKS_ENABLE != 0)
#include "rba_Memlay.h"
#endif

#include "rba_BypEhooks_Prv_Cfg.h"
#include "rba_BypEhooks_Prv.h"

#if(RBA_BYP_EHOOKS_ENABLE != 0)


/*
 *********************************************************************
 * Defines
 *********************************************************************
 */


/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */

/* BypEhooks_Container_tst is a function pointer to a function with paramter uint32 and result void */
// typedef void (*BypEhooks_Container_tst)(uint32  value_u32);


/*
 *********************************************************************
 * Variables
 *********************************************************************
 */


/*****************************************************/
/* Reserve Vectors in dSerap vector table            */
/*****************************************************/


#define  RBA_BYP_START_SEC_PTAVECT_32
#include RBA_BYP_MEMMAP_H
/* shall be located at the end of pta-vectortable */
const uint32* const rba_BypEhooks_PtaVectEntries_cpcau32[RBA_BYPEHOOKS_NUM_DSERAP_VECTORS] =
    {

    };
#define  RBA_BYP_STOP_SEC_PTAVECT_32
#include RBA_BYP_MEMMAP_H


/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"





#if (RBA_BYP_ENABLE != 0)
/**
 ***************************************************************************************************
 * rba_BypEhooks_Dummy_Proc() - Dummy function is never called. Ensure, that all bypass functions are linked
 *
 * This function is never called.
 * Ehooks can create external bypass hooks. therefore it is required that all replacing and adding
 * bypass functions (e.g. rba_BypDrv_Adds8, ... ) are linked, even if they are not used.
 *
 * \param   none
 * \return  none
 * \retval
 ***************************************************************************************************
 */
void rba_BypEhooks_Dummy_Proc(void)
{
    uint32  dummy_u32;
    float32 dummy_f32;

    dummy_u32 = 0;
    dummy_f32 = (float32)0;

    dummy_u32 = rba_BypEhooks_isModified();

    dummy_u32 = (uint32) rba_BypDrv_Adds8  ( (sint8)   dummy_u32, 0, 0
                                             #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                             ,NULL_PTR
                                             #endif
                                             #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                             , 0uL
                                             #endif
                                           );

    dummy_u32 = (uint32) rba_BypDrv_Addu8  ((uint8)   dummy_u32, 0, 0
                                             #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                             ,NULL_PTR
                                             #endif
                                             #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                             , 0uL
                                             #endif
                                           );

    dummy_u32 = (uint32) rba_BypDrv_Adds16 ((sint16)  dummy_u32, 0, 0
                                             #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                             ,NULL_PTR
                                             #endif
                                             #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                             , 0uL
                                             #endif
                                           );

    dummy_u32 = (uint32) rba_BypDrv_Addu16 ((uint16)  dummy_u32, 0, 0
                                             #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                             ,NULL_PTR
                                             #endif
                                             #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                             , 0uL
                                             #endif
                                           );

    dummy_u32 = (uint32) rba_BypDrv_Adds32 ((sint32)  dummy_u32, 0, 0
                                             #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                             ,NULL_PTR
                                             #endif
                                             #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                             , 0uL
                                             #endif
                                           );

    dummy_f32 =          rba_BypDrv_Addf32 (dummy_f32, (float32)0, (float32)0
                                             #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                             ,NULL_PTR
                                             #endif
                                             #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                             , 0uL
                                             #endif
                                           );

    dummy_u32 = (uint32) rba_BypDrv_Read8  ((uint8)   dummy_u32
                                             #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                             ,NULL_PTR
                                             #endif
                                             #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                             , 0uL
                                             #endif
                                           );

    dummy_u32 = (uint32) rba_BypDrv_Read16 ((uint16)  dummy_u32
                                             #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                             ,NULL_PTR
                                             #endif
                                             #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                             , 0uL
                                             #endif
                                           );

    dummy_u32 = (uint32) rba_BypDrv_Read32 (          dummy_u32
                                             #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                             ,NULL_PTR
                                             #endif
                                             #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                             , 0uL
                                             #endif
                                           );

    dummy_f32 =          rba_BypDrv_Readf32(dummy_f32
                                             #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                             ,NULL_PTR
                                             #endif
                                             #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                             , 0uL
                                             #endif
                                           );

}

/* (RBA_BYP_ENABLE != 0) */
#endif

#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"

/* (RBA_BYP_EHOOKS_ENABLE != 0) */
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
