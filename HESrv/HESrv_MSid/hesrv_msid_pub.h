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

#ifndef _HESRV_MSID_PUB_H
#define _HESRV_MSID_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 * This module provides the Master/Slave identification used to find out the kind of ECU.
 *
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
#if ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )
void HESrv_MSid_Proc_Ini(void);
void HESrv_MSid_OS(void);
uint8 HESrv_GetNumECU(void);

 #if (HESRV_DEFNGETECUTYPE_SC == 1)
 uint8 Cpu_GetECUType(void);
 #endif /*end of HESRV_DEFNGETECUTYPE_SC == 1*/
 
#if ((HESRV_MSTSLAVEINFOEEPUPD_SC == 1) && (HESRV_MSTSLAVECAL_SC == 1))
void HESrv_UpdEepVal_Proc_1000ms(void);
void HESrv_UpdEepVal_Proc_ini(void);
#endif /*end of ((HESRV_MSTSLAVEINFOEEPUPD_SC == 1) && (HESRV_MSTSLAVECAL_SC == 1))*/

#if (HESRV_MSIDPLAUSCHECK_SC == 1)
void HESrv_MSid_Proc_10ms(void);
#endif /*end (HESRV_MSIDPLAUSCHECK_SC == 1)*/
#endif /*end of ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )*/

/* _HESRV_MSID_PUB_H                                                                                */
#endif
