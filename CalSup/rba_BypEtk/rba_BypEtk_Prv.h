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

#ifndef RBA_BYPETK_PRIV_H
#define RBA_BYPETK_PRIV_H


#include "rba_BypEtk_Prv_Cfg_CalPrms.h"



#if (RBA_BYP_ETK_ENABLE != 0)


#if (RBA_BYPETK_DISTAB_VERSION != 17)

#define RBA_BYPETK_CHNL_RESET  0uL /* Reset Value of stMonitorExpected_u32 and stMonitorState_u16 */

/* ToDo: BYPETK_DCACHE_FLUSH() Dummy-Function ---> content must be added */
#define BYPETK_DCACHE_FLUSH()


/* Used e.g. for rba_BypEtk_10msStimuli_C */
typedef enum
{
    rba_BypEtk_DisableRaster_e = 0,  //!< Raster is not selected for Etk
    rba_BypEtk_EnableRaster_e  = 1   //!< Raster is selected for Etk
} rba_BypEtk_stRasterEnable_ten;

typedef struct
{
    /* Used for monitoring if all tasks have received stimuli-data before bypass is activated and */
    /* if there are more tasks started in Ascet than enabled by calibration label                 */

    uint16  stMonitorExpected_u16;       //!< Bypass of corresponding task is enabled by calibration label and stimuli-data is expected
    uint16  stMonitorState_u16;          //!< Stimuli-data of corresponding task is received -> task is started in Ascet
    uint8   EnableOld_u8;                //!< Last Value of global bypass switch BypEtk_stAscet_C
    rba_BypDrv_stEnable_ten   stEcu_en;  //!< state of Etk (inactive, waiting, active)
    rba_BypEtk_Monitor_tst    rba_BypEtk_Monitor_ast[RBA_BYPETK_NUM_CHANNELS];
}rba_BypEtk_State_tst;


#define  RBA_BYP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"

extern  rba_BypEtk_State_tst      rba_BypEtk_State_st;

#define  RBA_BYP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"

/* #if (RBA_BYPETK_DISTAB_VERSION != 17) */
#endif

/* (RBA_BYP_ETK_ENABLE != 0) */
#endif

/* RBA_BYPETK_PRIV_H */
#endif


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
