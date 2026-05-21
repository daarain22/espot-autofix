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


/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
#include "rba_BswSrv.h"
#include "rba_Byp.h"
#include "rba_Byp_rba_BypEhooks.h"

#if(RBA_BYP_EHOOKS_ENABLE != 0)
#include "rba_Memlay.h"
#endif

#include "rba_BypEhooks_Prv_Cfg.h"
#include "rba_BypEhooks_Prv.h"


#if (RBA_BYP_EHOOKS_ENABLE != 0)


/* Functions */
#define  RBA_BYP_START_SEC_CODE
#include RBA_BYP_MEMMAP_H

/**
 ***************************************************************************************************
 * rba_BypEhooks_isModified -  Give state of EHooks modification
 *
 * EHOOKS changes the value of constant rba_BypEhooks_mrkModified_cu8, if hexfile is changed by EHooks.
 * rba_BypEhooks_isModified() returns the value of this constant
 *
 * \param   void
 * \return  PST is modifed by EHooks or not
 * \retval  rba_BypEhooks_mrkModified_cu8
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_BypEhooks_isModified(void)
{
    return rba_BypEhooks_mrkModified_cu8;
}

/**
 ***************************************************************************************************
 * rba_BypEhooks_InitRam -  Dummy init function for Ehooks
 *
 * Content of Ehooks dummy function will be replaced by Ehooks tool.
 * It shall be integrated direct before Ecu_Init() in main().
 *
 * \param   void
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_BypEhooks_InitRam (void)
{
    RBA_BSWSRV_NOP();
    RBA_BSWSRV_NOP();
    RBA_BSWSRV_NOP();
    RBA_BSWSRV_NOP();

}
#define  RBA_BYP_STOP_SEC_CODE
#include RBA_BYP_MEMMAP_H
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
