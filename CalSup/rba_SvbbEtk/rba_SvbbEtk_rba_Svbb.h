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

#ifndef RBA_SVBBETK_RBA_BYP_H
#define RBA_SVBBETK_RBA_BYP_H


/************************************************************************/
/* This Header-File is used inside the complete STCOMP rba_Svbb       */
/************************************************************************/

#include "rba_SvbbEtk_Prv_CalPrms.h"


/*****************************************/
/* Defines                               */
/*****************************************/



/*****************************************/
/* Typedefs                              */
/*****************************************/



/*****************************************/
/* Variables                             */
/*****************************************/



/*****************************************/
/* Functions                             */
/*****************************************/
#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

extern void   rba_SvbbEtk_IniEnd(void);
extern void   rba_SvbbEtk_Ini(void);
extern uint32 rba_SvbbEtk_GetExpectedHookRaster(void);
extern void   rba_SvbbEtk_StateMachine(void);
extern void   rba_SvbbEtk_HbbStim(const uint32 SpId_cu32);
extern void   rba_SvbbEtk_HbbMeasure(const uint32 SpId_cu32);


extern void   rba_SvbbEtk_ServicePointPre(const uint32 ctRaster_cu32,  const uint32 ctSP_cu32
                                     #if (RBA_SVBB_DISABLE_STIM == 1)
                                       , const uint32 stDisableStim_cu32
                                     #endif
                                    );

extern void   rba_SvbbEtk_ServicePointPost(const uint32 ctRaster_cu32,  const uint32 ctSP_cu32
                                     #if (RBA_SVBB_DISABLE_STIM == 1)
                                       , const uint32 stDisableStim_cu32
                                     #endif
                                    );

#if (RBA_SVBB_ETK_ENABLE != 0)
#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)

extern uint32 rba_SvbbEtk_GetNumberWb(void);

#endif          /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */
#endif          /* (RBA_SVBB_ETK_ENABLE != 0) */

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"


/* RBA_SVBBETK_RBA_BYP_H */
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
