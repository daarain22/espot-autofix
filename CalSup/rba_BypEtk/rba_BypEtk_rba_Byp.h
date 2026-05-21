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

#ifndef RBA_BYPETK_RBA_BYP_H
#define RBA_BYPETK_RBA_BYP_H


/************************************************************************/
/* This Header-File is used to inside the complete STCOMP rba_Byp       */
/************************************************************************/


#include "rba_BypEtk_Cfg_rba_Byp.h"



#define RBA_BYPETK_CHANNEL_OFFSET      RBA_DISTAB_TRIGGER_PRIO_START


/* defines */

/* Typedefs */
typedef struct
{
    uint8   ctLastStep_u8;              //!< Counter of the last received stimuli-table
    uint8   ctTimeOut_u8;               //!< Maximum allowed task delay for this task
}rba_BypEtk_Monitor_tst;

/* Variables */
//extern rba_BypEtk_Monitor_tst    rba_BypEtk_Monitor_ast[RBA_BYPETK_NUM_CHANNELS];


/* Function */
#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"

extern uint32 rba_BypEtk_Init(void);
extern void   rba_BypEtk_Monitor( rba_BypEtk_Monitor_tst*  MonData_pst,  uint8  ctPage_u8, uint8* TaskDelay_pu8,
                                     uint32 StartFlag_u32);
extern uint32 rba_BypEtkIniEnd(void);

#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"




/* RBA_BYPETK_RBA_BYP_H */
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
